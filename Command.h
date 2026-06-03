#ifndef COMMAND_H
#define COMMAND_H

#include <string>

class Command {
public:
    virtual void execute() = 0;
    virtual void undo() = 0;
    virtual std::string getLabel() const = 0;
    virtual ~Command() { }
};

#endif
