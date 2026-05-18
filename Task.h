#ifndef TASK_H
#define TASK_H

#include <string>

// Represents a single task in the system
class Task {
private:
    int id;
    std::string title;
    bool completed;

public:
    Task(int id, std::string title);

    int getId();
    std::string getTitle();
    bool isCompleted();

    void setTitle(std::string newTitle);
    void setCompleted(bool status);

    void display();
};

#endif
