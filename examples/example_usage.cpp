#include "core/mmap_handler.hpp"
#include <iostream>
#include <fstream>
#include <cstring>
#include <unistd.h>

using namespace stream_compute;

int main() {
    // Create a sample file
    const char* filename = "/tmp/sample_data_example.txt";
    const char* content = "This is sample data for mmap demonstration with GoogleTest!";
    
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
        if (handler3.map_file(filename, 5, 15)) {  // Skip first 5 chars, read 15 chars
            std::cout << "Mapped size: " << handler3.size() << " bytes" << std::endl;
            std::cout << "Partial content: ";
            fwrite(handler3.data(), 1, handler3.size(), stdout);
            std::cout << std::endl;
        }
        
        // Method 4: Writable mapping
        std::cout << "\n--- Method 4: Writable mapping ---" << std::endl;
        MmapHandler handler4;
        if (handler4.map_file(filename, 0, 0, false)) {  // writable mapping
            char* data = static_cast<char*>(handler4.data());
            std::string new_content = "MODIFIED!";
            memcpy(data, new_content.c_str(), new_content.length());
            
            if (handler4.sync()) {
                std::cout << "Content modified and synced to file" << std::endl;
            }
        }
        
        std::cout << "\n✅ All mmap operations successful!" << std::endl;
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        unlink(filename);
        return 1;
    }
    
    // Verify the file was modified
    std::ifstream verify_file(filename);
    std::string file_content((std::istreambuf_iterator<char>(verify_file)),
                             std::istreambuf_iterator<char>());
    verify_file.close();
    
    std::cout << "\nFinal file content: " << file_content << std::endl;
    
    // Cleanup
    unlink(filename);
    return 0;
}