cmake_minimum_required(VERSION 3.16)
project(oop_coursework LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(chess
    projects/chess/main.cpp
    projects/chess/chess.cpp
)

add_executable(virtual_file_system
    projects/virtual-file-system/main.cpp
    projects/virtual-file-system/file_system.cpp
)

function(add_coursework_example target source)
    add_executable(${target} ${source})
endfunction()

add_coursework_example(circle exercises/cpp/basics/circle.cpp)
add_coursework_example(dynamic_memory exercises/cpp/memory-management/dynamic_memory.cpp)
add_coursework_example(custom_string exercises/cpp/memory-management/custom_string.cpp)
add_coursework_example(custom_string_assignment exercises/cpp/memory-management/custom_string_assignment.cpp)
add_coursework_example(digit_operators exercises/cpp/operator-overloading/digit.cpp)
add_coursework_example(age_operators exercises/cpp/operator-overloading/age.cpp)
add_coursework_example(percent_operators exercises/cpp/operator-overloading/percent.cpp)
add_coursework_example(custom_string_concat exercises/cpp/operator-overloading/custom_string_concat.cpp)
add_coursework_example(shape_polymorphism exercises/cpp/polymorphism/shapes.cpp)
add_coursework_example(fibonacci exercises/cpp/recursion/fibonacci.cpp)
add_coursework_example(recursive_sum exercises/cpp/recursion/sum.cpp)
add_coursework_example(factorial exercises/cpp/recursion/factorial.cpp)
add_coursework_example(binary_search exercises/cpp/algorithms/binary_search.cpp)
add_coursework_example(is_sorted exercises/cpp/algorithms/is_sorted.cpp)

