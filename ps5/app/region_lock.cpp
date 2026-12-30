// Try for the emulator's global critical region before sleeping on it.
//
// Guest threads, the GPU worker and the write-watch handler share this one
// lock and hold it for well under a microsecond. Sleeping and being woken costs
// far more than the hold, and in Forza Horizon's port it took most of each slow
// frame while the world loaded. Every other lock behaves as before.
//
// The title is linked with --wrap for libc++'s lock function
// (ps5/tools/link-title.sh), so the SDK headers, and with them the game
// module's ABI, stay as they are.
#include <rex/cvar.h>
#include <rex/thread/mutex.h>
#include <algorithm>
#include <cstdint>
#include <mutex>
#include <x86intrin.h>

REXCVAR_DEFINE_UINT32(naruto_region_spin_us, 100, "narutorise",
                      "How long a thread tries for the emulator's shared kernel lock before it "
                      "sleeps until it is free; 0 sleeps at once")
    .range(0, 1000);

extern "C" {
void NarutoRealRecursiveLock(void*) __asm__("__real__ZNSt3__115recursive_mutex4lockEv");
void NarutoWrapRecursiveLock(void*) __asm__("__wrap__ZNSt3__115recursive_mutex4lockEv");

void NarutoWrapRecursiveLock(void* mutex) {
    if (mutex == &rex::thread::global_critical_region::mutex()) {
        auto* region = static_cast<std::recursive_mutex*>(mutex);
        if (region->try_lock()) return;
        const uint64_t begin = __rdtsc();
        const uint64_t limit = uint64_t(REXCVAR_GET(naruto_region_spin_us)) * 1600;  // 1.6 GHz counter
        // Tries farther and farther apart, so waiters leave the holder the cache line.
        for (uint32_t pauses = 4; __rdtsc() - begin < limit; pauses = std::min(pauses * 2, 64u)) {
            for (uint32_t i = 0; i < pauses; ++i) _mm_pause();
            if (region->try_lock()) return;
        }
    }
    NarutoRealRecursiveLock(mutex);
}
}
