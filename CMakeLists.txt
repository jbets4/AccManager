cmake_minimum_required(VERSION 3.30)
project(Project2)

set(CMAKE_CXX_STANDARD 11)

add_executable(Project2 src/main.cpp
        src/TGA.cpp
        src/TGA.h)
