#pragma once
#include <iostream>

inline int failures = 0;

#define CHECK(condition)                                                                      \
    do {                                                                                      \
        if (!(condition)) {                                                                   \
            std::cout << "FAILED " << __FILE__ << ":" << __LINE__ << ": " #condition "\n";    \
            ++failures;                                                                       \
        }                                                                                     \
    } while (false)

inline int report()
{
    std::cout << (failures == 0 ? "All tests passed\n" : "Some tests failed\n");
    return failures == 0 ? 0 : 1;
}
