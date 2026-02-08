`MAP_FAILED` is a constant defined in the `<sys/mman.h>` header that represents an invalid memory mapping address returned by the `mmap()` system call when the mapping operation fails.

## Definition and Usage:

```cpp
#define MAP_FAILED ((void *) -1)  // On most systems
```

## Purpose:
- Returned by `mmap()` when mapping fails
- Used to check if mapping was successful
- Has the value `(void*)-1` which is an invalid memory address

## How to Use in Code:
```cpp
void* ptr = mmap(NULL, size, PROT_READ, MAP_PRIVATE, fd, 0);
if (ptr == MAP_FAILED) {
    // Handle error - mapping failed
    perror("mmap failed");
    return -1;
}
// Mapping succeeded - use ptr safely
```

## Required Header:
You must include `<sys/mman.h>` to use `MAP_FAILED`:

```cpp
#include <sys/mman.h>    // Contains MAP_FAILED definition
#include <sys/stat.h>    // For fstat
#include <fcntl.h>       // For open
#include <unistd.h>      // For close
```

In the `MmapHandler` class, the check `mapped_ptr_ != MAP_FAILED && mapped_ptr_ != nullptr` is a defensive programming practice that checks both for the system's failure indicator and null pointer, ensuring the mapping is valid before using it.

This is a POSIX-defined constant, so it's available on Unix-like systems (Linux, macOS, etc.) but not on Windows (where you'd use different APIs like `MapViewOfFile`).