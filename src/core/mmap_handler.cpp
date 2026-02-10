#include "core/mmap_handler.hpp"
#include <stdexcept>
#include <cstring>
#include <unistd.h>
#include <cstdint>

namespace stream_compute {

MmapHandler::MmapHandler()
    : mapped_ptr_(MAP_FAILED), mapped_size_(0), fd_(-1), read_only_(true), mapped_base_(MAP_FAILED) {}

MmapHandler::MmapHandler(const std::string& file_path, size_t offset, size_t length)
    : mapped_ptr_(MAP_FAILED), mapped_size_(0), fd_(-1), read_only_(true), mapped_base_(MAP_FAILED) {
    if (!map_file(file_path, offset, length)) {
        throw std::runtime_error("Failed to map file: " + file_path);
    }
}

MmapHandler::~MmapHandler() {
    unmap();
    if (fd_ != -1) {
        close(fd_);
    }
}

MmapHandler::MmapHandler(MmapHandler&& other) noexcept
    : mapped_ptr_(other.mapped_ptr_), mapped_size_(other.mapped_size_), fd_(other.fd_), read_only_(other.read_only_), mapped_base_(other.mapped_base_) {
    other.mapped_ptr_ = MAP_FAILED;
    other.mapped_size_ = 0;
    other.fd_ = -1;
}

MmapHandler& MmapHandler::operator=(MmapHandler&& other) noexcept {
    if (this != &other) {
        unmap();
        if (fd_ != -1) {
            close(fd_);
        }
        mapped_ptr_ = other.mapped_ptr_;
        mapped_size_ = other.mapped_size_;
        fd_ = other.fd_;
        read_only_ = other.read_only_;
        mapped_base_ = other.mapped_base_;
        other.mapped_ptr_ = MAP_FAILED;
        other.mapped_size_ = 0;
        other.fd_ = -1;
        other.mapped_base_ = MAP_FAILED;
    }
    return *this;
}

bool MmapHandler::map_file(const std::string& file_path, size_t offset, size_t length, bool read_only) {
    // Unmap current mapping if exists
    unmap();
    
    // Close current file descriptor if open
    if (fd_ != -1) {
        close(fd_);
        fd_ = -1;
    }

    // Open file
    int file_flags = read_only ? O_RDONLY : O_RDWR;
    fd_ = open(file_path.c_str(), file_flags);
    if (fd_ == -1) {
        return false;
    }

    // Get file size if length is not specified
    struct stat sb;
    if (fstat(fd_, &sb) == -1) {
        close(fd_);
        fd_ = -1;
        return false;
    }

    size_t file_size = sb.st_size;

    // Validate offset and calculate actual length
    if (offset >= file_size) {
        close(fd_);
        fd_ = -1;
        return false;
    }

    if (length == 0) {
        length = file_size - offset;
    } else if (offset + length > file_size) {
        length = file_size - offset;
    }

    // Calculate page-aligned offset and adjust parameters
    size_t page_size = getpagesize();
    size_t aligned_offset = (offset / page_size) * page_size;
    size_t offset_within_page = offset - aligned_offset;
    
    // Adjust length to include the extra bytes from alignment
    size_t adjusted_length = length + offset_within_page;
    
    // Perform mmap with page-aligned offset
    int prot = read_only ? PROT_READ : PROT_READ | PROT_WRITE;
    int mmap_flags = read_only ? MAP_PRIVATE : MAP_SHARED;  // Use MAP_SHARED for writable mappings to enable file sync
    mapped_ptr_ = mmap(nullptr, adjusted_length, prot, mmap_flags, fd_, aligned_offset);

    if (mapped_ptr_ == MAP_FAILED) {
        close(fd_);
        fd_ = -1;
        return false;
    }

    // Store the base address returned by mmap and adjust pointer to desired offset
    mapped_base_ = mapped_ptr_;
    mapped_ptr_ = static_cast<char*>(mapped_ptr_) + offset_within_page;
    mapped_size_ = length;
    read_only_ = read_only;
    return true;
}

void MmapHandler::unmap() {
    if (mapped_base_ != MAP_FAILED && mapped_base_ != nullptr) {
        // Calculate the adjusted length used for mapping
        size_t offset_in_mapped_region = static_cast<char*>(mapped_ptr_) - static_cast<char*>(mapped_base_);
        size_t adjusted_length = mapped_size_ + offset_in_mapped_region;
        
        munmap(mapped_base_, adjusted_length);
        mapped_base_ = MAP_FAILED;
        mapped_ptr_ = MAP_FAILED;
    }
}

bool MmapHandler::sync(bool async) {
    if (!is_valid()) {
        return false;
    }

    // Sync from the base of the mapping to the end of the user-accessible region
    size_t offset_in_mapped_region = static_cast<char*>(mapped_ptr_) - static_cast<char*>(mapped_base_);
    size_t total_length = offset_in_mapped_region + mapped_size_;
    
    int result = msync(mapped_base_, total_length, async ? MS_ASYNC : MS_SYNC);
    return result == 0;
}

} 