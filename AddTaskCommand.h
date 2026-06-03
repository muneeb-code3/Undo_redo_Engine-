#ifndef ADDTASKCOMMAND_H
#define ADDTASKCOMMAND_H

#include "Command.h"
#include "Task.h"
#include "TaskList.h"

class AddTaskCommand : public Command {
private:
    TaskList* taskList;
    Task* task;

public:
    // Constructor
    AddTaskCommand(TaskList* tl, Task* t);
    
    // Implement pure virtual methods from Command
    void execute() override;
    void undo() override;
    std::string getLabel() const override;
};

#endif
