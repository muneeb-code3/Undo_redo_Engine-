#ifndef COMMAND_H
#define COMMAND_H

// Abstract Base Class - All commands must inherit from this
class Command {
public:
    virtual void execute() = 0;   // Pure virtual - must be overridden
    virtual void undo() = 0;      // Pure virtual - must be overridden
    virtual ~Command() {}         // Virtual destructor - prevents memory leaks
};

#endif
