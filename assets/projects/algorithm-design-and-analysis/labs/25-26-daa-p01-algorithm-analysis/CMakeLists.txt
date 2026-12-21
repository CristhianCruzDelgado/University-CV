cmake_minimum_required(VERSION 3.10)

project(DAA-P01-Algorithm-Analysis CXX)

file(GLOB SOURCES src/*.cc)

add_executable(AlgorithmAnalysis ${SOURCES})

target_compile_features(AlgorithmAnalysis PRIVATE cxx_std_17)
target_compile_options(AlgorithmAnalysis PRIVATE -Wall -Wextra)
