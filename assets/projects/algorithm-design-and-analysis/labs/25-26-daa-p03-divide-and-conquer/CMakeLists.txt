cmake_minimum_required(VERSION 3.14)

project(DAA-P03-Divide-And-Conquer CXX)

# Part 1: Template Method framework with MergeSort and QuickSort.
file(GLOB PART1_SOURCES part1/*.cc)
add_executable(divide-and-conquer ${PART1_SOURCES})
target_compile_features(divide-and-conquer PRIVATE cxx_std_17)
target_compile_options(divide-and-conquer PRIVATE -Wall)

# Part 2: employee scheduling. Uses the installed nlohmann/json when there is
# one, and downloads it otherwise.
find_package(nlohmann_json 3 QUIET)
if(NOT nlohmann_json_FOUND)
  include(FetchContent)
  FetchContent_Declare(
    json
    URL https://github.com/nlohmann/json/releases/download/v3.11.3/json.tar.xz
  )
  FetchContent_MakeAvailable(json)
endif()

file(GLOB PART2_SOURCES part2/src/*.cc)
add_executable(planificar-empleados ${PART2_SOURCES})
target_include_directories(planificar-empleados PRIVATE part2/src)
target_compile_features(planificar-empleados PRIVATE cxx_std_17)
target_link_libraries(planificar-empleados PRIVATE nlohmann_json::nlohmann_json)
