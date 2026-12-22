cmake_minimum_required(VERSION 3.16)
project(cpp_systems_playground LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT MSVC)
    add_compile_options(-Wall -Wextra -Wpedantic)
endif()

add_executable(raii_demo 01_raii/raii_demo.cpp)
add_executable(stl_demo 02_stl/stl_demo.cpp)
add_executable(my_vector_demo 02_stl/main.cpp)
add_executable(unique_ptr_demo 02_stl/unique_pointer/main.cpp)

enable_testing()
add_executable(playground_tests tests/tests.cpp)
add_test(NAME playground COMMAND playground_tests)
