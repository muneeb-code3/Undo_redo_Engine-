#ifndef MARKCOMPLETECOMMAND_H
#define MARKCOMPLETECOMMAND_H

#include "Command.h"
#include "Task.h"

class MarkCompleteCommand : public Command {
private:
    Task* task;
    bool prevStatus;

public:
    // Constructor
    MarkCompleteCommand(Task* t);
    
    // Implement pure virtual methods
    void execute() override;
    void undo() override;
    std::string getLabel() const override;
};

#endif
