#ifndef EDITTASKCOMMAND_H
#define EDITTASKCOMMAND_H

#include "Command.h"
#include "TaskList.h"
#include <string>

// Concrete Command - Edits a task title
class EditTaskCommand : public Command {
private:
    TaskList* taskList;
    int taskId;
    std::string newTitle;
    std::string oldTitle;    // Saved so undo can restore old title

public:
    EditTaskCommand(TaskList* list, int id, std::string newTitle);

    void execute() override;   // Changes title to new title
    void undo() override;      // Restores old title
};

#endif
