#pragma once
#include <atomic>
#include <thread>
#if defined(__x86_64__) || defined(_M_X64)
#include <immintrin.h>
#endif

namespace conc {

// Test-and-test-and-set lock. Works with std::lock_guard.
class spin_mutex {
public:
    bool try_lock() noexcept { return !locked_.exchange(true, std::memory_order_acquire); }

    void lock() noexcept
    {
        while (!try_lock()) {
            // Spin on a plain load so waiting threads share the cache line.
            for (int i = 0; i < 64 && locked_.load(std::memory_order_relaxed); ++i)
                pause();
            if (locked_.load(std::memory_order_relaxed))
                std::this_thread::yield();
        }
    }

    void unlock() noexcept { locked_.store(false, std::memory_order_release); }

private:
    static void pause() noexcept
    {
#if defined(__x86_64__) || defined(_M_X64)
        _mm_pause();
#endif
    }

    std::atomic<bool> locked_ { false };
};

} // namespace conc
