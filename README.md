# Logger 日志库

这是一个简单易用的C++日志库，支持多级别日志记录、文件读写、格式化输出等功能。

## 功能特性

- 支持5种日志级别：DEBUG、INFO、WARNING、ERROR、CRITICAL
- 日志自动添加时间戳
- 支持将日志写入文件并从文件读取
- 提供格式化输出功能
- 简单易用的API接口

## 使用方法

### 基本使用

```cpp
#include "Logger.hpp"
#include <iostream>

int main()
{
    // 创建日志对象并打开日志文件
    Logger logger;
    logger.open("test.log");
    
    // 添加不同级别的日志
    logger.add(DEBUG, "调试信息");
    logger.add(INFO, "普通信息");
    logger.add(WARNING, "警告信息");
    logger.add(ERROR, "错误信息");
    logger.add(CRITICAL, "严重错误信息");
    
    // 将日志写入文件
    logger.write();
    
    // 读取并打印日志内容
    logger.read();
    logger.print();
    
    // 关闭日志文件
    logger.close();
    
    return 0;
}
```

### 编译方法

使用Visual Studio编译器：

```bash
cl testLogger.cpp /EHsc /Fe:testLogger
```

使用GCC编译器：

```bash
g++ testLogger.cpp -o testLogger
```

## API 参考

### 构造函数

```cpp
Logger();  // 默认构造函数
Logger(const std::string& filename);  // 指定文件名的构造函数
```

### 核心方法

- `void open(const std::string& filename)`: 打开日志文件
- `void add(LogLevel level, std::string message)`: 添加日志条目
- `void write()`: 将日志写入文件
- `void read()`: 从文件读取日志
- `void print() const`: 打印日志内容到控制台
- `void clear()`: 清空内存中的日志条目
- `void close()`: 关闭日志文件

### 操作符重载

- `std::ostream& operator<<(std::ostream& os, const Logger& logger)`: 输出操作符重载
- `LogEntry operator[](uint64 index) const`: 索引操作符重载，获取指定索引的日志条目

## 日志格式

每条日志包含以下信息：

```
[日志级别]		[时间戳]	[消息内容]
```

其中时间戳是从纪元时间开始的秒数，包含微秒精度。

## 注意事项

- 日志文件以追加模式打开，不会覆盖已有内容
- 确保在程序结束前调用`close()`方法关闭文件，或依靠析构函数自动关闭
- 支持读取包含空格的日志消息

## 许可证

GPL-3.0 License

本项目采用GNU通用公共许可证（GPL-3.0）发布。这意味着您可以自由地使用、修改和分发本软件，但如果您修改了本软件并分发修改后的版本，您必须以相同的许可证发布这些修改，并提供源代码。