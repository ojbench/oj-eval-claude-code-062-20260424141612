cmake_minimum_required(VERSION 3.10)

# Project name
project(MemoryRiver)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add executable
add_executable(code main.cpp MemoryRiver.hpp)

# Include current directory for header files
target_include_directories(code PRIVATE .)