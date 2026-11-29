#pragma once
// User sample loading (v1.2.8).
//
// At plugin startup the constructor scans Content/user/samples/ for
// WAV files. Each readable WAV becomes one playable program in the
// "User Samples" category (catalog.h kUserCat), appended after the
// factory programs, and one entry at the end of the PCM wave list
// (wave group kNumWaveGroups + slot). Playback reuses the factory
// sample path unchanged: the converted 44.1 kHz mono 16-bit PCM is
// appended to the shared bank as an extra wave (bank.h add_user_wave)
// and the program's first partial is a plain PCM partial pointing at
// that group, root C3 unless the file name ends in a note token
// (e.g. "Warm Pad_Eb3.wav" -> root Eb3, program name "Warm Pad").
//
// Contract (also in SAMPLE-LOADING.md):
//   * Folder: <plugin folder>/Content/user/samples/ (create it).
//   * Files: *.wav, loaded in file-name order. PCM 16/24/32-bit int
//     or 32-bit float, mono or stereo (stereo is mixed to mono — the
//     wave pool is mono), any sample rate (converted to 44.1 kHz by
//     linear interpolation, so pitch is exact).
//   * An embedded forward loop (WAV smpl chunk) is honoured: the
//     program sustains while held. Without a loop the program is a
//     one-shot: it plays to the end of the file even if the key is
//     released (amp envelope is sized to the file's duration).
//   * Limits: 64 files, 60 s per file, ~380 s total (16,777,216
//     frames), 64 MiB per file. Files past a limit are skipped.
//   * Nothing is scanned after startup; restart the plugin to pick
//     up changes. With no files present the plugin is byte-for-byte
//     the v1.2.7 behaviour: no list, category or program changes.
//
// Scanning runs once per process, from the plugin constructor (never
// the audio thread). Directory enumeration is POSIX (the MPC and the
// desktop test builds are Linux/macOS); elsewhere the scan simply
// finds nothing.
#include "bank.h"
#include "waves.h"
#include <string>
#include <vector>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <cctype>

#if defined(__linux__) || defined(__APPLE__)
#include <dirent.h>
#include <sys/stat.h>
#define PZ_HAS_DIRENT 1
#else
#define PZ_HAS_DIRENT 0
#endif

namespace purezen {
namespace user {

inline constexpr int      kMaxUserFiles       = 64;
inline constexpr uint32_t kMaxFramesPerFile   = 2646000;   // 60 s at 44.1 kHz
inline constexpr uint32_t kMaxFramesTotal     = 16777216;  // ~380 s, 32 MiB int16
inline constexpr uint64_t kMaxFileBytes       = 64ull << 20;

struct UserWave {
    std::string file;       // base file name as found, e.g. "Warm Pad_Eb3.wav"
    std::string name;       // program name (<= 24 chars, unique)
    int root = 60;          // MIDI root note (file-name token, else C3)
    bool looped = false;
    uint32_t loop_start = 0, loop_end = 0;  // frames at 44.1 kHz, end exclusive
    uint32_t frames = 0;                    // frames at 44.1 kHz
    float seconds = 0.f;
    std::vector<int16_t> pcm;               // 44.1 kHz mono
};

inline std::vector<UserWave>& waves() { static std::vector<UserWave> v; return v; }
inline bool& did_scan()    { static bool b = false; return b; }
inline bool& did_install() { static bool b = false; return b; }
inline int&  skip_count()  { static int n = 0; return n; }

inline int count() { return (int)waves().size(); }
inline const UserWave* wave(int i) {
    return (i >= 0 && i < count()) ? &waves()[(size_t)i] : nullptr;
}
inline int group_of(int i) { return kNumWaveGroups + i; }
inline int skipped() { return skip_count(); }

// ---------------------------------------------------------------- WAV decode

inline uint32_t rd32(const uint8_t* p) {
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}
inline uint16_t rd16(const uint8_t* p) {
    return (uint16_t)((uint16_t)p[0] | ((uint16_t)p[1] << 8));
}

struct Decoded {
    uint32_t rate = 0;
    std::vector<float> mono;              // per-frame, ~[-1, 1]
    bool has_loop = false;
    uint32_t loop_start = 0, loop_end = 0;  // source-rate frames, end exclusive
};

inline bool decode_wav(const std::vector<uint8_t>& b, Decoded& out) {
    if (b.size() < 44) return false;
    if (std::memcmp(b.data(), "RIFF", 4) != 0 || std::memcmp(b.data() + 8, "WAVE", 4) != 0)
        return false;
    uint16_t format = 0, channels = 0, bits = 0, block_align = 0;
    uint32_t rate = 0;
    const uint8_t* data = nullptr;
    size_t data_size = 0;
    bool have_fmt = false, have_data = false;
    uint32_t smpl_ls = 0, smpl_le = 0;
    bool have_loop = false;

    size_t pos = 12;
    while (pos + 8 <= b.size()) {
        const uint8_t* h = b.data() + pos;
        const uint32_t sz = rd32(h + 4);
        const size_t payload = pos + 8;
        if (payload + sz > b.size() && std::memcmp(h, "data", 4) != 0) break;
        const size_t avail = (payload + sz <= b.size()) ? sz : (b.size() - payload);
        if (std::memcmp(h, "fmt ", 4) == 0 && avail >= 16) {
            format = rd16(b.data() + payload);
            channels = rd16(b.data() + payload + 2);
            rate = rd32(b.data() + payload + 4);
            block_align = rd16(b.data() + payload + 12);
            bits = rd16(b.data() + payload + 14);
            have_fmt = true;
        } else if (std::memcmp(h, "data", 4) == 0) {
            data = b.data() + payload;
            data_size = avail;
            have_data = true;
        } else if (std::memcmp(h, "smpl", 4) == 0 && avail >= 36 + 24) {
            const uint8_t* s = b.data() + payload;
            const uint32_t nloops = rd32(s + 28);
            if (nloops >= 1) {
                const uint32_t type = rd32(s + 36 + 4);
                const uint32_t ls = rd32(s + 36 + 8);
                const uint32_t le = rd32(s + 36 + 12);
                if (type == 0 && le > ls) {  // forward loop; WAV end is inclusive
                    smpl_ls = ls; smpl_le = le + 1; have_loop = true;
                }
            }
        }
        if (sz == 0) break;
        pos = payload + sz + (sz & 1);
    }
    if (!have_fmt || !have_data || channels < 1 || rate == 0) return false;
    if (format != 1 && format != 3) return false;          // PCM int or IEEE float
    const uint32_t bytes_per = (bits + 7) / 8;
    if (bytes_per == 0) return false;
    if (format == 1 && bits != 16 && bits != 24 && bits != 32) return false;
    if (format == 3 && bits != 32) return false;
    const uint32_t frame_bytes = block_align ? block_align : channels * bytes_per;
    if (frame_bytes < channels * bytes_per) return false;
    const size_t frames = data_size / frame_bytes;
    if (frames < 2) return false;

    out.rate = rate;
    out.mono.resize(frames);
    for (size_t f = 0; f < frames; ++f) {
        const uint8_t* fr = data + f * frame_bytes;
        double acc = 0.0;
        for (uint16_t c = 0; c < channels; ++c) {
            const uint8_t* s = fr + (size_t)c * bytes_per;
            double v = 0.0;
            if (format == 3) {
                float fv;
                std::memcpy(&fv, s, 4);
                v = (double)fv;
            } else if (bits == 16) {
                v = (double)(int16_t)rd16(s) / 32768.0;
            } else if (bits == 24) {
                int32_t x = (int32_t)(s[0] | (s[1] << 8) | (s[2] << 16));
                if (x & 0x800000) x -= 0x1000000;
                v = (double)x / 8388608.0;
            } else {  // 32-bit int
                v = (double)(int32_t)rd32(s) / 2147483648.0;
            }
            acc += v;
        }
        out.mono[f] = (float)(acc / (double)channels);
    }
    if (have_loop && smpl_le <= frames && smpl_le > smpl_ls + 8) {
        out.has_loop = true;
        out.loop_start = smpl_ls;
        out.loop_end = smpl_le;
    }
    return true;
}

// Convert a decoded WAV to the 44.1 kHz int16 mono pool format.
inline bool convert(const Decoded& d, UserWave& w) {
    const uint32_t src_frames = (uint32_t)d.mono.size();
    if (src_frames < 2 || d.rate == 0) return false;
    const double ratio = 44100.0 / (double)d.rate;   // out frames per in frame
    uint32_t out_frames = (uint32_t)std::llround((double)src_frames * ratio);
    if (out_frames < 2) return false;
    if (out_frames > kMaxFramesPerFile) out_frames = kMaxFramesPerFile;
    w.pcm.resize(out_frames);
    if (d.rate == 44100) {
        for (uint32_t i = 0; i < out_frames; ++i) {
            long q = std::lround((double)d.mono[i] * 32767.0);
            w.pcm[i] = (int16_t)(q < -32768 ? -32768 : (q > 32767 ? 32767 : q));
        }
    } else {
        const double step = (double)d.rate / 44100.0;  // in frames per out frame
        for (uint32_t i = 0; i < out_frames; ++i) {
            const double p = (double)i * step;
            const uint32_t i0 = (uint32_t)p;
            const double frac = p - (double)i0;
            const float a = d.mono[std::min(i0, src_frames - 1)];
            const float c = d.mono[std::min(i0 + 1, src_frames - 1)];
            const double v = (double)a + ((double)c - (double)a) * frac;
            long q = std::lround(v * 32767.0);
            w.pcm[i] = (int16_t)(q < -32768 ? -32768 : (q > 32767 ? 32767 : q));
        }
    }
    w.frames = out_frames;
    w.seconds = (float)out_frames / 44100.f;
    w.looped = false;
    w.loop_start = w.loop_end = 0;
    if (d.has_loop) {
        uint32_t ls = (uint32_t)std::llround((double)d.loop_start * ratio);
        uint32_t le = (uint32_t)std::llround((double)d.loop_end * ratio);
        if (le > out_frames) le = out_frames;
        if (ls >= le) ls = le > 0 ? le - 1 : 0;
        if (le > ls + 8 && le <= out_frames) {
            w.looped = true;
            w.loop_start = ls;
            w.loop_end = le;
        }
    }
    return true;
}

// ------------------------------------------------------------ names and roots

// Trailing note token: "C4", "F#3", "Eb2", "A-1" is not supported
// (the '-' is a separator); octave is one digit 0..9.
inline bool parse_note_token(const std::string& tok, int& midi) {
    if (tok.size() < 2 || tok.size() > 3) return false;
    int semi;
    switch (std::toupper((unsigned char)tok[0])) {
        case 'C': semi = 0; break;
        case 'D': semi = 2; break;
        case 'E': semi = 4; break;
        case 'F': semi = 5; break;
        case 'G': semi = 7; break;
        case 'A': semi = 9; break;
        case 'B': semi = 11; break;
        default: return false;
    }
    size_t i = 1;
    if (i < tok.size() && (tok[i] == '#' || tok[i] == 'b')) {
        semi += (tok[i] == '#') ? 1 : -1;
        ++i;
    }
    if (i != tok.size() - 1 || !std::isdigit((unsigned char)tok[i])) return false;
    const int oct = tok[i] - '0';
    // Octave convention: C3 = MIDI 60 (the same convention as the
    // default root and the MPC/Montage sample world), so
    // midi = (oct + 2) * 12 + semi. "_C3" -> 60, "_Eb3" -> 63.
    midi = (oct + 2) * 12 + semi;
    return midi >= 0 && midi <= 127;
}

inline std::string clean_name(std::string s) {
    for (char& c : s) if (c == '_' || c == '-') c = ' ';
    std::string o;
    bool last_space = true;
    for (char c : s) {
        if (c == ' ' || c == '\t') {
            if (!last_space) o.push_back(' ');
            last_space = true;
        } else {
            o.push_back(c);
            last_space = false;
        }
    }
    while (!o.empty() && o.back() == ' ') o.pop_back();
    if (o.size() > 24) {
        o.resize(24);
        while (!o.empty() && o.back() == ' ') o.pop_back();
    }
    return o;
}

// ------------------------------------------------------------ scan and install

// Scan `dir` once per process. MUST be called before anything in
// the process builds the factory library or the choice lists
// (presets_v123.h's unflatten visitor builds namesWave()/namesCat()
// while factory() is being constructed) — the plugin constructor
// calls this first, before factory(). Names are cleaned but NOT
// de-duplicated here: the caller renames collisions against the
// factory library right after scanning (see PureZen's constructor),
// before any list is read.
inline void scan(const std::string& dir) {
    if (did_scan()) return;
    did_scan() = true;
#if PZ_HAS_DIRENT
    std::vector<std::string> files;
    if (DIR* dp = ::opendir(dir.c_str())) {
        while (const dirent* e = ::readdir(dp)) {
            std::string n = e->d_name;
            if (n.size() < 5) continue;
            std::string ext = n.substr(n.size() - 4);
            for (char& c : ext) c = (char)std::tolower((unsigned char)c);
            if (ext != ".wav") continue;
            files.push_back(n);
        }
        ::closedir(dp);
    }
    std::sort(files.begin(), files.end());

    uint32_t total = 0;
    for (const std::string& fn : files) {
        if (count() >= kMaxUserFiles) { ++skip_count(); continue; }
        const std::string path = dir + "/" + fn;
        struct stat st {};
        if (::stat(path.c_str(), &st) != 0 || (uint64_t)st.st_size > kMaxFileBytes) {
            ++skip_count();
            continue;
        }
        std::vector<uint8_t> bytes;
        {
            FILE* f = std::fopen(path.c_str(), "rb");
            if (!f) { ++skip_count(); continue; }
            bytes.resize((size_t)st.st_size);
            const size_t got = std::fread(bytes.data(), 1, bytes.size(), f);
            std::fclose(f);
            if (got != bytes.size()) { ++skip_count(); continue; }
        }
        Decoded d;
        if (!decode_wav(bytes, d)) { ++skip_count(); continue; }

        UserWave w;
        w.file = fn;
        if (!convert(d, w)) { ++skip_count(); continue; }
        if (total + w.frames > kMaxFramesTotal) { ++skip_count(); continue; }

        // Root note + display name from the file name.
        std::string base = fn.substr(0, fn.size() - 4);
        {
            // Last separator-delimited token, if it is a note name.
            size_t cut = base.find_last_of("_- ");
            std::string tok = (cut == std::string::npos) ? base : base.substr(cut + 1);
            int midi = 0;
            if (parse_note_token(tok, midi)) {
                w.root = midi;
                if (cut != std::string::npos) base = base.substr(0, cut);
            }
        }
        std::string nm = clean_name(base);
        if (nm.empty()) nm = "User Sample";
        w.name = nm;
        total += w.frames;
        waves().push_back(std::move(w));
    }
#else
    (void)dir;
#endif
}

// Append the converted waves to the shared bank. Call after
// load_bank(); idempotent — later instances find it already done.
inline void install() {
    if (did_install()) return;
    did_install() = true;
    auto& b = shared_bank();
    for (int i = 0; i < count(); ++i) {
        const UserWave& w = waves()[(size_t)i];
        b.add_user_wave(group_of(i), w.pcm.data(), w.frames,
                        w.loop_start, w.loop_end, w.looped, (uint8_t)w.root);
    }
}

} // namespace user
} // namespace purezen
