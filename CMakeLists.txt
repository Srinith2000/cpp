cmake_minimum_required(VERSION 4.3)
project(cpp)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(cpp
        codes/ch-7_to_9/main.cpp
        codes/ch-7_to_9/game.cpp
        codes/ch-7_to_9/input.cpp
        codes/ch-7_to_9/words.cpp
        codes/ch-7_to_9/random.cpp
)

target_compile_options(cpp PRIVATE -Wall -Wextra -Wpedantic)