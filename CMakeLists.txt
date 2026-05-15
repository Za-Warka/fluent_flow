cmake_minimum_required(VERSION 3.20)

project(
    labwork8
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(lib)

file(GLOB_RECURSE LIB_SOURCES ${CMAKE_SOURCE_DIR}/lib/*.cpp)

add_executable(labwork8_bin bin/main.cpp ${LIB_SOURCES})

target_include_directories(labwork8_bin PRIVATE ${CMAKE_SOURCE_DIR}/lib)

enable_testing()
add_subdirectory(tests)

include(tests/coverage.cmake)