#include <atomic>
#include <memory>
#include <mutex>
#include <stdexcept>
#include <thread>
#include <vector>

#include "../03_concurrency/concurrent_cache.hpp"
#include "../03_concurrency/spin_mutex.hpp"
#include "../03_concurrency/thread_pool.hpp"
#include "check.hpp"

static void test_spin_mutex()
{
    conc::spin_mutex mutex;
    int counter = 0;
    {
        std::vector<std::jthread> threads;
        for (int t = 0; t < 4; ++t)
            threads.emplace_back([&] {
                for (int i = 0; i < 20000; ++i) {
                    std::lock_guard lock(mutex);
                    ++counter;
                }
            });
    }
    CHECK(counter == 80000);
    CHECK(mutex.try_lock());
    CHECK(!mutex.try_lock());
    mutex.unlock();
}

static void test_thread_pool()
{
    std::atomic<int> done { 0 };
    {
        conc::thread_pool pool(4);
        CHECK(pool.enqueue([](int x, int y) { return x + y; }, 10, 20).get() == 30);
        CHECK(*pool.enqueue([](std::unique_ptr<int> p) { return p; }, std::make_unique<int>(9)).get() == 9);

        auto failing = pool.enqueue([]() -> int { throw std::runtime_error("no"); });
        bool threw = false;
        try {
            failing.get();
        } catch (const std::runtime_error&) {
            threw = true;
        }
        CHECK(threw);

        for (int i = 0; i < 1000; ++i)
            pool.enqueue([&done] { ++done; });
    }
    CHECK(done == 1000); // the destructor drains the queue
}

static void test_cache()
{
    conc::concurrent_cache a, b;
    std::atomic<int> winners { 0 };
    {
        conc::thread_pool pool(4);
        for (int i = 0; i < 1000; ++i)
            pool.enqueue([&a] { a.add("orders", 1); });
        for (int i = 0; i < 100; ++i)
            pool.enqueue([&, i] { winners += a.set_if_absent("first", i); });
        for (int i = 0; i < 200; ++i) {
            pool.enqueue([&] { a.transfer(b, "x"); });
            pool.enqueue([&] { b.transfer(a, "x"); });
        }
    }
    CHECK(a.get("orders") == 1000);
    CHECK(winners == 1);
    a.transfer(b, "orders");
    CHECK(!a.get("orders") && b.get("orders") == 1000);
}

int main()
{
    test_spin_mutex();
    test_thread_pool();
    test_cache();
    return report();
}
