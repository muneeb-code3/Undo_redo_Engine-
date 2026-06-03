#ifndef TASK_H
#define TASK_H

#include <string>
#include <iostream>

class Task {
private:
    std::string id;
    std::string name;
    bool isComplete;

public:
    // Constructor
    Task(std::string id, std::string name);
    
    // Getters
    std::string getId() const;
    std::string getName() const;
    bool getComplete() const;
    
    // Setters
    void setName(std::string newName);
    void setComplete(bool status);
    
    // Display
    void display() const;
};

#endif
