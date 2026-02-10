#pragma once

#include <sys/mman.h>
#include <string>
#include <sys/stat.h>
#include <fcntl.h>

namespace stream_compute {
/**
 * @brief MmapHandler handles memory-mapped file operations for zero-copy data access
 */
class MmapHandler {
public:
    MmapHandler();
    // TODO why using explicit here?
    explicit MmapHandler(const std::string &file_path, size_t offset = 0, size_t length = 0);
    ~MmapHandler();

    // Move semantics
    MmapHandler(MmapHandler &&other) noexcept;
    MmapHandler &operator=(MmapHandler &&other) noexcept;

    // Disable copy semantics
    MmapHandler(const MmapHandler &other) = delete;
    MmapHandler &operator=(const MmapHandler &other) = delete;

    /**
     * @brief Map a file to memory 
     */
    // TODO why the parameter list is the same with construction function?
    bool map_file(const std::string& file_path, size_t offset = 0, size_t length = 0, bool read_only = true);

    /**
     * @brief Unmap the current mapping
     */
    void unmap();

    /**
     * @brief Get the pointer to mapped memory
     */
    void* data() const {return mapped_ptr_;}

    /**
     * @brief Get the size of mapped memory
     */
    size_t size() const {return mapped_size_;}

    /**
     * @brief Check if the mapping is valid
     */
    bool is_valid() const { return mapped_ptr_ != nullptr && mapped_ptr_ != MAP_FAILED;}

    /**
     * @brief Synchronize the mapped memory with the file
     */
    // TODO what does async mean? and what sync used for?
    bool sync(bool async = false);

    /**
     * @brief Get the file descriptor
     */
    int fd() const {return fd_;}

private:
    void *mapped_ptr_;
    size_t mapped_size_;
    int fd_;
    bool read_only_;
    void* mapped_base_; // Base address as returned by mmap
};
}