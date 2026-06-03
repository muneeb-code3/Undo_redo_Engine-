#ifndef EDITTASKCOMMAND_H
#define EDITTASKCOMMAND_H

#include "Command.h"
#include "Task.h"
#include <string>

class EditTaskCommand : public Command {
private:
    Task* task;
    std::string oldName;
    std::string newName;

public:
    // Constructor
    EditTaskCommand(Task* t, std::string oldN, std::string newN);
    
    // Implement pure virtual methods
    void execute() override;
    void undo() override;
    std::string getLabel() const override;
};

#endif
