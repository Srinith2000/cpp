cmake_minimum_required(VERSION 4.3)
project(cpp)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(cpp
        codes/ch-4_to_O/calculator.cpp
        codes/ch-4_to_O/calculator.h
        codes/ch-4_to_O/input.cpp
        codes/ch-4_to_O/input.h
        codes/ch-4_to_O/bits.cpp
        codes/ch-4_to_O/bits.h
        codes/ch-4_to_O/main.cpp
)

target_compile_options(cpp PRIVATE -Wall -Wextra -Wpedantic)