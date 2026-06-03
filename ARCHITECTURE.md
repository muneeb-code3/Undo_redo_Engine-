# Architecture Documentation - Undo/Redo Command History Engine

## Table of Contents
1. [Design Pattern Overview](#design-pattern-overview)
2. [Class Architecture](#class-architecture)
3. [Data Flow](#data-flow)
4. [OOP Principles](#oop-principles)
5. [Memory Management](#memory-management)
6. [Design Decisions](#design-decisions)

---

## Design Pattern Overview

### What is the Command Pattern?

The Command Pattern is a behavioral design pattern that encapsulates a request as an object, allowing you to parametrize clients with different requests, queue requests, and support undoable operations.

### Why Use Command Pattern?

| Problem | Solution |
|---------|----------|
| Coupling between invoker and receiver | Command objects decouple them |
| Hard to undo operations | Commands know how to undo themselves |
| Complex undo logic spread everywhere | Centralized in CommandHistory |
| Adding new operations requires changing code | Just add new command class |

### Real-World Analogy

Think of a restaurant:
- **Command**: Customer order (e.g., "Make a burger")
- **Invoker**: Waiter (CommandHistory)
- **Receiver**: Kitchen (TaskList)
- **Undo**: Customer says "actually, cancel that burger"
- **Redo**: Customer says "yes, make the burger again"

---

## Class Architecture

### Complete Class Hierarchy

```
┌─────────────────────────────────────────────────────┐
│               Command (Abstract)                    │
│  ┌──────────────────────────────────────────────┐  │
│  │ virtual execute() = 0                        │  │
│  │ virtual undo() = 0                           │  │
│  │ virtual getLabel() const = 0                 │  │
│  │ virtual ~Command() { }                       │  │
│  └──────────────────────────────────────────────┘  │
└─────────────────────────────────────────────────────┘
                         ▲
          ┌──────────────┼──────────────┐
          │              │              │
    ┌─────┴─────┐  ┌─────┴─────┐  ┌─────┴──────┐
    │   Add     │  │  Delete   │  │   Edit     │
    │  Command  │  │  Command  │  │  Command   │
    │           │  │           │  │            │
    │ +execute()│  │ +execute()│  │ +execute() │
    │ +undo()   │  │ +undo()   │  │ +undo()    │
    │ +getLabel │  │ +getLabel │  │ +getLabel()│
    └───────────┘  └───────────┘  └────────────┘

    ┌──────────────────────┐
    │ Mark Complete        │
    │ Command              │
    │                      │
    │ +execute()           │
    │ +undo()              │
    │ +getLabel()          │
    └──────────────────────┘
```

### Class Responsibilities

#### Command (Abstract Base Class)
```cpp
class Command {
public:
    virtual void execute() = 0;
    virtual void undo() = 0;
    virtual std::string getLabel() const = 0;
    virtual ~Command() { }
};
```

**Responsibility**: Define the interface all commands must follow

**Key Concepts**:
- Pure virtual methods (= 0) force subclasses to implement
- Virtual destructor ensures proper cleanup
- Acts as contract between invoker and concrete commands

#### AddTaskCommand
```cpp
class AddTaskCommand : public Command {
private:
    TaskList* taskList;
    Task* task;
public:
    void execute() override;  // taskList->addTask(task)
    void undo() override;     // taskList->removeTask(task->getId())
    std::string getLabel() const override;
};
```

**Responsibility**: Add a task to the list

**Key Design**:
- Stores TaskList pointer (receiver)
- Stores Task pointer (what to add)
- Simple execute/undo logic

#### DeleteTaskCommand
```cpp
class DeleteTaskCommand : public Command {
private:
    TaskList* taskList;
    std::string taskId;
    Task* deletedTask;  // CRITICAL: Save for undo!
public:
    void execute() override;  // Find & save task, then delete
    void undo() override;     // Restore saved task
    std::string getLabel() const override;
};
```

**Responsibility**: Delete a task from the list

**Key Design**:
- **Critical Pattern**: Saves deleted task internally
- `execute()` finds task, saves it, then removes it
- `undo()` restores the saved task
- Without saving, undo would be impossible!

#### EditTaskCommand
```cpp
class EditTaskCommand : public Command {
private:
    Task* task;
    std::string oldName;
    std::string newName;
public:
    void execute() override;  // task->setName(newName)
    void undo() override;     // task->setName(oldName)
    std::string getLabel() const override;
};
```

**Responsibility**: Edit a task's name

**Key Design**:
- Stores both old and new names
- `execute()` applies new name
- `undo()` restores old name

#### MarkCompleteCommand
```cpp
class MarkCompleteCommand : public Command {
private:
    Task* task;
    bool prevStatus;  // Save previous state
public:
    void execute() override;  // task->setComplete(!prevStatus)
    void undo() override;     // task->setComplete(prevStatus)
    std::string getLabel() const override;
};
```

**Responsibility**: Toggle task completion status

**Key Design**:
- Saves previous completion status
- `execute()` toggles (flips true/false)
- `undo()` restores to previous state

#### CommandHistory (The Invoker)
```cpp
class CommandHistory {
private:
    std::stack<Command*> undoStack;
    std::stack<Command*> redoStack;
public:
    void execute(Command* cmd);
    void undo();
    void redo();
    void printHistory() const;
};
```

**Responsibility**: Manage command history and undo/redo

**Key Design**:
- Two stacks: one for undo (executed commands)
- One for redo (undone commands)
- `execute()`: run command + push to undo
- `undo()`: pop from undo + push to redo
- `redo()`: pop from redo + push to undo

#### Task (Data Object)
```cpp
class Task {
private:
    std::string id;
    std::string name;
    bool isComplete;
public:
    // Getters and setters
};
```

**Responsibility**: Represent a single task

**Note**: Simple data holder, no complex logic

#### TaskList (Receiver)
```cpp
class TaskList {
private:
    Task* tasks[100];
    int count;
public:
    void addTask(Task* task);
    Task* getTask(std::string id);
    void removeTask(std::string id);
    void display() const;
};
```

**Responsibility**: Manage collection of tasks

**Key Design**:
- Array of Task pointers (not Task objects!)
- `count` tracks actual number of tasks
- `addTask()`: add at end, increment count
- `removeTask()`: find, shift array, decrement count
- `getTask()`: linear search by ID

---

## Data Flow

### Adding a Task (Execute Path)

```
User Action: "Add task 'Buy Groceries'"
    ↓
Create Task object
    ↓
Create AddTaskCommand(taskList, task)
    ↓
history.execute(cmd)
    ↓
    ├→ cmd->execute()
    │  └→ taskList->addTask(task)
    │     └→ tasks[count++] = task
    │
    └→ undoStack.push(cmd)

Result: Task added, command saved for undo
```

### Undoing Last Action (Undo Path)

```
User Action: "Undo"
    ↓
history.undo()
    ↓
    ├→ if (undoStack.empty()) return;
    │
    ├→ cmd = undoStack.top()
    ├→ undoStack.pop()
    │
    ├→ cmd->undo()
    │  └→ Reverses the original execute()
    │
    └→ redoStack.push(cmd)

Result: Action reversed, command saved for redo
```

### Redoing After Undo (Redo Path)

```
User Action: "Redo"
    ↓
history.redo()
    ↓
    ├→ if (redoStack.empty()) return;
    │
    ├→ cmd = redoStack.top()
    ├→ redoStack.pop()
    │
    ├→ cmd->execute()  // Run again
    │
    └→ undoStack.push(cmd)

Result: Action re-applied, command saved for undo
```

### Critical: How DeleteTaskCommand Undo Works

```
EXECUTE DELETE:
    ↓
deletedTask = taskList->getTask("1")  // Save task object
    ↓
taskList->removeTask("1")             // Remove from list
    ↓
Undo stack: [DeleteTaskCommand with deletedTask saved]

UNDO DELETE:
    ↓
taskList->addTask(deletedTask)        // Restore the saved task!
    ↓
Task reappears in list
    ↓
Redo stack: [DeleteTaskCommand ready to delete again]
```

**Why This Matters**: Without saving the deleted task, it's lost forever when removed from the array. The pointer is lost and we can't restore it!

---

## OOP Principles

### 1. Inheritance

**What**: `AddTaskCommand` extends `Command`

```cpp
class AddTaskCommand : public Command {
    // Inherits the Command interface
    // Must implement all pure virtual methods
};
```

**Why**: All commands follow the same structure
**Benefit**: Reusable base class defines common interface

### 2. Polymorphism

**What**: CommandHistory calls `execute()` on any Command type

```cpp
void CommandHistory::execute(Command* cmd) {
    cmd->execute();  // Calls AddTaskCommand::execute(),
                     // DeleteTaskCommand::execute(), etc.
}
```

**How It Works**:
- `Command* cmd` can point to any derived class
- `cmd->execute()` calls the correct override at runtime
- C++ uses Virtual Method Table (vtable) for this

**Why**: One interface handles all command types without special cases

**Example**:
```cpp
Command* cmd1 = new AddTaskCommand(...);
Command* cmd2 = new DeleteTaskCommand(...);

history.execute(cmd1);  // Calls AddTaskCommand::execute()
history.execute(cmd2);  // Calls DeleteTaskCommand::execute()
```

### 3. Encapsulation

**What**: Data hiding and controlled access

**Examples**:
```cpp
// Task hides its data
class Task {
private:
    std::string id;          // Hidden
    std::string name;        // Hidden
    bool isComplete;         // Hidden
public:
    std::string getName() const { return name; }  // Controlled access
    void setName(std::string n) { name = n; }     // Controlled modification
};

// DeleteTaskCommand hides the deleted task
class DeleteTaskCommand : public Command {
private:
    Task* deletedTask;  // Hidden from outside world!
public:
    // undo() can access it to restore
    void undo() override { taskList->addTask(deletedTask); }
};
```

**Why**: 
- Prevents invalid states (name can't be null)
- Hides implementation details
- Allows changing internals without affecting external code

### 4. Abstraction

**What**: Hiding complexity behind a simple interface

**Example**:
```cpp
// Complex behavior hidden by simple interface
class Command {
public:
    virtual void execute() = 0;    // "Do something" - user doesn't know what
    virtual void undo() = 0;       // "Reverse it" - user doesn't know how
};
```

User code:
```cpp
Command* cmd = new AddTaskCommand(...);
cmd->execute();  // Don't care how it's implemented
cmd->undo();     // Just works!
```

**Benefit**: User code is simple, implementation can be complex

---

## Memory Management

### Design Approach: Pointer-Based

**Why Pointers?**
- TaskList stores Task* (pointers, not objects)
- Commands store pointers to TaskList and Task
- CommandHistory stores Command* (pointers to base class)

**Advantages**:
- Enables polymorphism (Command* can point to any derived class)
- Commands don't copy tasks (efficient)
- Undo works by using same pointers

**Memory Lifetime**:
```
Task* t1 = new Task("1", "Buy Milk");     // Created
AddTaskCommand* cmd = new AddTaskCommand(&taskList, t1);
history.execute(cmd);                     // t1 still exists
history.undo();                           // t1 still exists
delete t1;                                // Clean up manually (in production)
```

### Critical Pattern: Saving Objects for Undo

```cpp
// DeleteTaskCommand saves the object before removing it
void DeleteTaskCommand::execute() {
    deletedTask = taskList->getTask(taskId);  // Save pointer
    if (deletedTask) {
        taskList->removeTask(taskId);         // Remove from list
    }
}

void DeleteTaskCommand::undo() {
    if (deletedTask) {
        taskList->addTask(deletedTask);       // Restore same object
    }
}
```

**Key Insight**: The pointer still points to valid memory because the Task object still exists somewhere. We just removed it from the list, not deleted it!

---

## Design Decisions

### 1. Why Two Stacks (Undo and Redo)?

**Decision**: Separate stacks for undo and redo

```cpp
std::stack<Command*> undoStack;   // Commands to undo
std::stack<Command*> redoStack;   // Commands to redo
```

**Alternative**: Single stack with both undo and redo

**Why This Design**:
- Intuitive: undo stack is commands to reverse, redo stack is commands to re-apply
- Efficient: pop and push are O(1)
- Clear semantics: each stack has clear purpose

**How It Works**:
- User performs action → push to undoStack
- User presses undo → pop from undoStack, push to redoStack
- User presses redo → pop from redoStack, push to undoStack
- User performs new action → clear redoStack (can't redo after new action)

### 2. Why Array Instead of Linked List for TaskList?

**Decision**: Use `Task* tasks[100]` array

**Alternatives**: Vector, Linked List, Hash Map

**Why Array**:
- Simple and efficient for small fixed size
- O(1) access by index
- O(n) search by ID is acceptable for small n

**Trade-offs**:
- Fixed size (100 tasks max)
- O(n) to remove (must shift elements)
- Wastes space if using few tasks

**For Production**: Would use `std::vector<Task*>` (dynamic array)

### 3. Why Pure Virtual Functions?

**Decision**: Use `= 0` in Command class

```cpp
virtual void execute() = 0;  // Must be overridden
```

**Why**:
- Enforces all derived classes implement these methods
- Compiler catches mistakes if not overridden
- Clear contract between invoker and commands

**Alternative**: Non-virtual default implementations (wrong approach)
```cpp
// BAD: allows forgetting to override
virtual void execute() { /* default */ }
```

### 4. Why Virtual Destructor?

**Decision**: `virtual ~Command() { }`

**Why**:
- When deleting Command*, calls correct derived destructor
- Ensures all cleanup code runs
- Prevents memory leaks

**Example of Problem Without Virtual Destructor**:
```cpp
Command* cmd = new DeleteTaskCommand(...);
delete cmd;  // Only base destructor runs!
             // Derived destructor never called
             // Memory leak!
```

---

## Sequence Diagrams

### Complete Workflow: Add, Undo, Redo

```
┌─────────┬──────────┬──────────┬────────┬────────────┐
│  User   │ History  │ Command  │TaskList│   Stack    │
└────┬────┴────┬─────┴────┬─────┴───┬────┴──────┬─────┘
     │         │          │         │          │
     │ add()   │          │         │          │
     ├────────>│          │         │          │
     │         │ new Add  │         │          │
     │         │ Command()│         │          │
     │         │<─────────┤         │          │
     │         │ execute()│         │          │
     │         ├──────────┤         │          │
     │         │          │ add()   │          │
     │         │          ├────────>│          │
     │         │          │         │ push    │
     │         │          │         │ ├───────┤
     │         │          │         │ │ cmd   │
     │         │          │         │ └───────┤
     │         │<─────────┤         │          │
     │         │          │<────────┤          │
     │ undo()  │          │         │          │
     ├────────>│          │         │          │
     │         │ pop from │         │          │
     │         │ undoStack│         │          │
     │         │<─────────────────────────────┤
     │         │ undo()   │         │          │
     │         ├──────────┤         │          │
     │         │          │ remove()│          │
     │         │          ├────────>│          │
     │         │          │         │ push to │
     │         │          │         │ redoStack
     │         │<─────────┤         │<────────┤
     │ redo()  │          │         │          │
     ├────────>│          │         │          │
     │         │ pop from │         │          │
     │         │ redoStack│         │          │
     │         │<─────────────────────────────┤
     │         │ execute()│         │          │
     │         ├──────────┤         │          │
     │         │          │ add()   │          │
     │         │          ├────────>│          │
     │         │          │         │ push to │
     │         │          │         │ undoStack
     │         │<─────────┤         │<────────┤
```

---

## Extension Points

### Adding a New Command Type

To add a new command (e.g., `PrintTaskCommand`):

1. **Inherit from Command**:
```cpp
class PrintTaskCommand : public Command {
private:
    Task* task;
public:
    PrintTaskCommand(Task* t) : task(t) { }
    void execute() override { task->display(); }
    void undo() override { /* revert if needed */ }
    std::string getLabel() const override { return "Print task: ..."; }
};
```

2. **Use immediately**:
```cpp
PrintTaskCommand* cmd = new PrintTaskCommand(task);
history.execute(cmd);  // Works without any changes to CommandHistory!
```

**This is the power of the Command Pattern**: No existing code changes needed!

---

## Performance Analysis

| Operation | Time | Space | Notes |
|-----------|------|-------|-------|
| Create command | O(1) | O(1) | Lightweight object |
| Execute | O(n) | O(1) | Depends on operation |
| Undo | O(1) | O(1) | Just stack pop |
| Redo | O(1) | O(1) | Just stack pop |
| Add task | O(1) | O(1) | Simple array append |
| Remove task | O(n) | O(1) | Must shift elements |
| Find task | O(n) | O(1) | Linear search |

Where n = number of tasks (max 100)

---

## Conclusion

This architecture demonstrates:
- ✅ Professional design pattern implementation
- ✅ Proper OOP principle application
- ✅ Clean separation of concerns
- ✅ Extensible and maintainable code
- ✅ Production-quality code structure

The Command Pattern makes it easy to add new operations, undo/redo them, and maintain clean code without special cases.
