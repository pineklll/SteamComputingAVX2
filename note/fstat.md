## **`fstat` 函数详解**

### 1. 基本定义

**`fstat`** 是一个 POSIX 系统调用，用于获取一个已打开文件（通过文件描述符）的状态信息，如文件大小、修改时间、权限等。

```c
#include <sys/stat.h>
#include <unistd.h>

int fstat(int fd, struct stat *buf);
```

### 2. 函数参数

| 参数 | 类型 | 说明 |
|------|------|------|
| **`fd`** | `int` | 文件描述符（从 `open()` 获得） |
| **`buf`** | `struct stat *` | 指向 `stat` 结构体的指针，用于存储文件信息 |

**返回值**：
- 成功：返回 `0`
- 失败：返回 `-1`，并设置 `errno`

### 3. `struct stat` 结构体

```c
struct stat {
    dev_t     st_dev;     /* 设备 ID */
    ino_t     st_ino;     /* inode 号 */
    mode_t    st_mode;    /* 文件类型和权限 */
    nlink_t   st_nlink;   /* 硬链接数 */
    uid_t     st_uid;     /* 所有者用户 ID */
    gid_t     st_gid;     /* 所有者组 ID */
    dev_t     st_rdev;    /* 设备类型（如果是设备文件） */
    off_t     st_size;    /* 文件大小（字节数）*/
    blksize_t st_blksize; /* 文件系统 I/O 块大小 */
    blkcnt_t  st_blocks;  /* 分配的 512B 块数量 */
    
    /* 时间戳 */
    struct timespec st_atim;  /* 最后访问时间 */
    struct timespec st_mtim;  /* 最后修改时间 */
    struct timespec st_ctim;  /* 最后状态改变时间 */
};
```

### 4. 常用字段解析

#### **`st_size`** - 文件大小
```c
// 获取文件大小（字节数）
struct stat sb;
fstat(fd, &sb);
off_t file_size = sb.st_size;  // off_t 通常为 long 类型
```

#### **`st_mode`** - 文件类型和权限
需要配合以下宏来检查：

| 宏 | 说明 |
|----|------|
| `S_ISREG(m)` | 是否是普通文件 |
| `S_ISDIR(m)` | 是否是目录 |
| `S_ISCHR(m)` | 是否是字符设备 |
| `S_ISBLK(m)` | 是否是块设备 |
| `S_ISFIFO(m)` | 是否是 FIFO/命名管道 |
| `S_ISLNK(m)` | 是否是符号链接 |
| `S_ISSOCK(m)` | 是否是套接字 |

权限检查：
```c
sb.st_mode & S_IRUSR  // 用户读权限
sb.st_mode & S_IWUSR  // 用户写权限
sb.st_mode & S_IXUSR  // 用户执行权限
// 类似的有 S_IRGRP, S_IWGRP, S_IXGRP（组权限）
// 和 S_IROTH, S_IWOTH, S_IXOTH（其他用户权限）
```

### 5. 使用示例

#### 示例 1：获取文件大小（用于 `mmap`）
```c
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>

int main() {
    int fd = open("example.txt", O_RDONLY);
    if (fd == -1) {
        perror("open");
        return 1;
    }
    
    struct stat sb;
    if (fstat(fd, &sb) == -1) {
        perror("fstat");
        close(fd);
        return 1;
    }
    
    printf("文件大小: %ld 字节\n", (long)sb.st_size);
    printf("文件类型: ");
    
    // 检查文件类型
    if (S_ISREG(sb.st_mode))
        printf("普通文件\n");
    else if (S_ISDIR(sb.st_mode))
        printf("目录\n");
    else if (S_ISLNK(sb.st_mode))
        printf("符号链接\n");
    
    close(fd);
    return 0;
}
```

#### 示例 2：完整的 `mmap` 文件映射
```c
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>

int main() {
    // 打开文件
    int fd = open("data.bin", O_RDONLY);
    if (fd == -1) {
        perror("open");
        return 1;
    }
    
    // 获取文件信息
    struct stat sb;
    if (fstat(fd, &sb) == -1) {
        perror("fstat");
        close(fd);
        return 1;
    }
    
    // 检查是否是普通文件（mmap 通常用于普通文件）
    if (!S_ISREG(sb.st_mode)) {
        fprintf(stderr, "错误: 不是普通文件\n");
        close(fd);
        return 1;
    }
    
    // 映射文件到内存
    void *addr = mmap(NULL, sb.st_size, 
                      PROT_READ, 
                      MAP_PRIVATE, 
                      fd, 0);
    
    if (addr == MAP_FAILED) {
        perror("mmap");
        close(fd);
        return 1;
    }
    
    printf("成功映射 %ld 字节文件\n", (long)sb.st_size);
    
    // 使用映射的内存...
    // 例如：打印前10个字节
    printf("前10字节: ");
    for (int i = 0; i < 10 && i < sb.st_size; i++) {
        printf("%02x ", ((unsigned char *)addr)[i]);
    }
    printf("\n");
    
    // 清理
    munmap(addr, sb.st_size);
    close(fd);
    return 0;
}
```

### 6. `fstat` 相关函数家族

| 函数 | 描述 | 区别 |
|------|------|------|
| **`fstat(int fd, ...)`** | 通过文件描述符获取状态 | 最常用，已打开文件 |
| **`stat(const char *path, ...)`** | 通过路径获取状态 | 需要路径，会解引用符号链接 |
| **`lstat(const char *path, ...)`** | 通过路径获取状态 | 不跟隨符号链接，获取链接本身信息 |

```c
// 比较三个函数的区别
struct stat sb;

// 1. fstat - 用于已打开的文件
int fd = open("file", O_RDONLY);
fstat(fd, &sb);  // 获取文件描述符指向的文件信息

// 2. stat - 通过路径获取
stat("file", &sb);  // 如果是符号链接，获取链接目标的信息

// 3. lstat - 通过路径获取（不跟隨链接）
lstat("symlink", &sb);  // 获取符号链接本身的信息
```

### 7. 时间戳处理
```c
// 访问时间戳信息
struct stat sb;
fstat(fd, &sb);

// 现代版本使用 timespec
printf("最后修改时间: %ld.%09ld 秒\n", 
       sb.st_mtim.tv_sec,  // 秒
       sb.st_mtim.tv_nsec); // 纳秒

// 兼容性处理（老系统可能使用 time_t）
#ifdef __APPLE__
    // macOS 使用 st_mtimespec
    printf("修改时间: %ld\n", sb.st_mtimespec.tv_sec);
#elif __linux__
    // Linux 使用 st_mtim
    printf("修改时间: %ld\n", sb.st_mtim.tv_sec);
#endif
```

### 8. 实际应用场景

#### 场景 1：文件完整性检查
```c
int is_file_unchanged(int fd, time_t last_mod_time) {
    struct stat sb;
    if (fstat(fd, &sb) == -1) return -1;
    
    // 比较修改时间
    return (sb.st_mtime == last_mod_time) ? 1 : 0;
}
```

#### 场景 2：安全文件打开
```c
int safe_open(const char *path) {
    struct stat sb1, sb2;
    int fd;
    
    // 先检查文件信息
    if (lstat(path, &sb1) == -1) return -1;
    
    // 只允许普通文件
    if (!S_ISREG(sb1.st_mode)) return -1;
    
    // 打开文件
    fd = open(path, O_RDONLY);
    if (fd == -1) return -1;
    
    // 再次检查（防止TOCTOU竞争条件）
    if (fstat(fd, &sb2) == -1) {
        close(fd);
        return -1;
    }
    
    // 确认是同一个文件（相同 inode 和设备）
    if (sb1.st_ino != sb2.st_ino || sb1.st_dev != sb2.st_dev) {
        close(fd);
        return -1;
    }
    
    return fd;
}
```

### 9. 注意事项

1. **文件描述符有效性**  
   `fstat` 要求文件描述符必须是有效的、已打开的。

2. **文件大小限制**  
   `st_size` 的类型是 `off_t`，可能根据系统定义为 32 位或 64 位。

3. **时间戳精度**  
   不同系统的时间戳精度可能不同（秒、毫秒、纳秒）。

4. **符号链接**  
   `fstat` 跟随符号链接（获取目标文件信息），要获取链接本身信息需先用 `lstat`。

### 10. 错误处理
```c
if (fstat(fd, &sb) == -1) {
    // 常见错误
    switch (errno) {
        case EBADF:   // fd 不是有效的文件描述符
            perror("无效的文件描述符");
            break;
        case ENOENT:  // 文件不存在（可能被删除）
            perror("文件不存在");
            break;
        case EACCES:  // 权限不足
            perror("权限不足");
            break;
        default:
            perror("fstat 失败");
    }
}
```

### 总结

`fstat` 是 Unix/Linux 系统中获取文件状态信息的关键函数，在 `mmap` 场景中主要用于：
- 获取文件大小以确定映射区域大小
- 验证文件类型（确保是普通文件）
- 获取文件元数据用于其他处理

它通过文件描述符操作，比基于路径的 `stat` 更安全高效，特别是在文件已打开的场景下。