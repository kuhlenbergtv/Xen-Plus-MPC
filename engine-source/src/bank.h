#pragma once
// Packed Pure Zen wave ROM (PZBN001): 16-bit mono 44.1 kHz, mmap'd once
// process-wide and shared by every instance. Load only in the constructor
// or prepare(), never in process().
//
// On-disk layout (little-endian):
//   magic[8]      "PZBN001\0"
//   sample_rate   u32
//   count         u32
//   channels      u32   (1)
//   reserved[16]
//   then `count` packed 28-byte index entries stored consecutively:
//     group u16, root u8, vel_lo u8, vel_hi u8, flags u8, reserved u16,
//     loop_start u32, loop_end u32, frames u32, offset u64 (int16 units)
//   The packer reserved 32-byte slots (data starts at 36 + count*32) but
//   wrote 28-byte records packed at the start of that region.
//   flags bit 0 = looped. If the bank is missing the engine falls back to VA.
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>
#include <deque>
#include <mutex>
#include <atomic>
#include <algorithm>
#include <cmath>
#include <cstdio>

#if defined(__linux__) || defined(__APPLE__)
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#define PZ_HAS_MMAP 1
#else
#define PZ_HAS_MMAP 0
#endif

namespace purezen {

#pragma pack(push, 1)
struct WaveIndex {
    uint16_t group;
    uint8_t  root, vel_lo, vel_hi, flags;
    uint16_t reserved;
    uint32_t loop_start, loop_end, frames;
    uint64_t offset;
};
#pragma pack(pop)
static_assert(sizeof(WaveIndex) == 28, "WaveIndex must match the 28-byte packed record");

struct WaveView {
    const int16_t* data = nullptr;
    uint32_t frames = 0;
    uint32_t loop_start = 0, loop_end = 0;
    uint8_t  root = 60, flags = 0;
    uint16_t group = 0;
    bool looped() const { return (flags & 1) && loop_end > loop_start + 8; }
    inline float at(size_t frame) const {
        if (!data || frame >= frames) return 0.0f;
        return data[frame] * (1.0f / 32768.0f);
    }
};

struct SampleBank {
    const uint8_t* map = nullptr;
    size_t map_size = 0;
    std::vector<uint8_t> owned;
    bool mmapped = false;
    uint32_t sr = 44100;
    uint32_t count = 0;
    std::vector<WaveView> waves;
    std::string path, error;
    std::atomic<bool> loaded{false};

    ~SampleBank() { close(); }

    void close() {
#if PZ_HAS_MMAP
        if (mmapped && map && map_size) munmap((void*)map, map_size);
#endif
        map = nullptr; map_size = 0; mmapped = false;
        owned.clear(); waves.clear(); loaded.store(false, std::memory_order_release); count = 0;
    }

    bool load(const std::string& file) {
        close();
        path = file;
        FILE* f = std::fopen(file.c_str(), "rb");
        if (!f) { error = "path not found."; return false; }
        std::fseek(f, 0, SEEK_END);
        long sz = std::ftell(f);
        std::fseek(f, 0, SEEK_SET);
        if (sz < 36) { std::fclose(f); error = "bank too small."; return false; }

        const uint8_t* base = nullptr;
#if PZ_HAS_MMAP
        int fd = ::fileno(f);
        void* p = mmap(nullptr, (size_t)sz, PROT_READ, MAP_SHARED, fd, 0);
        if (p != MAP_FAILED) {
            map = (const uint8_t*)p;
            map_size = (size_t)sz;
            mmapped = true;
            base = map;
#ifdef MADV_RANDOM
            madvise(p, (size_t)sz, MADV_RANDOM);
#endif
        }
#endif
        if (!base) {
            owned.resize((size_t)sz);
            if (std::fread(owned.data(), 1, (size_t)sz, f) != (size_t)sz) {
                std::fclose(f); error = "read failed."; owned.clear(); return false;
            }
            base = owned.data();
            map = base; map_size = (size_t)sz;
        }
        std::fclose(f);

        if (std::memcmp(base, "PZBN001", 7) != 0) {
            error = "not a Xen Plus bank."; close(); return false;
        }
        std::memcpy(&sr, base + 8, 4);
        std::memcpy(&count, base + 12, 4);
        uint32_t channels = 0;
        std::memcpy(&channels, base + 16, 4);
        if (channels != 1 || count == 0 || sr == 0) {
            error = "bad header."; close(); return false;
        }
        const size_t index_off = 36;
        const size_t data_off  = 36 + (size_t)count * 32; // reserved 32-byte slots
        if (data_off > map_size) { error = "truncated index."; close(); return false; }

        waves.resize(count);
        uint32_t usable = 0;
        for (uint32_t i = 0; i < count; i++) {
            WaveIndex e;
            std::memcpy(&e, base + index_off + (size_t)i * 28, 28);
            size_t byte = data_off + (size_t)e.offset * 2;
            if (byte + (size_t)e.frames * 2 > map_size) continue;
            WaveView v;
            v.data = (const int16_t*)(base + byte);
            v.frames = e.frames;
            v.loop_start = e.loop_start;
            v.loop_end = e.loop_end;
            v.root = e.root;
            v.flags = e.flags;
            v.group = e.group;
            waves[i] = v;
            ++usable;
        }
        if (usable == 0) {
            error = "no usable waves.";
            close();
            return false;
        }
        // Re-read vel ranges into a sidecar (WaveView is tight). Keep them on the view via a trick:
        // we store vel_lo/hi in a matching vector.
        vel_lo.assign(count, 1);
        vel_hi.assign(count, 127);
        for (uint32_t i = 0; i < count; i++) {
            WaveIndex e;
            std::memcpy(&e, base + index_off + (size_t)i * 28, 28);
            vel_lo[i] = e.vel_lo;
            vel_hi[i] = e.vel_hi;
        }
        loaded.store(true, std::memory_order_release);
        error.clear();
        return true;
    }

    std::vector<uint8_t> vel_lo, vel_hi;

    // v1.2.8 user waves (userwaves.h): converted WAV files the user
    // dropped in Content/user/samples. Stored separately from the
    // mmap'd factory ROM: load()/close() never touch them, so they
    // survive bank reloads. Group ids are >= kNumWaveGroups (disjoint
    // from every factory group), one wave per group, root from the
    // file name (default C3), full velocity range.
    std::deque<std::vector<int16_t>> user_pcm_;
    std::vector<WaveView> user_views_;

    bool add_user_wave(int group, const int16_t* src, uint32_t frames,
                       uint32_t loop_start, uint32_t loop_end, bool looped,
                       uint8_t root) {
        if (!src || frames < 2) return false;
        user_pcm_.emplace_back(src, src + frames);
        WaveView v;
        v.data = user_pcm_.back().data();
        v.frames = frames;
        v.loop_start = loop_start;
        v.loop_end = loop_end;
        v.root = root;
        v.flags = looped ? 1 : 0;
        v.group = (uint16_t)group;
        user_views_.push_back(v);
        return true;
    }
    bool has_user_waves() const { return !user_views_.empty(); }

    // Nearest wave in `group` whose velocity range covers `vel`, else nearest vel.
    const WaveView* find(int group, int midi, int vel) const {
        // User waves first: their group ids never collide with factory
        // groups, and they must stay reachable when the factory bank is
        // missing (VA fallback would otherwise silence them too).
        if (!user_views_.empty()) {
            const WaveView* ub = nullptr;
            int ud = 999;
            for (const auto& w : user_views_) {
                if ((int)w.group != group || !w.data || w.frames < 2) continue;
                int d = std::abs((int)w.root - midi);
                if (d < ud) { ud = d; ub = &w; }
            }
            if (ub) return ub;
        }
        if (!loaded.load(std::memory_order_acquire) || waves.empty()) return nullptr;
        const WaveView* best_in = nullptr;
        const WaveView* best_any = nullptr;
        int d_in = 999, d_any = 999;
        int v_any = 999;
        for (uint32_t i = 0; i < count; i++) {
            const WaveView& w = waves[i];
            if ((int)w.group != group || !w.data || w.frames < 2) continue;
            int d = std::abs((int)w.root - midi);
            int vlo = (i < vel_lo.size()) ? vel_lo[i] : 1;
            int vhi = (i < vel_hi.size()) ? vel_hi[i] : 127;
            if (vel >= vlo && vel <= vhi) {
                if (d < d_in) { d_in = d; best_in = &w; }
            }
            int dv = 0;
            if (vel < vlo) dv = vlo - vel;
            else if (vel > vhi) dv = vel - vhi;
            if (d < d_any || (d == d_any && dv < v_any)) {
                d_any = d; v_any = dv; best_any = &w;
            }
        }
        return best_in ? best_in : best_any;
    }
};

inline SampleBank& shared_bank() { static SampleBank b; return b; }
inline std::mutex& bank_mutex() { static std::mutex m; return m; }

inline bool ensure_bank_loaded(const std::string& path, std::string& err) {
    auto& b = shared_bank();
    if (b.loaded.load(std::memory_order_acquire)) return true;
    std::lock_guard<std::mutex> g(bank_mutex());
    if (b.loaded.load(std::memory_order_acquire)) return true;
    if (!b.load(path)) { err = b.error.empty() ? "path not found." : b.error; return false; }
    return true;
}

} // namespace purezen
