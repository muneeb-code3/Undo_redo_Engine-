#include "MarkCompleteCommand.h"
#include <iostream>

MarkCompleteCommand::MarkCompleteCommand(Task* t)
    : task(t), prevStatus(t->getComplete()) { }

void MarkCompleteCommand::execute() {
    task->setComplete(!prevStatus);
}

void MarkCompleteCommand::undo() {
    task->setComplete(prevStatus);
}

std::string MarkCompleteCommand::getLabel() const {
    return "Mark complete: " + task->getName();
}
