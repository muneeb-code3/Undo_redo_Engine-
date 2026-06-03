#include "EditTaskCommand.h"
#include <iostream>

EditTaskCommand::EditTaskCommand(Task* t, std::string oldN, std::string newN)
    : task(t), oldName(oldN), newName(newN) { }

void EditTaskCommand::execute() {
    task->setName(newName);
}

void EditTaskCommand::undo() {
    task->setName(oldName);
}

std::string EditTaskCommand::getLabel() const {
    return "Edit task: " + oldName + " to " + newName;
}
