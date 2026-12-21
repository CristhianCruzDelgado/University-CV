cmake_minimum_required(VERSION 3.10)

project(DyAA-P4-ProgramacionDinamica)

file(GLOB_RECURSE SOURCES src/*.cc)

add_executable(planificar-empleados ${SOURCES})

target_include_directories(planificar-empleados PRIVATE include)
target_compile_features(planificar-empleados PRIVATE cxx_std_17)