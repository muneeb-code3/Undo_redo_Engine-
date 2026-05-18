#ifndef COMMANDHISTORY_H
#define COMMANDHISTORY_H

#include "Command.h"
#include <stack>

// Invoker - Manages undo and redo stacks
class CommandHistory {
private:
    std::stack<Command*> undoStack;   // Stores executed commands
    std::stack<Command*> redoStack;   // Stores undone commands

public:
    ~CommandHistory();

    void executeCommand(Command* cmd);   // Execute + push to undo stack
    void undo();                         // Pop from undo, push to redo
    void redo();                         // Pop from redo, push to undo

    bool canUndo();
    bool canRedo();
};

#endif
