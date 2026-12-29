cmake_minimum_required(VERSION 3.16)

project(VeriRISC_ISS)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Include directory
include_directories(include)

# Test executable for bit utilities
add_executable(test_bit_utils
    tests/test_bit_utils.cpp
)

# Test executable for existing addition test
add_executable(test_add
    tests/test_add.cpp
)
