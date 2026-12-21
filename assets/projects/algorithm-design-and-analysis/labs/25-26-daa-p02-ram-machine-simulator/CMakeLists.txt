cmake_minimum_required(VERSION 3.10)

project(DAA-P02-RAM-Machine-Simulator CXX)

file(GLOB_RECURSE SOURCES src/*.cc include/*.cc)

add_executable(simulador-RAM ${SOURCES})

target_include_directories(simulador-RAM PRIVATE include)
target_compile_features(simulador-RAM PRIVATE cxx_std_17)
target_compile_options(simulador-RAM PRIVATE -Wall)
