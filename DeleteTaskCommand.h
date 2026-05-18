#ifndef DELETETASKCOMMAND_H
#define DELETETASKCOMMAND_H

#include "Command.h"
#include "TaskList.h"
#include <string>

// Concrete Command - Deletes a task
class DeleteTaskCommand : public Command {
private:
    TaskList* taskList;
    int taskId;
    std::string savedTitle;    // Saved so undo can restore it
    bool savedCompleted;

public:
    DeleteTaskCommand(TaskList* list, int id);

    void execute() override;   // Deletes the task
    void undo() override;      // Restores the deleted task
};

#endif
