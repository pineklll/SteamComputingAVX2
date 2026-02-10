# SteamComputingAVX2

A C++ library for memory-mapped file operations with zero-copy data access, designed for high-performance computing applications.

## Features

- **Zero-copy file access**: Direct memory mapping for optimal performance
- **RAII compliance**: Automatic resource management with proper cleanup
- **Move semantics support**: Efficient resource transfer
- **Page-aligned mapping**: Proper handling of memory page boundaries
- **Flexible mapping options**: Support for offsets, partial mapping, and read/write modes
- **Synchronization support**: File synchronization capabilities

## Building

```bash
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j4
```

## Running Tests

```bash
# Run all tests
ctest

# Or run the test executable directly
./test_mmap_handler
```

## Usage Example

```cpp
#include "core/mmap_handler.hpp"
#include <iostream>

using namespace stream_compute;

int main() {
    // Method 1: Constructor mapping
    MmapHandler handler1("/path/to/file.txt");
    
    // Method 2: Explicit mapping
    MmapHandler handler2;
    handler2.map_file("/path/to/file.txt");
    
    // Access data
    if (handler1.is_valid()) {
        char* data = static_cast<char*>(handler1.data());
        size_t size = handler1.size();
        // Process data...
    }
    
    return 0;
}
```

## API Overview

### Constructor
```cpp
MmapHandler();                                    // Default constructor
explicit MmapHandler(const std::string& file_path, 
                    size_t offset = 0, 
                    size_t length = 0);           // Constructor with mapping
```

### Main Methods
- `bool map_file(const std::string& file_path, size_t offset = 0, size_t length = 0, bool read_only = true)`
- `void unmap()`
- `void* data() const`
- `size_t size() const`
- `bool is_valid() const`
- `bool sync(bool async = false)`
- `int fd() const`

### Key Features

1. **Automatic Resource Management**: Destructor automatically unmaps and closes file descriptors
2. **Move Semantics**: Supports efficient transfer of mapped resources
3. **Copy Prevention**: Copy constructor and assignment are disabled to prevent double-free issues
4. **Page Alignment**: Handles memory page boundaries correctly for optimal performance
5. **Flexible Mapping**: Support for partial file mapping with offsets

## Test Coverage

The test suite covers:
- ✅ Basic file mapping
- ✅ Constructor-based mapping
- ✅ Offset and partial mapping
- ✅ Read/write operations with synchronization
- ✅ Move semantics
- ✅ Remapping functionality

## Performance Benefits

- **Zero-copy**: No data copying between file and memory
- **Direct memory access**: CPU cache-friendly access patterns
- **Reduced system calls**: Minimal overhead compared to traditional file I/O
- **Memory-efficient**: Only maps required portions of files

## Requirements

- C++17 or later
- Linux/Unix system with mmap support
- CMake 3.14 or later

## License

See LICENSE file for details.