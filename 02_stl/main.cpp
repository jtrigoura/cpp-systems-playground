#include <cstdint>
#include <vector>
#include "MyVector.h"
#include <string>
#include <iostream>

using namespace std::string_literals;

int main(){
    lib::MyVector<std::vector<int>> vector;
    vector.add(std::vector<int>{});
    vector.add(std::vector<int>{});
    std::cout << "Size: " << vector.size() << "\n";
    vector.erase(1);
    std::cout << "Size: " << vector.size() << "\n";
    return 0;
}