# Compilation and Build Guide

## Table of Contents
1. [Prerequisites](#prerequisites)
2. [Quick Start](#quick-start)
3. [Detailed Build Instructions](#detailed-build-instructions)
4. [Troubleshooting](#troubleshooting)
5. [Advanced Options](#advanced-options)

---

## Prerequisites

### Required
- **Compiler**: C++11 compatible (g++, clang, or MSVC)
- **Build Tool**: make (optional, or use g++ directly)
- **Terminal**: Command prompt or shell
- **Files**: All 16 project files in same directory

### System Requirements

#### Linux/Mac
- g++ or clang installed
- Check: `g++ --version`

#### Windows
- Option 1: MinGW (g++ for Windows)
- Option 2: Visual Studio with C++ support
- Option 3: WSL (Windows Subsystem for Linux)

### Verify Installation

```bash
# Check g++ version
g++ --version

# Check C++11 support
g++ -std=c++11 --version
```

---

## Quick Start

### One-Line Build (All Platforms)

```bash
g++ -std=c++11 *.cpp -o undo_redo
```

### Run the Program

```bash
# Linux/Mac
./undo_redo

# Windows (Command Prompt)
undo_redo.exe

# Windows (Git Bash)
./undo_redo.exe
```

### Expected Result

```
=====================================
  UNDO/REDO COMMAND HISTORY ENGINE
=====================================

Test 1: Add 'Buy Groceries'
Executed: Add task: Buy Groceries

Tasks:
[1] Buy Groceries

... (all tests pass) ...

All tests completed successfully!
Undo/Redo system working perfectly!
```

---

## Detailed Build Instructions

### Step 1: Verify Files Are Present

```bash
# List all files (Linux/Mac)
ls *.h *.cpp

# List all files (Windows)
dir *.h *.cpp
```

You should see:
```
Command.h
Task.h
TaskList.h
AddTaskCommand.h
DeleteTaskCommand.h
EditTaskCommand.h
MarkCompleteCommand.h
CommandHistory.h
Task.cpp
TaskList.cpp
CommandHistory.cpp
AddTaskCommand.cpp
DeleteTaskCommand.cpp
EditTaskCommand.cpp
MarkCompleteCommand.cpp
main.cpp
```

### Step 2: Check Compiler

```bash
g++ --version
```

Should output something like:
```
g++ (Ubuntu 11.2.0-19ubuntu1) 11.2.0
...
```

### Step 3: Compile

```bash
# Standard compilation
g++ -std=c++11 *.cpp -o undo_redo

# Or with explicit file list (if *.cpp doesn't work)
g++ -std=c++11 Task.cpp TaskList.cpp CommandHistory.cpp \
    AddTaskCommand.cpp DeleteTaskCommand.cpp EditTaskCommand.cpp \
    MarkCompleteCommand.cpp main.cpp -o undo_redo
```

### Step 4: Run

```bash
./undo_redo
```

### Step 5: Verify Output

Program should print all 16 test results and end with:
```
All tests completed successfully!
Undo/Redo system working perfectly!
```

---

## Troubleshooting

### Error: "command not found: g++"

**Problem**: g++ is not installed or not in PATH

**Solutions**:

#### Linux (Ubuntu/Debian)
```bash
sudo apt-get update
sudo apt-get install build-essential
```

#### Linux (Red Hat/CentOS)
```bash
sudo yum groupinstall "Development Tools"
```

#### Mac
```bash
xcode-select --install
```

#### Windows (MinGW)
1. Download from: https://www.mingw-w64.org/
2. Install and add to PATH
3. Restart terminal

### Error: "undefined reference to 'Task::Task'"

**Problem**: Not all .cpp files are being compiled

**Solution**: Make sure you're in the right directory with all files:
```bash
# Check you're in the right directory
pwd  # Shows current directory

# Check files exist
ls *.cpp *.h

# Compile all files explicitly
g++ -std=c++11 Task.cpp TaskList.cpp CommandHistory.cpp \
    AddTaskCommand.cpp DeleteTaskCommand.cpp EditTaskCommand.cpp \
    MarkCompleteCommand.cpp main.cpp -o undo_redo
```

### Error: "fatal error: Task.h: No such file or directory"

**Problem**: Working in wrong directory or files aren't there

**Solution**:
```bash
# Make sure all files are in current directory
ls Task.h

# If not found, change to correct directory
cd path/to/project

# Then compile
g++ -std=c++11 *.cpp -o undo_redo
```

### Error: "error: ISO C++ forbids declaration of 'Task' with no type"

**Problem**: Missing #include in .h or .cpp file

**Solution**: Each .cpp file should include its .h first:
```cpp
#include "Task.h"     // Not <Task.h>
#include <iostream>
```

### Error: "error: C++11 features are not enabled"

**Problem**: Compiler doesn't have -std=c++11 flag

**Solution**: Always use the flag:
```bash
g++ -std=c++11 *.cpp -o undo_redo   # Correct
g++ *.cpp -o undo_redo               # Wrong
```

### Program Compiles But Crashes

**Problem**: Runtime error

**Solution**:
1. Check stack is not empty before undo/redo
2. Verify all tasks are initialized
3. Add debug output:
```cpp
std::cout << "Debug: value = " << value << std::endl;
```

### Program Runs But Tests Fail

**Problem**: Logic error

**Solutions**:
1. Check array bounds in TaskList
2. Verify count variable is correct
3. Check ID matching in getTask()
4. Verify undo/redo logic

---

## Advanced Options

### Compilation with Debug Symbols

```bash
g++ -std=c++11 -g *.cpp -o undo_redo_debug
```

Use with debugger:
```bash
gdb ./undo_redo_debug
```

### Compilation with Optimization

```bash
g++ -std=c++11 -O2 *.cpp -o undo_redo_fast
```

Benefits: Faster execution (very minimal for this project)

### Compilation with All Warnings

```bash
g++ -std=c++11 -Wall -Wextra *.cpp -o undo_redo
```

Catches potential issues (recommended)

### Compilation with Maximum Warnings

```bash
g++ -std=c++11 -Wall -Wextra -Wpedantic -Wshadow *.cpp -o undo_redo
```

Very strict, catches even minor issues

### Creating a Makefile (Optional)

Create file named `Makefile`:

```makefile
CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra
SOURCES = Task.cpp TaskList.cpp CommandHistory.cpp \
          AddTaskCommand.cpp DeleteTaskCommand.cpp \
          EditTaskCommand.cpp MarkCompleteCommand.cpp main.cpp
OBJECTS = $(SOURCES:.cpp=.o)
TARGET = undo_redo

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $<

clean:
	rm -f $(OBJECTS) $(TARGET)

run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run
```

Then use:
```bash
make          # Build
make run      # Run
make clean    # Clean
```

### Using IDE (Optional)

#### VS Code
1. Install C++ extension
2. Create `.vscode/tasks.json`:
```json
{
  "version": "2.0.0",
  "tasks": [
    {
      "label": "build",
      "command": "g++",
      "args": ["-std=c++11", "${workspaceFolder}/*.cpp", "-o", "${workspaceFolder}/undo_redo"],
      "group": {"kind": "build", "isDefault": true}
    }
  ]
}
```
3. Press Ctrl+Shift+B to build

#### Visual Studio
1. Create new C++ Console Project
2. Add all .cpp and .h files
3. Right-click project → Properties
4. Set C++ Standard to C++11 or later
5. Build → Build Solution (Ctrl+Shift+B)

#### Code::Blocks
1. File → New → Project → Console Application (C++)
2. Add all .cpp files (drag & drop)
3. Project → Build Options → C++ Standard (C++11)
4. Build → Rebuild (Ctrl+F11)

---

## Compilation Verification Checklist

Before running the program:

- [ ] All 16 files present in directory
- [ ] Compiler installed and accessible (`g++ --version`)
- [ ] Correct directory: `ls Task.h` returns file
- [ ] Compilation command: `g++ -std=c++11 *.cpp -o undo_redo`
- [ ] No errors (red text) in compilation output
- [ ] No undefined reference errors
- [ ] Executable created: `ls undo_redo` or `dir undo_redo.exe`

---

## Running the Program

### Standard Execution

```bash
./undo_redo
```

### Redirect Output to File (Linux/Mac)

```bash
./undo_redo > output.txt
cat output.txt
```

### Pipe Through Less (Linux/Mac)

```bash
./undo_redo | less
```

### Measure Execution Time (Linux/Mac)

```bash
time ./undo_redo
```

### Run with Valgrind Memory Check (Linux)

```bash
valgrind ./undo_redo
```

---

## File Sizes After Compilation

| Component | Size |
|-----------|------|
| Executable | ~50-100 KB |
| Object files (.o) | ~10-20 KB each (temp) |
| Total source | ~15 KB |

---

## C++11 Compiler Compatibility

| Compiler | Version | Command |
|----------|---------|---------|
| g++ | 4.7+ | g++ -std=c++11 |
| clang | 3.1+ | clang++ -std=c++11 |
| MSVC | 2012+ | cl /std:c++11 |

### Using Clang Instead of g++

```bash
clang++ -std=c++11 *.cpp -o undo_redo
```

### Using MSVC (Windows)

```bash
cl /std:c++11 /EHsc *.cpp
```

---

## Common Compilation Flags Explained

| Flag | Meaning |
|------|---------|
| -std=c++11 | Enable C++11 features |
| -o name | Output file name |
| -g | Include debug symbols |
| -O2 | Optimization level 2 |
| -Wall | Enable all warnings |
| -Wextra | Enable extra warnings |
| -Wpedantic | Very strict checking |

---

## Next Steps After Compilation

1. **Run the program**: `./undo_redo`
2. **Verify tests pass**: All 16 tests should complete
3. **Study the output**: Understand what each test does
4. **Modify main.cpp**: Create your own tests
5. **Review the code**: Read through .cpp implementations

---

## Summary

### Quick Build Command
```bash
g++ -std=c++11 *.cpp -o undo_redo && ./undo_redo
```

### Separate Build and Run
```bash
g++ -std=c++11 *.cpp -o undo_redo
./undo_redo
```

### With All Warnings
```bash
g++ -std=c++11 -Wall -Wextra *.cpp -o undo_redo
./undo_redo
```

---

## Getting Help

If compilation fails:
1. Check compiler is installed
2. Verify all files are present
3. Use explicit file list instead of *.cpp
4. Check for typos in filenames
5. Look at full error message (not just first line)
6. Try with absolute path to compiler

---

## Conclusion

Building this project should be straightforward:
- ✅ One command: `g++ -std=c++11 *.cpp -o undo_redo`
- ✅ Then run: `./undo_redo`
- ✅ See tests pass

If issues occur, this guide covers troubleshooting!
