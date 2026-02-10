可以，但需要注意C++中字符串拼接的方式与Java不同。以下是几种正确的方法：

## 1. 使用 `+` 运算符（需要至少一个是std::string）
```cpp
#include <string>
#include <iostream>

int main() {
    std::string file_path = "example.txt";
    std::string message = "Filed to map file: " + file_path;
    std::cout << message << std::endl;
    return 0;
}
```

## 2. 使用 `std::string` 的 `append()` 方法
```cpp
#include <string>

std::string file_path = "example.txt";
std::string message = "Filed to map file: ";
message.append(file_path);
```

## 3. 使用 `+=` 运算符
```cpp
#include <string>

std::string file_path = "example.txt";
std::string message = "Filed to map file: ";
message += file_path;
```

## 4. 使用字符串流（适合复杂拼接）
```cpp
#include <sstream>
#include <string>

std::string file_path = "example.txt";
std::stringstream ss;
ss << "Filed to map file: " << file_path;
std::string message = ss.str();
```

## 5. C++20 的 `std::format`（推荐）
```cpp
#include <format>
#include <string>

std::string file_path = "example.txt";
std::string message = std::format("Filed to map file: {}", file_path);
```

## 重要注意事项：
- **不能直接拼接两个C风格字符串**：
  ```cpp
  // 错误：两个字符串字面量不能直接相加
  const char* msg = "Hello" + "World";  // 编译错误
  
  // 正确：至少一个要是std::string
  std::string msg = std::string("Hello") + "World";
  ```

- **性能考虑**：对于多次拼接，使用 `std::ostringstream` 或 `std::format` 通常更高效。

所以你的代码可以这样写：
```cpp
std::string file_path = "some_file.txt";
std::string error_message = "Filed to map file: " + file_path;
```

或者更现代的写法（C++20及以上）：
```cpp
#include <format>
std::string error_message = std::format("Filed to map file: {}", file_path);
```