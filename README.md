# BreakpadEasy

这个项目将 Google Breakpad 封装为易用的动态库，提供简单的 API 来集成崩溃报告功能。

> **注意**：目前仅支持 Linux 平台。

## 特性

- **使用 CMake 编译更易集成**：提供标准的 CMake 构建系统，方便集成到现有项目中
- **支持生成动态库**：生成的动态库仅 2.0M，相比原 Breakpad 静态库的 33M 大幅减小
- **封装为单个头文件更简单易用**：提供简洁的 API 接口，降低使用复杂度

## 依赖项

### Google Breakpad

本项目使用 Git 子模块管理 Google Breakpad 依赖。Breakpad 需要 LSS (Linux Syscall Support) 库。

```bash
# 初始化并更新子模块
git submodule update --init --recursive

# 手动下载 LSS（因为 Breakpad 的 .gitignore 忽略了 LSS）
cd src/third_party/breakpad
git clone https://chromium.googlesource.com/linux-syscall-support src/third_party/lss
```

## 安装

### 从源码构建

```bash
mkdir -p build && cd build
cmake -DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX=/usr/local ..
make -j$(nproc)
sudo make install
```

## 使用方法

### 在 CMake 项目中使用

```cmake
find_package(BreakpadEasy REQUIRED)
target_link_libraries(your_target PRIVATE BreakpadEasy::breakpadeasy)
```

### 示例代码

```cpp
#include <breakpadeasy/crash_handler.h>

int main() {
    // 初始化崩溃处理器
    BreakpadEasy::CrashHandler crash_handler("/path/to/dumps");
    
    // 你的代码...
    return 0;
}
```

## 工具

### dump_syms 工具

用于从带有调试信息的可执行文件中提取符号信息：

```bash
dump_syms path/to/executable > path/to/output.sym
```

### minidump_stackwalk 工具

用于分析崩溃转储文件：

```bash
minidump_stackwalk /path/to/crash_dump.dmp /path/to/symbols
```

## 许可证

本项目采用 BSD 3-Clause 许可证。详见 [LICENSE](LICENSE) 文件。
