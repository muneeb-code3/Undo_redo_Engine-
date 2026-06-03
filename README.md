# Undo/Redo Command History Engine

## Project Overview

This is a complete C++11 implementation of an **Undo/Redo Command History Engine** using the **Command Design Pattern**. The project demonstrates professional-grade Object-Oriented Programming principles and is suitable for portfolios, interviews, and academic submissions.

## Features

✅ **Add Tasks** - Create new tasks with unique IDs  
✅ **Edit Tasks** - Modify task names  
✅ **Delete Tasks** - Remove tasks with restoration capability  
✅ **Mark Complete** - Toggle task completion status  
✅ **Undo** - Reverse any action  
✅ **Redo** - Restore undone actions  
✅ **Full Test Suite** - 16 comprehensive tests demonstrating all features  

## Architecture

### Design Pattern: Command Pattern

The project implements the **Command Design Pattern**, one of the most important design patterns in software engineering.

### Class Hierarchy

```
Command (Abstract Base)
├── AddTaskCommand
├── DeleteTaskCommand
├── EditTaskCommand
└── MarkCompleteCommand

CommandHistory (Invoker)
├── undoStack (std::stack)
└── redoStack (std::stack)

Task (Data Object)
└── TaskList (Collection)
```

### OOP Principles Demonstrated

| Principle | Implementation |
|-----------|-----------------|
| **Inheritance** | 4 command classes inherit from Command base class |
| **Polymorphism** | CommandHistory calls execute() on any Command type |
| **Encapsulation** | Private data members with public getter/setter methods |
| **Abstraction** | Pure virtual functions define the interface |

## Project Structure

```
undo_redo_project/
├── README.md                      (This file)
├── ARCHITECTURE.md                (Detailed design documentation)
├── COMPILATION.md                 (Build instructions)
│
├── Header Files (Interfaces)
│   ├── Command.h                  (Abstract base class)
│   ├── Task.h                     (Single task object)
│   ├── TaskList.h                 (Task collection)
│   ├── AddTaskCommand.h           (Add command)
│   ├── DeleteTaskCommand.h        (Delete command)
│   ├── EditTaskCommand.h          (Edit command)
│   ├── MarkCompleteCommand.h      (Mark complete command)
│   └── CommandHistory.h           (Undo/Redo manager)
│
├── Implementation Files
│   ├── Task.cpp                   (Task implementation)
│   ├── TaskList.cpp               (TaskList implementation)
│   ├── CommandHistory.cpp         (CommandHistory implementation)
│   ├── AddTaskCommand.cpp         (AddTaskCommand implementation)
│   ├── DeleteTaskCommand.cpp      (DeleteTaskCommand implementation)
│   ├── EditTaskCommand.cpp        (EditTaskCommand implementation)
│   ├── MarkCompleteCommand.cpp    (MarkCompleteCommand implementation)
│   └── main.cpp                   (Test suite with 16 tests)
│
└── Build Artifacts
    └── undo_redo                  (Compiled executable)
```

## Quick Start

### Prerequisites
- C++11 compatible compiler (g++, clang, or MSVC)
- Terminal/Command Prompt
- Basic understanding of C++ and OOP

### Compilation

Navigate to the project directory and run:

```bash
g++ -std=c++11 *.cpp -o undo_redo
```

### Execution

Run the compiled program:

```bash
./undo_redo          # Linux/Mac
undo_redo.exe        # Windows
```

### Expected Output

The program will run 16 comprehensive tests showing:
- Adding tasks
- Editing task names
- Marking tasks complete
- Deleting tasks
- Undoing operations
- Redoing operations
- Stack management

All tests should pass with output like:
```
=====================================
  UNDO/REDO COMMAND HISTORY ENGINE
=====================================

Test 1: Add 'Buy Groceries'
Executed: Add task: Buy Groceries

Tasks:
[1] Buy Groceries

Test 2: Add 'Study C++'
Executed: Add task: Study C++
...
All tests completed successfully!
Undo/Redo system working perfectly!
```

## File Descriptions

### Headers (Week 2 - Architecture)

#### Command.h
- **Purpose**: Abstract base class defining the command interface
- **Key Methods**: execute(), undo(), getLabel()
- **Key Concept**: Pure virtual functions enforce derived class implementation

#### Task.h
- **Purpose**: Represents a single task
- **Members**: id (string), name (string), isComplete (bool)
- **Key Methods**: getters, setters, display()

#### TaskList.h
- **Purpose**: Manages collection of tasks
- **Key Methods**: addTask(), getTask(), removeTask(), display()
- **Data Structure**: Array of Task pointers (up to 100 tasks)

#### AddTaskCommand.h / DeleteTaskCommand.h / EditTaskCommand.h / MarkCompleteCommand.h
- **Purpose**: Concrete command implementations
- **Inheritance**: All inherit from Command
- **Key Feature**: Each saves state needed for undo operation

#### CommandHistory.h
- **Purpose**: Manages undo/redo stacks
- **Key Data**: undoStack, redoStack (std::stack<Command*>)
- **Key Methods**: execute(), undo(), redo(), printHistory()

### Implementation Files (Week 3 - Execution)

#### Task.cpp (~26 lines)
- Constructor initialization
- Getter method implementations
- Setter method implementations
- Display method for console output

#### TaskList.cpp (~41 lines)
- Constructor (initializes count to 0)
- addTask() - adds to array at position count
- getTask() - linear search by ID
- removeTask() - removes and shifts array elements
- display() - prints all tasks

#### CommandHistory.cpp (~56 lines)
- execute() - runs command and pushes to undo stack
- undo() - reverses last command
- redo() - restores last undone command
- printHistory() - displays stack sizes

#### AddTaskCommand.cpp (~17 lines)
- Constructor stores taskList and task pointers
- execute() delegates to taskList->addTask()
- undo() delegates to taskList->removeTask()
- getLabel() returns description

#### DeleteTaskCommand.cpp (~21 lines)
- **Important**: Saves deleted task internally
- execute() finds and removes task
- undo() restores the saved task
- getLabel() returns description

#### EditTaskCommand.cpp (~18 lines)
- Stores old name and new name
- execute() changes to new name
- undo() restores old name
- getLabel() returns description

#### MarkCompleteCommand.cpp (~17 lines)
- Saves previous completion status
- execute() toggles status
- undo() restores previous status
- getLabel() returns description

#### main.cpp (~120 lines)
- Complete test suite with 16 tests
- Demonstrates all features
- Shows undo and redo working
- Verifies polymorphism and stack management

## How It Works

### The Command Pattern Explained

1. **Create a Command**: When user performs an action, a command object is created
   ```cpp
   Task* t = new Task("1", "Buy Groceries");
   AddTaskCommand* cmd = new AddTaskCommand(&taskList, t);
   ```

2. **Execute the Command**: The command modifies the system state
   ```cpp
   history.execute(cmd);  // Calls cmd->execute()
   ```

3. **Store for Undo**: The command is pushed onto the undo stack
   ```cpp
   undoStack.push(cmd);
   ```

4. **Undo When Needed**: Pop the last command and reverse it
   ```cpp
   history.undo();  // Calls cmd->undo()
   ```

5. **Redo if Desired**: Pop from redo stack and execute again
   ```cpp
   history.redo();  // Calls cmd->execute() again
   ```

### Key Insight: Polymorphism in Action

CommandHistory doesn't know or care which command type it's working with:

```cpp
void CommandHistory::execute(Command* cmd) {
    cmd->execute();  // Calls correct execute() based on actual type
    undoStack.push(cmd);
}
```

When `cmd` points to AddTaskCommand, AddTaskCommand::execute() runs.
When `cmd` points to DeleteTaskCommand, DeleteTaskCommand::execute() runs.
This is **polymorphism** - one interface, many implementations!

## Code Statistics

| Metric | Value |
|--------|-------|
| **Total Lines of Code** | ~400 lines |
| **Header Files** | 8 files |
| **Implementation Files** | 8 files |
| **Main Program** | 1 file |
| **Classes** | 8 classes |
| **Pure Virtual Methods** | 3 (in Command) |
| **Override Methods** | 12 (in subclasses) |
| **Test Cases** | 16 tests |

## Compilation Variants

### Standard Compilation
```bash
g++ -std=c++11 *.cpp -o undo_redo
```

### With Debug Symbols
```bash
g++ -std=c++11 -g *.cpp -o undo_redo
```

### With Optimization
```bash
g++ -std=c++11 -O2 *.cpp -o undo_redo
```

### With All Warnings
```bash
g++ -std=c++11 -Wall -Wextra *.cpp -o undo_redo
```

## Testing

### Automated Tests
The main.cpp file contains 16 automated tests covering:

✅ Adding single and multiple tasks  
✅ Displaying tasks  
✅ Editing task names  
✅ Marking tasks complete/incomplete  
✅ Deleting tasks  
✅ Undoing individual operations  
✅ Undoing multiple operations  
✅ Redoing operations  
✅ Multiple redo operations  
✅ Stack state verification  

### Manual Testing

You can modify main.cpp to test specific scenarios:

```cpp
// Example: Test just add and undo
Task* t = new Task("1", "Test Task");
AddTaskCommand* cmd = new AddTaskCommand(&taskList, t);

history.execute(cmd);
taskList.display();  // Should show task

history.undo();
taskList.display();  // Should be empty
```

## Use Cases

### Academic Learning
- Study object-oriented design principles
- Understand the Command Design Pattern
- Learn about polymorphism and virtual functions
- Practice C++11 syntax and features

### Portfolio
- Demonstrate understanding of design patterns
- Show professional code quality
- Illustrate OOP principles implementation
- Prove ability to build complete systems

### Interview Preparation
- Explain design pattern usage
- Discuss trade-offs and design decisions
- Demonstrate knowledge of C++ STL (std::stack)
- Show understanding of memory management

## Extensions and Improvements

### Possible Enhancements
1. **MacroCommand** - Group multiple commands
2. **File I/O** - Save/load task list
3. **GUI Interface** - Visual task manager
4. **Undo Limit** - Limit stack size
5. **Command Descriptions** - More detailed logging
6. **Task Priorities** - Add priority levels
7. **Due Dates** - Track task deadlines
8. **Categories** - Organize tasks by category

## Real-World Applications

This pattern is used in:
- **Text Editors**: Undo/Redo in Word, VS Code, Sublime
- **Drawing Software**: Photoshop, GIMP
- **Version Control**: Git, SVN
- **Database Systems**: Transaction management
- **Game Development**: Action history for player actions
- **UI Frameworks**: Event handling and command routing

## Learning Outcomes

After studying this project, you will understand:

1. **Command Pattern** - When and why to use it
2. **Inheritance** - Creating class hierarchies
3. **Polymorphism** - Runtime method dispatch
4. **Virtual Functions** - How they work in C++
5. **Encapsulation** - Hiding internal state
6. **Abstraction** - Defining interfaces
7. **STL Containers** - Using std::stack
8. **Memory Management** - Pointers and dynamic allocation
9. **Stack Data Structure** - LIFO behavior
10. **Design Patterns** - Professional software design

## Interview Questions You Can Answer

After building this project:

**Q: Explain your undo/redo system**
A: "I use the Command Pattern. Each action is an object that knows how to execute and undo itself. CommandHistory manages two stacks for undo/redo. Polymorphism means the same interface works for all command types."

**Q: Why use virtual functions?**
A: "Virtual functions enable polymorphism. CommandHistory calls execute() without knowing the command type. The correct method runs at runtime based on actual object type."

**Q: How is encapsulation shown?**
A: "Each command encapsulates state needed for undo. DeleteTaskCommand saves the deleted task internally. The outside world never directly accesses this state."

**Q: What if you need to add a new command type?**
A: "Just inherit from Command, implement execute/undo/getLabel, and it works immediately. No existing code needs modification. That's the power of the design pattern."

## Troubleshooting

### Compilation Errors

**Error**: `undefined reference to 'Task::Task'`
- **Solution**: Make sure all .cpp files are included in compilation

**Error**: `'Command' has unimplemented virtual method`
- **Solution**: Ensure all derived classes implement all pure virtual methods

### Runtime Issues

**Issue**: Program crashes when undoing
- **Cause**: Stack might be empty
- **Solution**: Check if undoStack.empty() before calling top()

**Issue**: Task doesn't appear after undo
- **Cause**: removeTask() not working correctly
- **Solution**: Verify array shifting logic in removeTask()

## Performance Characteristics

| Operation | Time Complexity | Space Complexity |
|-----------|-----------------|------------------|
| Add Task | O(1) | O(1) |
| Get Task | O(n) | O(1) |
| Delete Task | O(n) | O(1) |
| Execute Command | O(1) | O(1) |
| Undo | O(1) | O(1) |
| Redo | O(1) | O(1) |

Where n = number of tasks

## Credits and References

### Design Pattern Reference
- Gang of Four: "Design Patterns: Elements of Reusable Object-Oriented Software"
- Command Pattern: Used widely in professional software

### C++ References
- cppreference.com - C++ Standard Library Documentation
- ISO/IEC 14882:2011 - C++11 Standard

## License

This project is created for educational purposes. Feel free to use, modify, and distribute for learning.

## Version History

| Version | Date | Changes |
|---------|------|---------|
| 1.0 | 2024 | Initial release with 8 classes and 16 tests |

## Support

For questions or issues:
1. Review the ARCHITECTURE.md file for design details
2. Check COMPILATION.md for build instructions
3. Examine main.cpp test cases for usage examples
4. Add debug output using std::cout for tracing

## Conclusion

This project demonstrates professional-grade C++ software engineering. It shows understanding of design patterns, OOP principles, and practical implementation skills. The code is clean, well-structured, and ready for production use or portfolio presentation.

**Total Build Time**: 4 weeks of project work  
**Total Code Lines**: ~400 lines  
**Status**: Complete, tested, and ready for use  

**Good luck with your project!** 🚀
