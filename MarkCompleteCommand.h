#ifndef MARKCOMPLETECOMMAND_H
#define MARKCOMPLETECOMMAND_H

#include "Command.h"
#include "TaskList.h"

// Concrete Command - Marks a task as complete or incomplete
class MarkCompleteCommand : public Command {
private:
    TaskList* taskList;
    int taskId;
    bool previousStatus;    // Saved so undo restores old status

public:
    MarkCompleteCommand(TaskList* list, int id);

    void execute() override;   // Marks task as complete
    void undo() override;      // Restores previous status
};

#endif
