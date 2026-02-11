cmake_minimum_required(VERSION 3.14)
project(SteamComputingAVX2 VERSION 1.0.0 LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Compiler flags
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -g -O0 -Wall -Wextra -pedantic")
else()
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O3 -march=native -mtune=native")
endif()

# Include directories
include_directories(${CMAKE_SOURCE_DIR}/include)

# Try to find system GoogleTest first
find_package(GTest QUIET)
if(GTest_FOUND)
    message(STATUS "Found GoogleTest, building with unit tests")
    # Use system GoogleTest
    add_executable(main 
            src/main.cpp
            tests/unit_tests.cpp
            src/core/mmap_handler.cpp)
    target_link_libraries(main GTest::gtest_main pthread)
    
    # Create a simple demo executable without GoogleTest dependency
    add_executable(demo examples/example_usage.cpp src/core/mmap_handler.cpp)
    target_link_libraries(demo pthread)
else()
    message(STATUS "GoogleTest not found, building basic demo executable")
    # Fallback: Create a simple demo without GoogleTest
    add_executable(demo examples/example_usage.cpp src/core/mmap_handler.cpp)
    target_link_libraries(demo pthread)
endif()

# Install targets
install(TARGETS main demo
    RUNTIME DESTINATION bin
)

install(DIRECTORY include/
    DESTINATION include
    FILES_MATCHING PATTERN "*.hpp"
)