cmake_minimum_required(VERSION 3.10)

project(26-27-cc-p02-turing-machine CXX)

file(GLOB SOURCES src/*.cc)

add_executable(turing-machine ${SOURCES})

target_include_directories(turing-machine PRIVATE include)
target_compile_features(turing-machine PRIVATE cxx_std_17)
target_compile_options(turing-machine PRIVATE -Wall -Wextra -Wpedantic)

enable_testing()
add_subdirectory(tests)
