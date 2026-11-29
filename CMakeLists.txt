cmake_minimum_required(VERSION 3.20)
project(TSP_Metaheuristics VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Compiler flags
if(MSVC)
    add_compile_options(/W4 /permissive- /O2)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -O3)
endif()

# Core library
file(GLOB_RECURSE LIB_SOURCES "src/*.cpp")
file(GLOB_RECURSE LIB_HEADERS "include/*.hpp")

add_library(tsp_lib STATIC ${LIB_SOURCES} ${LIB_HEADERS})
target_include_directories(tsp_lib PUBLIC include)

# Main executable
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/apps/tsp_cli.cpp")
    add_executable(tsp_cli apps/tsp_cli.cpp)
    target_link_libraries(tsp_cli PRIVATE tsp_lib)
endif()

# Tests
enable_testing()
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/tests/test_main.cpp")
    add_executable(tsp_tests tests/test_main.cpp)
    target_link_libraries(tsp_tests PRIVATE tsp_lib)
    add_test(NAME AllTests COMMAND tsp_tests)
endif()
