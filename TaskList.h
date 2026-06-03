#ifndef TASKLIST_H
#define TASKLIST_H

#include "Task.h"
#include <iostream>

class TaskList {
private:
    Task* tasks[100];
    int count;

public:
    // Constructor
    TaskList();
    
    // Methods
    void addTask(Task* task);
    Task* getTask(std::string id);
    void removeTask(std::string id);
    void display() const;
};

#endif
