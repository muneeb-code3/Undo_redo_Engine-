#include "Task.h"
#include <iostream>

Task::Task(std::string id, std::string name)
    : id(id), name(name), isComplete(false) { }

std::string Task::getId() const {
    return id;
}

std::string Task::getName() const {
    return name;
}

bool Task::getComplete() const {
    return isComplete;
}

void Task::setName(std::string newName) {
    name = newName;
}

void Task::setComplete(bool status) {
    isComplete = status;
}

void Task::display() const {
    std::cout << "[" << id << "] " << name;
    if (isComplete) {
        std::cout << " [DONE]";
    }
    std::cout << std::endl;
}
