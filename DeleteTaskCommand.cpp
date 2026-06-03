#include "DeleteTaskCommand.h"
#include <iostream>

DeleteTaskCommand::DeleteTaskCommand(TaskList* tl, std::string id)
    : taskList(tl), taskId(id), deletedTask(nullptr) { }

void DeleteTaskCommand::execute() {
    // Find and save the task before deleting
    deletedTask = taskList->getTask(taskId);
    if (deletedTask) {
        taskList->removeTask(taskId);
    }
}

void DeleteTaskCommand::undo() {
    if (deletedTask) {
        taskList->addTask(deletedTask);
    }
}

std::string DeleteTaskCommand::getLabel() const {
    return "Delete task: " + taskId;
}
