#include <iostream>
#include <stack>
#include <memory>
#include <string>
#include <vector>

using namespace std;

class Command {
public:
    virtual ~Command() = default;
    virtual void execute() = 0;
    virtual void undo() = 0;
};

class TaskManager {
    vector<string> tasks;
public:
    void addTask(const string& task) { tasks.push_back(task); }
    void removeTask(const string& task) {
        for (auto it = tasks.begin(); it != tasks.end(); ++it) {
            if (*it == task) { tasks.erase(it); break; }
        }
    }
    void print() const {
        cout << "Tasks: ";
        for (const auto& t : tasks) cout << "[" << t << "] ";
        cout << "\n";
    }
};

class AddTaskCommand : public Command {
    TaskManager& tm;
    string task;
public:
    AddTaskCommand(TaskManager& m, string t) : tm(m), task(move(t)) {}
    void execute() override { tm.addTask(task); }
    void undo() override { tm.removeTask(task); }
};

class CommandHistory {
    stack<unique_ptr<Command>> undoStack;
    stack<unique_ptr<Command>> redoStack;
public:
    void execute(unique_ptr<Command> cmd) {
        cmd->execute();
        undoStack.push(move(cmd));
        while (!redoStack.empty()) redoStack.pop();
    }
    void undo() {
        if (undoStack.empty()) return;
        auto cmd = move(undoStack.top());
        undoStack.pop();
        cmd->undo();
        redoStack.push(move(cmd));
    }
    void redo() {
        if (redoStack.empty()) return;
        auto cmd = move(redoStack.top());
        redoStack.pop();
        cmd->execute();
        undoStack.push(move(cmd));
    }
};

int main() {
    TaskManager tm;
    CommandHistory history;
    int choice;
    string task;
    while (true) {
        tm.print();
        cout << "1.Add 2.Undo 3.Redo 4.Exit: ";
        if (!(cin >> choice)) break;
        if (choice == 1) {
            cout << "Task: "; cin >> task;
            history.execute(make_unique<AddTaskCommand>(tm, task));
        } else if (choice == 2) history.undo();
        else if (choice == 3) history.redo();
        else break;
    }
    return 0;
}