#include "core/mmap_handler.hpp"
#include <iostream>
#include <fstream>
#include <cassert>
#include <cstring>
#include <unistd.h>

using namespace stream_compute;

void test_basic_mapping() {
    std::cout << "=== Testing basic file mapping ===" << std::endl;
    
    // Create a test file
    const char* test_filename = "/tmp/test_mmap_basic.txt";
    const char* test_content = "Hello, mmap world!";
    
    std::ofstream file(test_filename);
    file << test_content;
    file.close();
    
    // Test mapping
    MmapHandler handler;
    bool result = handler.map_file(test_filename);
    
    assert(result && "Basic mapping should succeed");
    assert(handler.is_valid() && "Mapping should be valid");
    assert(handler.size() == strlen(test_content) && "Size should match content length");
    assert(memcmp(handler.data(), test_content, strlen(test_content)) == 0 && "Content should match");
    
    std::cout << "✓ Basic mapping test passed" << std::endl;
    
    // Cleanup
    unlink(test_filename);
}

void test_constructor_mapping() {
    std::cout << "=== Testing constructor mapping ===" << std::endl;
    
    // Create a test file
    const char* test_filename = "/tmp/test_mmap_constructor.txt";
    const char* test_content = "Constructor test content";
    
    std::ofstream file(test_filename);
    file << test_content;
    file.close();
    
    // Test constructor
    try {
        MmapHandler handler(test_filename);
        
        assert(handler.is_valid() && "Constructor mapping should be valid");
        assert(handler.size() == strlen(test_content) && "Size should match content length");
        assert(memcmp(handler.data(), test_content, strlen(test_content)) == 0 && "Content should match");
        
        std::cout << "✓ Constructor mapping test passed" << std::endl;
    } catch (const std::exception& e) {
        assert(false && "Constructor should not throw for valid file");
    }
    
    // Cleanup
    unlink(test_filename);
}

void test_offset_mapping() {
    std::cout << "=== Testing offset mapping ===" << std::endl;
    
    // Create a test file
    const char* test_filename = "/tmp/test_mmap_offset.txt";
    const char* test_content = "0123456789ABCDEFGHIJ";
    const char* expected_content = "56789";
    
    std::ofstream file(test_filename);
    file << test_content;
    file.close();
    
    // Test mapping with offset
    MmapHandler handler;
    bool result = handler.map_file(test_filename, 5, 5); // Start at position 5, length 5
    
    assert(result && "Offset mapping should succeed");
    assert(handler.is_valid() && "Mapping should be valid");
    assert(handler.size() == 5 && "Size should be 5");
    assert(memcmp(handler.data(), expected_content, 5) == 0 && "Content should match expected portion");
    
    std::cout << "✓ Offset mapping test passed" << std::endl;
    
    // Cleanup
    unlink(test_filename);
}

void test_writable_mapping() {
    std::cout << "=== Testing writable mapping ===" << std::endl;
    
    // Create a test file
    const char* test_filename = "/tmp/test_mmap_writable.txt";
    const char* original_content = "Original content";
    const char* new_content = "New content!!!";
    
    std::ofstream file(test_filename);
    file << original_content;
    file.close();
    
    // Test writable mapping
    MmapHandler handler;
    bool result = handler.map_file(test_filename, 0, 0, false); // writable = false means read-only, true means writable
    
    assert(result && "Writable mapping should succeed");
    assert(handler.is_valid() && "Mapping should be valid");
    
    // Modify content through mapping
    char* data = static_cast<char*>(handler.data());
    memcpy(data, new_content, strlen(new_content));
    
    // Sync changes
    bool sync_result = handler.sync();
    assert(sync_result && "Sync should succeed");
    
    // Verify file content changed
    std::ifstream verify_file(test_filename);
    char buffer[100];
    verify_file.read(buffer, sizeof(buffer) - 1);
    buffer[verify_file.gcount()] = '\0';
    verify_file.close();
    
    assert(strncmp(buffer, new_content, strlen(new_content)) == 0 && "File content should be updated");
    
    std::cout << "✓ Writable mapping test passed" << std::endl;
    
    // Cleanup
    unlink(test_filename);
}

void test_move_semantics() {
    std::cout << "=== Testing move semantics ===" << std::endl;
    
    // Create a test file
    const char* test_filename = "/tmp/test_mmap_move.txt";
    const char* test_content = "Move semantics test";
    
    std::ofstream file(test_filename);
    file << test_content;
    file.close();
    
    // Create original handler
    MmapHandler handler1(test_filename);
    void* original_data = handler1.data();
    size_t original_size = handler1.size();
    
    // Test move constructor
    MmapHandler handler2(std::move(handler1));
    
    assert(!handler1.is_valid() && "Moved-from handler should be invalid");
    assert(handler2.is_valid() && "Moved-to handler should be valid");
    assert(handler2.data() == original_data && "Data pointer should be preserved");
    assert(handler2.size() == original_size && "Size should be preserved");
    
    // Test move assignment
    MmapHandler handler3;
    handler3 = std::move(handler2);
    
    assert(!handler2.is_valid() && "Moved-from handler should be invalid");
    assert(handler3.is_valid() && "Moved-to handler should be valid");
    assert(handler3.data() == original_data && "Data pointer should be preserved");
    assert(handler3.size() == original_size && "Size should be preserved");
    
    std::cout << "✓ Move semantics test passed" << std::endl;
    
    // Cleanup
    unlink(test_filename);
}

void test_unmap_and_remap() {
    std::cout << "=== Testing unmap and remap ===" << std::endl;
    
    // Create test files
    const char* test_file1 = "/tmp/test_mmap_remap1.txt";
    const char* test_file2 = "/tmp/test_mmap_remap2.txt";
    const char* content1 = "First file content";
    const char* content2 = "Second file content";
    
    std::ofstream file1(test_file1);
    file1 << content1;
    file1.close();
    
    std::ofstream file2(test_file2);
    file2 << content2;
    file2.close();
    
    // Test remapping
    MmapHandler handler;
    
    // Map first file
    bool result1 = handler.map_file(test_file1);
    assert(result1 && "First mapping should succeed");
    assert(handler.is_valid() && "Should be valid after first mapping");
    assert(memcmp(handler.data(), content1, strlen(content1)) == 0 && "First content should match");
    
    // Remap to second file
    bool result2 = handler.map_file(test_file2);
    assert(result2 && "Second mapping should succeed");
    assert(handler.is_valid() && "Should be valid after second mapping");
    assert(memcmp(handler.data(), content2, strlen(content2)) == 0 && "Second content should match");
    
    std::cout << "✓ Unmap and remap test passed" << std::endl;
    
    // Cleanup
    unlink(test_file1);
    unlink(test_file2);
}

int main() {
    std::cout << "Starting mmap_handler tests..." << std::endl;
    
    try {
        test_basic_mapping();
        test_constructor_mapping();
        test_offset_mapping();
        test_writable_mapping();
        test_move_semantics();
        test_unmap_and_remap();
        
        std::cout << "\n🎉 All tests passed!" << std::endl;
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "❌ Test failed with exception: " << e.what() << std::endl;
        return 1;
    } catch (...) {
        std::cerr << "❌ Test failed with unknown exception" << std::endl;
        return 1;
    }
}