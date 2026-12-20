cmake_minimum_required(VERSION 3.10)

project(26-27-cc-p03-primitive-recursive-functions CXX)

file(GLOB SOURCES src/*.cc)

add_executable(primitive-recursive-functions ${SOURCES})

target_include_directories(primitive-recursive-functions PRIVATE include)
target_compile_features(primitive-recursive-functions PRIVATE cxx_std_17)
target_compile_options(primitive-recursive-functions PRIVATE
  -Wall -Wextra -Wpedantic)

enable_testing()
add_subdirectory(tests)
