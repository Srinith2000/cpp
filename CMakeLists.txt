cmake_minimum_required(VERSION 4.3)
project(cpp)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(cpp
        codes/ch-0_to_3/unit_converter.cpp
        codes/ch-0_to_3/main.cpp
        codes/ch-0_to_3/unit_converter.h
)

target_compile_options(cpp PRIVATE -Wall -Wextra -Wpedantic)