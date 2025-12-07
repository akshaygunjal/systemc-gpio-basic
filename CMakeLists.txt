cmake_minimum_required(VERSION 3.10)
project(gpio_basic LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(SYSTEMC_INCLUDE_DIR "/opt/systemc/include")
set(SYSTEMC_LIBRARY_DIR "/opt/systemc/lib")

include_directories(${SYSTEMC_INCLUDE_DIR})
link_directories(${SYSTEMC_LIBRARY_DIR})

add_executable(gpio_basic
    src/main.cpp
    src/gpio_basic.h
)

target_link_libraries(gpio_basic systemc)
