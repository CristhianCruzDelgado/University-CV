cmake_minimum_required(VERSION 3.10)

project(DyAA-P6-maximum-diversity-problem)

file(GLOB_RECURSE SOURCES src/*.cc)

# add_compile_options(-fsanitize=address -fno-omit-frame-pointer)
# add_link_options(-fsanitize=address)

add_executable(maximum-diversity-problem-solver ${SOURCES})

target_include_directories(maximum-diversity-problem-solver PRIVATE include)
target_compile_features(maximum-diversity-problem-solver PRIVATE cxx_std_17)
