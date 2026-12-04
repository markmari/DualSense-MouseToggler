cmake_minimum_required(VERSION 3.20)
project(DualSense-MouseToggler VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(DualSense-MouseToggler
    src/main.cpp
)

if(MSVC)
    target_compile_options(DualSense-MouseToggler PRIVATE /W4 /utf-8)
else()
    target_compile_options(DualSense-MouseToggler PRIVATE -Wall -Wextra -Wpedantic)
endif()