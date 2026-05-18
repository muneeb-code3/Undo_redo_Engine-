# � Undo/Redo Engine — Advanced Task Manager

<div align="center">

![C++](https://img.shields.io/badge/C%2B%2B-17-00599C?style=for-the-badge&logo=c%2B%2B)
![License](https://img.shields.io/badge/License-MIT-green?style=for-the-badge)
![Status](https://img.shields.io/badge/Status-Active-brightgreen?style=for-the-badge)

**A sophisticated command-pattern task management system with full undo/redo capabilities.**

[Overview](#overview) • [Features](#features) • [Getting Started](#getting-started) • [Architecture](#architecture) • [Usage](#usage)

</div>

---

## 📋 Overview

This project implements a robust **Command Pattern–based Task Manager** with a complete undo/redo engine. Designed as part of the OOPs lab curriculum, it demonstrates professional-grade object-oriented design principles including:

- **Command Pattern** for encapsulating operations
- **History Management** with bidirectional traversal
- **Clean Architecture** with SOLID principles
- **Type Safety** with modern C++ practices

Perfect for learning advanced OOP concepts or as a foundation for larger task management systems.

---

## ✨ Features

| Feature | Description |
|---------|-------------|
| 📝 **Add Tasks** | Create new tasks with title and description |
| ✏️ **Edit Tasks** | Modify existing task details seamlessly |
| ✅ **Mark Complete** | Toggle task completion status |
| 🗑️ **Delete Tasks** | Remove tasks from the manager |
| ↩️ **Undo Operations** | Revert the last performed action |
| ↪️ **Redo Operations** | Restore undone actions |
| 🏗️ **Command Pattern** | Encapsulated, reusable command objects |
| 💾 **History Management** | Complete command history with navigation |
| 🔒 **Type Safe** | Modern C++ with compile-time safety |

---

## 🚀 Getting Started

### Prerequisites

- **C++ Compiler**: Supporting C++17 or later
  - GCC 7.0+
  - Clang 5.0+
  - MSVC 2017+
- **Build Tool** (optional): Make, CMake, or IDE

### Installation

```bash
# Clone the repository
git clone <your-repo-url>
cd Undo_redo_Engine

# Compile
g++ -std=c++17 -Wall -Wextra -O2 -o task_manager main.cpp

# Run
./task_manager
```

### Quick Build on Windows (Visual Studio)

1. Create a new C++ project
2. Copy the header files (`.h`) to your project
3. Create a `main.cpp` driver program
4. Build and run

---

## 🏗️ Architecture

### Class Hierarchy

```
┌─────────────────┐
│   Command       │  (Abstract Base)
└────────┬────────┘
         │
    ┌────┼────┬────┬──────────────┐
    │    │    │    │              │
    ▼    ▼    ▼    ▼              ▼
[Add] [Edit] [Delete] [MarkComplete]
```

### Core Components

**Task.h**
- Represents a single task with title, description, and completion status
- Lightweight data model

**TaskList.h**
- Manages collection of tasks
- Provides task retrieval and storage operations

**Command.h**
- Abstract base class for all commands
- Defines `execute()` and `undo()` interface

**Concrete Commands**
- `AddTaskCommand.h` — Creates new tasks
- `EditTaskCommand.h` — Modifies task properties
- `DeleteTaskCommand.h` — Removes tasks
- `MarkCompleteCommand.h` — Toggles completion state

**CommandHistory.h**
- Maintains command history stack
- Implements undo/redo with pointer-based navigation
- O(1) history traversal

---

## 🧭 Usage

### Basic Example

```cpp
#include "Task.h"
#include "TaskList.h"
#include "CommandHistory.h"
#include "AddTaskCommand.h"

int main() {
    TaskList tasks;
    CommandHistory history;
    
    // Add a task
    auto addCmd = std::make_shared<AddTaskCommand>(
        tasks, "Complete project", "Due Friday"
    );
    addCmd->execute();
    history.executeCommand(addCmd);
    
    // Undo
    history.undo();
    
    // Redo
    history.redo();
    
    return 0;
}
```

### CLI Interaction (Example)

```
Task Manager > add "Write documentation"
✓ Task added (ID: 1)

Task Manager > list
  1. [ ] Write documentation

Task Manager > complete 1
✓ Task marked complete

Task Manager > undo
↩️  Undid: Mark Complete

Task Manager > redo
↪️  Redid: Mark Complete

Task Manager > quit
Goodbye!
```

---

## 📁 Project Structure

```
Undo_redo_Engine/
├── Task.h                    # Task data model
├── TaskList.h               # Task container & operations
├── Command.h                # Command interface (abstract)
├── AddTaskCommand.h         # Add task implementation
├── EditTaskCommand.h        # Edit task implementation
├── DeleteTaskCommand.h      # Delete task implementation
├── MarkCompleteCommand.h    # Mark complete implementation
├── CommandHistory.h         # Undo/redo engine
└── README.md               # This file
```

---

## 🎓 Learning Objectives

This project teaches:

- ✅ Command Pattern design
- ✅ Encapsulation and abstraction
- ✅ Polymorphism in practice
- ✅ Memory management with smart pointers
- ✅ History/undo-redo patterns
- ✅ SOLID principles application
- ✅ Modern C++ best practices

---

## 🔧 Design Patterns Used

### 1. **Command Pattern**
Each operation is encapsulated as an object, enabling:
- Queuing of operations
- Undo/redo functionality
- Operation logging
- Decoupling invoker from receiver

### 2. **Memento Pattern** (implicitly)
Commands store state needed for undo operations

### 3. **Stack Pattern**
History uses stacks for undo/redo navigation

---

## 📊 Time Complexity

| Operation | Complexity |
|-----------|-----------|
| Execute Command | O(1) |
| Undo | O(1) |
| Redo | O(1) |
| Task Lookup | O(n) |
| Add Task | O(1) |

---

## 🤝 Contributing

We welcome contributions! Here's how:

1. **Fork** the repository
2. **Create** a feature branch: `git checkout -b feature/amazing-feature`
3. **Commit** your changes: `git commit -m 'Add amazing feature'`
4. **Push** to the branch: `git push origin feature/amazing-feature`
5. **Open** a Pull Request

### Guidelines
- Follow C++ style conventions (camelCase for variables, PascalCase for classes)
- Write clear commit messages
- Add comments for complex logic
- Test your changes thoroughly

---

## 📝 License

This project is licensed under the **MIT License** — see the [LICENSE](LICENSE) file for details.

```
MIT License

Copyright (c) 2024

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction...
```

---

## 💡 Tips & Tricks

- **Smart Pointers**: Use `std::shared_ptr<Command>` for safe memory management
- **Const Correctness**: Mark read-only methods as `const`
- **Move Semantics**: Leverage move constructors for efficiency
- **Exception Safety**: Consider exception guarantees in command execution

---

## 🆘 Troubleshooting

**Issue**: Undo not working after command execution
- **Solution**: Ensure `CommandHistory::executeCommand()` is called, not just `command->execute()`

**Issue**: Memory leaks in history
- **Solution**: Use smart pointers (`shared_ptr`, `unique_ptr`) instead of raw pointers

**Issue**: Compilation errors
- **Solution**: Verify C++17 or later is enabled (`-std=c++17` flag)

---

## 🔗 Related Resources

- [Command Pattern (Refactoring Guru)](https://refactoring.guru/design-patterns/command)
- [Undo/Redo Implementation Guide](https://en.wikipedia.org/wiki/Undo)
- [Modern C++ Best Practices](https://github.com/isocpp/CppCoreGuidelines)

---

<div align="center">

### 🌟 If this project helped you, please give it a star!

**Made with ❤️ for the OOPs Lab**

[Back to Top](#-undoredo-engine--advanced-task-manager)

</div>