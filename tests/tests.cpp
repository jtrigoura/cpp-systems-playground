#include <iostream>
#include <string>
#include <type_traits>
#include <utility>

#include "../02_stl/MyVector.h"
#include "../02_stl/unique_pointer/unique_pointer.hpp"

static int failures = 0;

#define CHECK(condition)                                                          \
    do {                                                                          \
        if (!(condition)) {                                                       \
            std::cout << "FAILED line " << __LINE__ << ": " #condition "\n";      \
            ++failures;                                                           \
        }                                                                         \
    } while (false)

static void test_vector() {
    lib::MyVector<std::string> v;
    for (int i = 0; i < 100; ++i) {
        v.add(std::to_string(i));
    }
    CHECK(v.size() == 100);
    CHECK(v.get(99) == "99");
    v.erase(0);
    CHECK(v.size() == 99 && v.get(0) == "1");
    v.erase(500);
    CHECK(v.size() == 99);

    lib::MyVector<std::string> copy = v;
    copy.get(0) = "changed";
    CHECK(v.get(0) == "1");

    lib::MyVector<std::string> moved;
    moved = std::move(copy);
    CHECK(moved.size() == 99 && moved.get(0) == "changed");
    CHECK(copy.size() == 0);
}

struct Counter {
    static inline int alive = 0;
    Counter() { ++alive; }
    ~Counter() { --alive; }
};

static void test_unique_ptr() {
    static_assert(!std::is_copy_constructible_v<ptr::unique_ptr<int>>);
    {
        ptr::unique_ptr<Counter> a(new Counter);
        ptr::unique_ptr<Counter> b(new Counter);
        CHECK(Counter::alive == 2);
        a = std::move(b); // both own something, so the old object must be freed
        CHECK(Counter::alive == 1);
        CHECK(a.is_owning() && !b.is_owning());
        a.reset();
        CHECK(Counter::alive == 0);
    }
    CHECK(Counter::alive == 0);
}

int main() {
    test_vector();
    test_unique_ptr();
    std::cout << (failures == 0 ? "All tests passed\n" : "Some tests failed\n");
    return failures == 0 ? 0 : 1;
}
