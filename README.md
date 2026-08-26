# MAGI-CAT 

**[MAGI SUPERCOMPUTER] BARE-METAL I/O UTILITY**

A microscopic, brutalist clone of the Unix `cat` command written in C++. This tool intentionally bypasses the C++ Standard Library (`std::ifstream`, `std::cout`) to interface directly with the Linux kernel's Virtual File System (VFS) using raw POSIX system calls.

## ⚙️ Core Architecture

- **Zero Abstraction:** Exclusively utilizes `open()`, `read()`, `write()`, and `close()` for raw file I/O operations.
- **Kernel-Direct Memory Paging:** Allocates a strict 4KB (`4096` bytes) buffer in user-space to perfectly align with standard Linux memory pages, ensuring maximum throughput with minimal context switching.
- **Hardware Optimized:** Compiled with `-O3 -march=native` to ruthlessly leverage the specific instruction sets of the host CPU.
- **Strict Error Handling:** Captures and reports raw `errno` hardware/allocation faults via `stderr` with full ANSI MAGI theming.

## 🚀 Compilation & Execution

Compile the heavily optimized binary:
```bash
g++ -O3 -march=native src/main.cpp -o bin/magi-cat
