# C++ systems playground

Practice code from learning systems programming in C++: small versions of standard library types and concurrency tools.

| Folder | What it shows |
| --- | --- |
| [`01_raii`](01_raii) | A `Buffer` class with all five special member functions: copy, move and destruction |
| [`02_stl/MyVector.h`](02_stl/MyVector.h) | A growable array with deep copy, move and erase |
| [`02_stl/unique_pointer`](02_stl/unique_pointer) | A move-only smart pointer with a custom deleter that takes no extra space |
| [`02_stl/shared_pointer`](02_stl/shared_pointer) | A reference-counted pointer with an atomic count and custom deleters |
| [`02_stl/any.hpp`](02_stl/any.hpp) | Type erasure that keeps small values inside the object |
| [`02_stl/optional.hpp`](02_stl/optional.hpp) | An optional that picks its storage by the size of the type |
| [`03_concurrency/spin_mutex.hpp`](03_concurrency/spin_mutex.hpp) | A spin lock that waits on a plain load |
| [`03_concurrency/thread_pool.hpp`](03_concurrency/thread_pool.hpp) | A thread pool that returns futures and finishes queued work on shutdown |
| [`03_concurrency/concurrent_cache.hpp`](03_concurrency/concurrent_cache.hpp) | A map with many readers or one writer |
| [`04_random/xorshift.hpp`](04_random/xorshift.hpp) | A fast generator that works with `<random>` |
| [`02_stl/stl_demo.cpp`](02_stl/stl_demo.cpp) | Price levels of an order book with `std::map` and `std::deque` |

## Build and test

Needs CMake 3.16 or newer and a C++23 compiler, such as GCC 13.

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
./build/raii_demo
```
