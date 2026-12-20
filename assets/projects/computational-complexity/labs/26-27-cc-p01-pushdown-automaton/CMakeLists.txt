cmake_minimum_required(VERSION 3.10)

project(26-27-cc-p01-pushdown-automaton CXX)

file(GLOB SOURCES src/*.cc)

add_executable(pushdown-automaton ${SOURCES})

target_include_directories(pushdown-automaton PRIVATE include)
target_compile_features(pushdown-automaton PRIVATE cxx_std_17)
target_compile_options(pushdown-automaton PRIVATE -Wall -Wextra -Wpedantic)

enable_testing()
add_subdirectory(tests)
