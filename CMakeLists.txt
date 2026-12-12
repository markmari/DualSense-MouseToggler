cmake_minimum_required(VERSION 3.20)
set(CMAKE_POLICY_VERSION_MINIMUM 3.5 CACHE STRING "" FORCE)

project(DualSense-MouseToggler VERSION 0.1.0 LANGUAGES CXX)

include(CTest)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
set(HIDAPI_WITH_TESTS OFF CACHE BOOL "" FORCE)
set(HIDAPI_WITH_LIBUSB OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    hidapi
    GIT_REPOSITORY https://github.com/libusb/hidapi.git
    GIT_TAG        hidapi-0.14.0
)
FetchContent_MakeAvailable(hidapi)

add_executable(DualSense-MouseToggler
    src/main.cpp
    src/device/crc32.cpp
    src/device/dualsense_device.cpp
)

target_compile_features(DualSense-MouseToggler PRIVATE cxx_std_20)
target_include_directories(DualSense-MouseToggler PRIVATE src)
target_link_libraries(DualSense-MouseToggler PRIVATE hidapi::hidapi)

if(MSVC)
    target_compile_options(DualSense-MouseToggler PRIVATE /W4 /utf-8)
else()
    target_compile_options(DualSense-MouseToggler PRIVATE -Wall -Wextra -Wpedantic)
endif()

if(BUILD_TESTING)
    add_executable(crc32_tests
        tests/crc32_tests.cpp
        src/device/crc32.cpp
    )

    target_compile_features(crc32_tests PRIVATE cxx_std_20)
    target_include_directories(crc32_tests PRIVATE src)

    add_test(NAME crc32_tests COMMAND crc32_tests)
endif()