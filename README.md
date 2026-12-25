# System

Small command-line tools in C++ that inspect a Linux or macOS machine from a security point of view.

## Tools

| Tool | What it shows |
|------|---------------|
| `linuxos` | Operating system, version, kernel, architecture |
| `localhost` | Hostname, CPU, memory, IPv4 addresses |
| `lprocess` | Running processes per user, and processes started from a temp folder |
| `secdisks` | Mounted disks and their usage, with a warning when one is almost full |
| `softwarenv` | Installed packages, compilers, interpreters, SUID programs |

## Build

Requires a C++17 compiler and CMake.

```bash
cmake -S . -B build
cmake --build build
```

## Usage

```bash
./build/linuxos
./build/localhost
./build/lprocess      
./build/secdisks
./build/softwarenv
```

Example:

```text
$ ./build/linuxos
OS:       Debian GNU/Linux 13 (trixie)
Version:  13
Kernel:   Linux 6.12.48-amd64
Arch:     x86_64
```

## Project structure

```
include/utils.h     shared helpers (read a file, run a command, trim text ...)
src/utils.cpp
src/<tool>.cpp      one file per tool, each with its own main()
CMakeLists.txt
```

Linux and macOS differences are handled with `#if defined(__linux__)` / `#elif defined(__APPLE__)` blocks.

