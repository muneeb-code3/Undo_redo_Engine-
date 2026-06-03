#include "CommandHistory.h"
#include <iostream>

CommandHistory::CommandHistory() { }

void CommandHistory::execute(Command* cmd) {
    cmd->execute();
    undoStack.push(cmd);
    
    // Clear redo stack when new command executed
    while (!redoStack.empty()) {
        redoStack.pop();
    }
    
    std::cout << "Executed: " << cmd->getLabel() << std::endl;
}

void CommandHistory::undo() {
    if (undoStack.empty()) {
        std::cout << "Nothing to undo." << std::endl;
        return;
    }
    
    Command* cmd = undoStack.top();
    undoStack.pop();
    cmd->undo();
    redoStack.push(cmd);
    
    std::cout << "Undone: " << cmd->getLabel() << std::endl;
}

void CommandHistory::redo() {
    if (redoStack.empty()) {
        std::cout << "Nothing to redo." << std::endl;
        return;
    }
    
    Command* cmd = redoStack.top();
    redoStack.pop();
    cmd->execute();
    undoStack.push(cmd);
    
    std::cout << "Redone: " << cmd->getLabel() << std::endl;
}

void CommandHistory::printHistory() const {
    std::cout << "Undo stack size: " << undoStack.size() 
              << " | Redo stack size: " << redoStack.size() << std::endl;
}
