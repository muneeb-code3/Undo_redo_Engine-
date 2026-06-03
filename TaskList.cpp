#include "TaskList.h"
#include <iostream>

TaskList::TaskList() : count(0) { }

void TaskList::addTask(Task* task) {
    if (count < 100) {
        tasks[count++] = task;
    }
}

Task* TaskList::getTask(std::string id) {
    for (int i = 0; i < count; i++) {
        if (tasks[i]->getId() == id) {
            return tasks[i];
        }
    }
    return nullptr;
}

void TaskList::removeTask(std::string id) {
    for (int i = 0; i < count; i++) {
        if (tasks[i]->getId() == id) {
            // Shift all elements after this one down
            for (int j = i; j < count - 1; j++) {
                tasks[j] = tasks[j + 1];
            }
            count--;
            return;
        }
    }
}

void TaskList::display() const {
    std::cout << "\nTasks:" << std::endl;
    for (int i = 0; i < count; i++) {
        tasks[i]->display();
    }
    std::cout << std::endl;
}
