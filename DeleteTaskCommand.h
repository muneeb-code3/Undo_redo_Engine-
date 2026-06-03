#ifndef DELETETASKCOMMAND_H
#define DELETETASKCOMMAND_H

#include "Command.h"
#include "TaskList.h"
#include "Task.h"
#include <string>

class DeleteTaskCommand : public Command {
private:
    TaskList* taskList;
    std::string taskId;
    Task* deletedTask;

public:
    // Constructor
    DeleteTaskCommand(TaskList* tl, std::string id);
    
    // Implement pure virtual methods
    void execute() override;
    void undo() override;
    std::string getLabel() const override;
};

#endif
