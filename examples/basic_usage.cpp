#include "core/mmap_handler.hpp"
#include <iostream>
#include <fstream>
#include <cstring>
#include <unistd.h>

using namespace stream_compute;

int main() {
    // Create a sample file
    const char* filename = "/tmp/sample_data.txt";
    const char* content = "This is sample data for mmap demonstration!";
    
    std::ofstream file(filename);
    file << content;
    file.close();
    
    std::cout << "Created file: " << filename << std::endl;
    std::cout << "File content: " << content << std::endl;
    std::cout << "File size: " << strlen(content) << " bytes" << std::endl;
    
    try {
        // Method 1: Using constructor
        std::cout << "\n--- Method 1: Constructor ---" << std::endl;
        MmapHandler handler1(filename);
        std::cout << "Mapped size: " << handler1.size() << " bytes" << std::endl;
        std::cout << "Content via mmap: " << static_cast<const char*>(handler1.data()) << std::endl;
        
        // Method 2: Using map_file method
        std::cout << "\n--- Method 2: map_file method ---" << std::endl;
        MmapHandler handler2;
        if (handler2.map_file(filename)) {
            std::cout << "Mapped size: " << handler2.size() << " bytes" << std::endl;
            std::cout << "Content via mmap: " << static_cast<const char*>(handler2.data()) << std::endl;
        }
        
        // Method 3: Partial mapping with offset
        std::cout << "\n--- Method 3: Partial mapping ---" << std::endl;
        MmapHandler handler3;
        if (handler3.map_file(filename, 5, 10)) {  // Skip first 5 chars, read 10 chars
            std::cout << "Mapped size: " << handler3.size() << " bytes" << std::endl;
            std::cout << "Partial content: ";
            fwrite(handler3.data(), 1, handler3.size(), stdout);
            std::cout << std::endl;
        }
        
        std::cout << "\n✅ All mmap operations successful!" << std::endl;
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    // Cleanup
    unlink(filename);
    return 0;
}