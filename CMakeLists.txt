cmake_minimum_required(VERSION 4.0)
project(pong)

set(CMAKE_CXX_STANDARD 23)

add_executable(pong main.cpp)

find_package(raylib CONFIG REQUIRED)
target_link_libraries(pong PRIVATE raylib)
