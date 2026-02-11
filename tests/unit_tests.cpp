#include <gtest/gtest.h>
#include "core/mmap_handler.hpp"
#include <fstream>
#include <cstring>
#include <unistd.h>

using namespace stream_compute;

class MmapHandlerTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Create a temporary test file
        test_filename_ = "/tmp/test_mmap_unit_" + std::to_string(getpid()) + ".txt";
        test_content_ = "Hello, mmap world! This is test data.";
        
        std::ofstream file(test_filename_);
        file << test_content_;
        file.close();
    }
    
    void TearDown() override {
        // Clean up test file
        unlink(test_filename_.c_str());
    }
    
    std::string test_filename_;
    std::string test_content_;
};

// Test basic functionality
TEST_F(MmapHandlerTest, BasicMapping) {
    MmapHandler handler;
    EXPECT_TRUE(handler.map_file(test_filename_));
    EXPECT_TRUE(handler.is_valid());
    EXPECT_EQ(handler.size(), test_content_.length());
    EXPECT_EQ(memcmp(handler.data(), test_content_.c_str(), test_content_.length()), 0);
}

// Test constructor
TEST_F(MmapHandlerTest, ConstructorMapping) {
    MmapHandler handler(test_filename_);
    EXPECT_TRUE(handler.is_valid());
    EXPECT_EQ(handler.size(), test_content_.length());
    EXPECT_EQ(memcmp(handler.data(), test_content_.c_str(), test_content_.length()), 0);
}

// Test invalid file
TEST_F(MmapHandlerTest, InvalidFile) {
    MmapHandler handler;
    EXPECT_FALSE(handler.map_file("/nonexistent/file.txt"));
    EXPECT_FALSE(handler.is_valid());
}

// Test offset mapping
TEST_F(MmapHandlerTest, OffsetMapping) {
    MmapHandler handler;
    size_t offset = 7;
    std::string expected = test_content_.substr(offset);
    
    EXPECT_TRUE(handler.map_file(test_filename_, offset));
    EXPECT_TRUE(handler.is_valid());
    EXPECT_EQ(handler.size(), expected.length());
    EXPECT_EQ(memcmp(handler.data(), expected.c_str(), expected.length()), 0);
}

// Test move semantics
TEST_F(MmapHandlerTest, MoveSemantics) {
    MmapHandler handler1(test_filename_);
    void* original_data = handler1.data();
    size_t original_size = handler1.size();
    
    MmapHandler handler2(std::move(handler1));
    
    EXPECT_FALSE(handler1.is_valid());
    EXPECT_TRUE(handler2.is_valid());
    EXPECT_EQ(handler2.data(), original_data);
    EXPECT_EQ(handler2.size(), original_size);
}