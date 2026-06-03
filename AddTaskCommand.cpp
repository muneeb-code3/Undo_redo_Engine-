#include "AddTaskCommand.h"
#include <iostream>

AddTaskCommand::AddTaskCommand(TaskList* tl, Task* t)
    : taskList(tl), task(t) { }

void AddTaskCommand::execute() {
    taskList->addTask(task);
}

void AddTaskCommand::undo() {
    taskList->removeTask(task->getId());
}

std::string AddTaskCommand::getLabel() const {
    return "Add task: " + task->getName();
}
