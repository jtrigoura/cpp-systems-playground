# C++ systems playground

Small, focused C++20 exercises on memory ownership and containers, written from scratch to learn how the standard library works underneath.

| Folder | What it shows |
| --- | --- |
| [`01_raii`](01_raii) | A `Buffer` class with all five special member functions: copy, move and destruction |
| [`02_stl/MyVector.h`](02_stl/MyVector.h) | A growable array with deep copy, move and erase |
| [`02_stl/unique_pointer`](02_stl/unique_pointer) | A move-only smart pointer with a custom deleter that takes no extra space |
| [`02_stl/stl_demo.cpp`](02_stl/stl_demo.cpp) | Price levels of an order book with `std::map` and `std::deque` |

## Build and test

Needs CMake 3.16 or newer and a C++20 compiler.

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
./build/raii_demo
```
