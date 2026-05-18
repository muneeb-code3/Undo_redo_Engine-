#ifndef ADDTASKCOMMAND_H
#define ADDTASKCOMMAND_H

#include "Command.h"
#include "TaskList.h"
#include <string>

// Concrete Command - Adds a task
class AddTaskCommand : public Command {
private:
    TaskList* taskList;
    std::string title;
    int taskId;

public:
    AddTaskCommand(TaskList* list, std::string title);

    void execute() override;   // Adds the task
    void undo() override;      // Removes the task
};

#endif
