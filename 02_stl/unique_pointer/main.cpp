#include <iostream>
#include <utility>

#include "unique_pointer.hpp"

int main() {
    ptr::unique_ptr<int> first(new int{5});
    ptr::unique_ptr<int> second = std::move(first);
    std::cout << "first owns: " << first.is_owning() << ", second holds: " << *second << '\n';
}
