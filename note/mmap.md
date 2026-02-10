## 什么是 `mmap`？

**`mmap`（Memory Map，内存映射）** 是 Unix/Linux 系统提供的一个系统调用，它可以将文件或设备直接映射到进程的虚拟地址空间中，使应用程序能够像访问内存一样访问文件内容，而无需使用传统的 `read`/`write` 等 I/O 函数。

---

## 函数原型

```c
#include <sys/mman.h>

void *mmap(void *addr, size_t length, int prot, int flags, int fd, off_t offset);
```

---

## 参数详解

| 参数 | 类型 | 说明 |
|------|------|------|
| **`addr`** | `void *` | 建议的映射起始地址（通常设为 `NULL` 由内核自动选择） |
| **`length`** | `size_t` | 要映射的字节数 |
| **`prot`** | `int` | 内存保护标志（读/写/执行权限） |
| **`flags`** | `int` | 映射类型和特性 |
| **`fd`** | `int` | 文件描述符（匿名映射时设为 `-1`） |
| **`offset`** | `off_t` | 文件中的偏移量（通常按页大小对齐） |

---

## 关键参数说明

### 1. **prot（保护模式）**
| 标志 | 含义 |
|------|------|
| `PROT_READ` | 页面可读 |
| `PROT_WRITE` | 页面可写 |
| `PROT_EXEC` | 页面可执行 |
| `PROT_NONE` | 页面不可访问 |

### 2. **flags（映射类型）**
| 标志 | 含义 |
|------|------|
| `MAP_SHARED` | 对映射区的修改会写回文件，其他进程可见 |
| `MAP_PRIVATE` | 创建写时复制（Copy-on-Write）的私有映射 |
| `MAP_ANONYMOUS` | 匿名映射（不基于文件，用于进程间共享内存） |
| `MAP_FIXED` | 必须使用 `addr` 指定的地址（有风险） |
| `MAP_LOCKED` | 将页面锁定在内存中（防止被换出） |

---

## 工作原理

1. **建立映射关系**  
   内核在进程的虚拟地址空间中分配一段连续区域，并将其与文件（或匿名内存）建立映射关系。

2. **延迟加载**  
   实际物理页面并不会立即分配，当进程首次访问某页时，触发**缺页中断**，内核才将文件对应部分加载到物理内存。

3. **访问透明性**  
   进程通过指针直接读写内存，内核在后台处理页面的换入换出、回写等操作。

---

## 使用示例

### 示例 1：文件映射
```c
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>

int main() {
    int fd = open("test.txt", O_RDWR);
    struct stat sb;
    fstat(fd, &sb);
    
    // 将整个文件映射到内存
    char *mapped = mmap(NULL, sb.st_size, 
                        PROT_READ | PROT_WRITE, 
                        MAP_SHARED, fd, 0);
    
    // 直接通过内存操作文件内容
    mapped[0] = 'H';  // 修改第一个字节
    
    // 解除映射
    munmap(mapped, sb.st_size);
    close(fd);
    return 0;
}
```

### 示例 2：匿名映射（进程间共享内存）
```c
// 父进程
void *shared_mem = mmap(NULL, 4096, 
                        PROT_READ | PROT_WRITE,
                        MAP_SHARED | MAP_ANONYMOUS, -1, 0);
memcpy(shared_mem, "Hello", 6);

// fork后子进程可以直接看到 shared_mem 的内容
```

---

## 优点

1. **性能优势**  
   - 减少一次数据拷贝（传统 `read` 需要内核缓冲区 → 用户缓冲区）
   - 支持随机访问，无需 `lseek`
   - 可利用虚拟内存系统进行高效换页

2. **简化编程**  
   - 文件操作转为内存操作
   - 多个进程可共享同一映射（IPC）

3. **惰性加载**  
   - 大文件映射时不会立即占用全部物理内存

---

## 缺点与注意事项

1. **内存对齐**  
   `offset` 通常需为页大小的倍数（`sysconf(_SC_PAGE_SIZE)`）

2. **错误处理**  
   `mmap` 失败返回 `MAP_FAILED`（即 `(void *)-1`），需检查 `errno`

3. **资源管理**  
   必须配对使用 `munmap` 释放映射，否则资源泄漏

4. **文件大小限制**  
   不能映射超过文件大小的区域（可通过 `ftruncate` 扩展文件）

---

## 典型应用场景

| 场景 | 说明 |
|------|------|
| **大文件处理** | 编辑软件、数据库系统处理超大文件 |
| **进程间通信** | 通过 MAP_SHARED 匿名映射实现高效数据共享 |
| **动态链接库** | 系统加载 .so 文件时使用 mmap 映射代码段 |
| **零拷贝网络** | 配合 sendfile 等实现高效网络传输 |
| **内存分配器** | glibc 的 malloc 大块内存时使用 mmap |

---

## 相关函数

| 函数 | 作用 |
|------|------|
| `munmap(addr, length)` | 解除映射 |
| `msync(addr, length, flags)` | 同步修改到文件 |
| `mprotect(addr, len, prot)` | 修改页面保护权限 |
| `madvise(addr, len, advice)` | 提供访问模式建议（如随机/顺序） |

---

## 性能对比

```text
传统 read/write:
    磁盘 → 内核缓冲区 → 用户缓冲区 → 应用程序
                     (2次拷贝)

mmap:
    磁盘 → 内核缓冲区（映射到用户空间）
                     (1次拷贝 + 缺页中断开销)
```

在大文件随机访问场景下，`mmap` 通常有显著优势；但对于小文件顺序读写，系统调用开销可能更小。

---

## 总结

`mmap` 是一种高效的文件与内存交互机制，它通过虚拟内存系统将文件透明地映射到进程地址空间，既简化了编程模型，又提升了I/O性能，是现代操作系统重要的高级特性之一。