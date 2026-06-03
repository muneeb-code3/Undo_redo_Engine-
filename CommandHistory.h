#ifndef COMMANDHISTORY_H
#define COMMANDHISTORY_H

#include <stack>
#include "Command.h"

class CommandHistory {
private:
    std::stack<Command*> undoStack;
    std::stack<Command*> redoStack;

public:
    // Constructor
    CommandHistory();
    
    // Methods
    void execute(Command* cmd);
    void undo();
    void redo();
    void printHistory() const;
};

#endif
