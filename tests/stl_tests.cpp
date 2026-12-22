#include <algorithm>
#include <cmath>
#include <numeric>
#include <random>
#include <string>
#include <thread>
#include <vector>

#include "../02_stl/any.hpp"
#include "../02_stl/optional.hpp"
#include "../02_stl/shared_pointer/shared_ptr.hpp"
#include "../04_random/xorshift.hpp"
#include "check.hpp"

struct Counter {
    static inline int alive = 0;
    char padding[64] {};
    Counter() { ++alive; }
    Counter(const Counter&) { ++alive; }
    ~Counter() { --alive; }
};

static void test_shared_ptr()
{
    {
        ptr::shared_ptr<Counter> a(new Counter);
        auto b = a;
        CHECK(a.use_count() == 2 && a.get() == b.get());
        auto& self = a;
        a = self;
        CHECK(a.use_count() == 2);
        auto c = std::move(a);
        CHECK(!a && c.use_count() == 2);
        b.reset();
        CHECK(c.use_count() == 1 && Counter::alive == 1);
        c = ptr::shared_ptr<Counter>(new Counter);
        CHECK(Counter::alive == 1);
    }
    CHECK(Counter::alive == 0);

    int calls = 0;
    int value = 5;
    auto deleter = [&calls](int*) { ++calls; };
    {
        ptr::shared_ptr<int, decltype(deleter)> p(&value, deleter);
        auto q = p;
        CHECK(*q == 5);
    }
    CHECK(calls == 1);

    ptr::shared_ptr<Counter> shared(new Counter);
    {
        std::vector<std::jthread> threads;
        for (int t = 0; t < 4; ++t)
            threads.emplace_back([shared] {
                for (int i = 0; i < 10000; ++i)
                    auto copy = shared;
            });
    }
    CHECK(shared.use_count() == 1);
}

static void test_any()
{
    CHECK(!lib::any().has_value());
    lib::any number(42);
    CHECK(number.cast<int>() == 42);
    lib::any text(std::string(100, 'x'));
    CHECK(text.cast<std::string>().size() == 100);
    bool threw = false;
    try {
        number.cast<double>();
    } catch (const std::bad_cast&) {
        threw = true;
    }
    CHECK(threw);

    const int before = Counter::alive;
    {
        lib::any big { Counter {} };
        CHECK(Counter::alive == before + 1);
    }
    CHECK(Counter::alive == before);
}

static void test_optional()
{
    CHECK(!lib::optional<int>());
    CHECK(*lib::optional<int>(7) == 7);
    lib::optional<std::string> text(std::string(50, 'a'));
    CHECK(text && text.value().size() == 50);
    lib::optional<std::shared_ptr<int>> owner(std::make_shared<int>(3));
    CHECK(**owner == 3);
    bool threw = false;
    try {
        lib::optional<int>().value();
    } catch (const std::runtime_error&) {
        threw = true;
    }
    CHECK(threw);
}

static void test_xorshift()
{
    rng::xorshift64 a(123), b(123), zero(0);
    CHECK(a() == b());
    CHECK(zero() != 0);

    std::normal_distribution<double> normal(0.0, 5.0);
    double sum = 0, squares = 0;
    const int n = 200000;
    for (int i = 0; i < n; ++i) {
        const double x = normal(a);
        sum += x;
        squares += x * x;
    }
    CHECK(std::abs(sum / n) < 0.1);
    CHECK(std::abs(std::sqrt(squares / n) - 5.0) < 0.1);

    std::vector<int> v(50);
    std::iota(v.begin(), v.end(), 0);
    auto shuffled = v;
    std::shuffle(shuffled.begin(), shuffled.end(), a);
    CHECK(shuffled != v);
    CHECK(std::is_permutation(v.begin(), v.end(), shuffled.begin()));
}

int main()
{
    test_shared_ptr();
    test_any();
    test_optional();
    test_xorshift();
    return report();
}
