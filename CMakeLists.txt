cmake_minimum_required(VERSION 4.3)
project(cpp)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(cpp
        codes/ch-12_to_13/card.cpp
        codes/ch-12_to_13/card.h
        codes/ch-12_to_13/input.cpp
        codes/ch-12_to_13/input.h
        codes/ch-12_to_13/hand.cpp
        codes/ch-12_to_13/hand.h
        codes/ch-12_to_13/game.cpp
        codes/ch-12_to_13/game.h
        codes/ch-12_to_13/random.h
        codes/ch-12_to_13/main.cpp

)

target_compile_options(cpp PRIVATE -Wall -Wextra -Wpedantic)