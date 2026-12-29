cmake_minimum_required(VERSION 3.16)
project(chip8 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SDL3 REQUIRED CONFIG)

add_executable(chip8
    main.cpp
    driver.cpp
    io/o.cpp
    io/i.cpp
    interpreter/interpreter.cpp
    memory/memory.cpp
    registers/register.cpp
)

target_link_libraries(chip8 PRIVATE SDL3::SDL3)