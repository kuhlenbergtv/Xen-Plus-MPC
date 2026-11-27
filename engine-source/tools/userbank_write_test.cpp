// Hammer Save User while the worker is inside fwrite, and check that
// Content/user/bank.pz08 matches the last in-memory save.
#define PUREZEN_NO_ENTRY
#include "../src/PureZen.cpp"

#include <atomic>
#include <cmath>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <string>
#include <thread>
#include <vector>

static int g_fail = 0;
static void expect(bool c, const char* msg) {
    if (c) std::printf("  PASS  %s\n", msg);
    else { std::printf("  FAIL  %s\n", msg); ++g_fail; }
}

int main() {
    namespace fs = std::filesystem;
    auto tmp = fs::temp_directory_path() / "pz091-userbank-test";
    std::error_code ec;
    fs::remove_all(tmp, ec);
    fs::create_directories(tmp / "Content" / "user", ec);
    // A dummy plugin.json is not required: MPC_PLUGIN_FOLDER is used first.
    ::setenv("MPC_PLUGIN_FOLDER", tmp.string().c_str(), 1);

    PureZen plug;
    plug.prepare(44100.0, 128);

    float L[128] = {}, R[128] = {};
    float* outs[2] = { L, R };
    mpc::ProcessContext ctx;
    ctx.outputs = outs;
    ctx.numOutputs = 2;
    ctx.numInputs = 0;
    ctx.numFrames = 128;
    ctx.sampleRate = 44100.0;

    // Make every fwrite take long enough that several Save User calls
    // and process() windows overlap it.
    plug.debugSetWriteDelayMs(25);

    const int kUserSlot = 627 + 12;
    const int kUserSave = 627 + 13;

    std::atomic<bool> run{true};
    std::thread audio([&]{
        while (run.load(std::memory_order_relaxed))
            plug.process(ctx);
    });

    auto waitApplied = [&](int prev_ok, int ms) {
        auto t0 = std::chrono::steady_clock::now();
        while (std::chrono::steady_clock::now() - t0 < std::chrono::milliseconds(ms)) {
            if (plug.debugWriteOk() > prev_ok && plug.debugWriterIdle())
                return;
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }
    };

    const int N = 60;
    for (int i = 0; i < N; i++) {
        // Distinct plain Volume so each packed blob is unique.
        float vol = -23.f + (float)(i % 35) * 0.9f; // stays in −24..+12
        int prev = plug.debugWriteOk();
        plug.set(0, vol);
        plug.set(kUserSlot, 0.f);
        plug.set(kUserSave, 1.f);
        // Give the audio thread a chance to apply the queued save.
        std::this_thread::sleep_for(std::chrono::milliseconds(3));
        (void)prev;
    }
    // Final distinctive save.
    const float kLast = 7.25f;
    plug.set(0, kLast);
    plug.set(kUserSlot, 0.f);
    plug.set(kUserSave, 1.f);
    // Stay running until the last save is applied and written. The
    // 25 ms write delay plus a couple of retries needs headroom.
    auto t0 = std::chrono::steady_clock::now();
    bool idle = false;
    while (std::chrono::steady_clock::now() - t0 < std::chrono::seconds(4)) {
        if (std::fabs(plug.get(0) - kLast) < 0.01f && plug.debugWriterIdle()
            && plug.debugWriteOk() > 0) {
            // One more process-length wait so a just-published Ready is written.
            std::this_thread::sleep_for(std::chrono::milliseconds(80));
            if (plug.debugWriterIdle()) { idle = true; break; }
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(5));
    }
    run.store(false, std::memory_order_relaxed);
    audio.join();
    // Destructor of plug will flush; but we need the file first, so flush
    // by waiting. If a Ready is still pending, give the worker a moment.
    t0 = std::chrono::steady_clock::now();
    while (!plug.debugWriterIdle()
           && std::chrono::steady_clock::now() - t0 < std::chrono::seconds(2))
        std::this_thread::sleep_for(std::chrono::milliseconds(5));

    expect(std::fabs(plug.get(0) - kLast) < 0.01f,
           "last Volume made it into the in-memory params");
    expect(plug.debugWriteOk() >= 1, "worker completed at least one file write");
    expect(plug.debugWriterIdle(), "worker is idle after the last save");

    std::vector<uint8_t> expected;
    plug.debugSaveUserBlob(expected);
    expect(expected.size() > 8 && std::memcmp(expected.data(), "PZ08", 4) == 0,
           "saveExtraState produced a PZ08 blob");

    auto path = tmp / "Content" / "user" / "bank.pz08";
    expect(fs::exists(path), "bank.pz08 exists after the hammer");
    std::vector<uint8_t> on_disk;
    if (fs::exists(path)) {
        auto sz = (size_t)fs::file_size(path);
        on_disk.resize(sz);
        std::FILE* f = std::fopen(path.c_str(), "rb");
        expect(f != nullptr, "opened bank.pz08 for read");
        if (f) {
            size_t n = std::fread(on_disk.data(), 1, sz, f);
            std::fclose(f);
            on_disk.resize(n);
        }
    }
    bool match = (on_disk.size() == expected.size()
                  && (on_disk.empty() || std::memcmp(on_disk.data(), expected.data(), expected.size()) == 0));
    if (!match) {
        std::printf("    file %zu bytes, expected %zu, writes_ok=%d idle=%d\n",
                    on_disk.size(), expected.size(), plug.debugWriteOk(),
                    (int)plug.debugWriterIdle());
        size_t lim = std::min(on_disk.size(), expected.size());
        for (size_t i = 0; i < lim; i++) if (on_disk[i] != expected[i]) {
            std::printf("    first mismatch at %zu: file=0x%02x expected=0x%02x\n",
                        i, on_disk[i], expected[i]);
            break;
        }
    }
    expect(match, "bank.pz08 matches the last in-memory save");
    std::printf("  INFO  %d successful writes, blob %zu bytes, last Volume %.2f dB\n",
                plug.debugWriteOk(), expected.size(), (double)plug.get(0));

    // Leave the folder for inspection on failure; clean on success.
    if (g_fail == 0) fs::remove_all(tmp, ec);

    std::printf("\n%d failure(s)\n", g_fail);
    return g_fail ? 1 : 0;
}
