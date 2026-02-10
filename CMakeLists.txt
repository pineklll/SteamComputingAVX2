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

# Source files
set(SOURCES
    src/core/mmap_handler.cpp
)

# Create static library
add_library(stream_compute STATIC ${SOURCES})

# Link libraries
target_link_libraries(stream_compute PRIVATE pthread)

# Tests
enable_testing()

# Test executable
add_executable(test_mmap_handler tests/test_mmap_handler.cpp)
target_link_libraries(test_mmap_handler stream_compute)

# Add test
add_test(NAME mmap_handler_test COMMAND test_mmap_handler)

# Example executable
add_executable(example_basic_usage examples/basic_usage.cpp)
target_link_libraries(example_basic_usage stream_compute)

# Install targets
install(TARGETS stream_compute
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
    RUNTIME DESTINATION bin
)

install(DIRECTORY include/
    DESTINATION include
    FILES_MATCHING PATTERN "*.hpp"
)