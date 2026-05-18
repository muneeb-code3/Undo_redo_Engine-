#ifndef TASKLIST_H
#define TASKLIST_H

#include "Task.h"
#include <vector>
#include <string>

// Manages a collection of Task objects
class TaskList {
private:
    std::vector<Task*> tasks;
    int nextId;

public:
    TaskList();
    ~TaskList();

    void addTask(Task* task);
    void removeTask(int id);
    Task* findTask(int id);
    void displayAll();
    int getNextId();
};

#endif
