#include <iostream>
#include <string>
#include "TaskList.h"
#include "CommandHistory.h"
#include "AddTaskCommand.h"
#include "DeleteTaskCommand.h"
#include "EditTaskCommand.h"
#include "MarkCompleteCommand.h"

int taskCounter = 1;

void printMenu() {
    std::cout << "\n=====================================" << std::endl;
    std::cout << "       TASK MANAGER - MENU" << std::endl;
    std::cout << "=====================================" << std::endl;
    std::cout << "  1. Add Task" << std::endl;
    std::cout << "  2. Delete Task" << std::endl;
    std::cout << "  3. Edit Task Name" << std::endl;
    std::cout << "  4. Mark Task Complete" << std::endl;
    std::cout << "  5. Undo" << std::endl;
    std::cout << "  6. Redo" << std::endl;
    std::cout << "  7. Show All Tasks" << std::endl;
    std::cout << "  8. Show History Info" << std::endl;
    std::cout << "  0. Exit" << std::endl;
    std::cout << "=====================================" << std::endl;
    std::cout << "Enter choice: ";
}

int main() {
    TaskList taskList;
    CommandHistory history;

    std::cout << "\n=====================================" << std::endl;
    std::cout << "   UNDO/REDO COMMAND HISTORY ENGINE" << std::endl;
    std::cout << "=====================================" << std::endl;
    std::cout << "   Built with C++11 | Command Pattern" << std::endl;

    int choice;

    while (true) {
        printMenu();
        std::cin >> choice;
        std::cin.ignore();

        // ADD TASK
        if (choice == 1) {
            std::string name;
            std::cout << "\nEnter task name: ";
            std::getline(std::cin, name);

            std::string id = std::to_string(taskCounter++);
            Task* task = new Task(id, name);
            AddTaskCommand* cmd = new AddTaskCommand(&taskList, task);
            history.execute(cmd);

            std::cout << "Task added!" << std::endl;
            taskList.display();
        }

        // DELETE TASK
        else if (choice == 2) {
            taskList.display();
            std::string id;
            std::cout << "Enter task ID to delete: ";
            std::getline(std::cin, id);

            if (taskList.getTask(id) == nullptr) {
                std::cout << "Task not found!" << std::endl;
            } else {
                DeleteTaskCommand* cmd = new DeleteTaskCommand(&taskList, id);
                history.execute(cmd);
                std::cout << "Task deleted!" << std::endl;
                taskList.display();
            }
        }

        // EDIT TASK
        else if (choice == 3) {
            taskList.display();
            std::string id;
            std::cout << "Enter task ID to edit: ";
            std::getline(std::cin, id);

            Task* task = taskList.getTask(id);
            if (task == nullptr) {
                std::cout << "Task not found!" << std::endl;
            } else {
                std::string newName;
                std::cout << "Current name: " << task->getName() << std::endl;
                std::cout << "Enter new name: ";
                std::getline(std::cin, newName);

                EditTaskCommand* cmd = new EditTaskCommand(task, task->getName(), newName);
                history.execute(cmd);
                std::cout << "Task updated!" << std::endl;
                taskList.display();
            }
        }

        // MARK COMPLETE
        else if (choice == 4) {
            taskList.display();
            std::string id;
            std::cout << "Enter task ID to mark complete: ";
            std::getline(std::cin, id);

            Task* task = taskList.getTask(id);
            if (task == nullptr) {
                std::cout << "Task not found!" << std::endl;
            } else {
                MarkCompleteCommand* cmd = new MarkCompleteCommand(task);
                history.execute(cmd);
                std::cout << "Task marked!" << std::endl;
                taskList.display();
            }
        }

        // UNDO
        else if (choice == 5) {
            history.undo();
            taskList.display();
        }

        // REDO
        else if (choice == 6) {
            history.redo();
            taskList.display();
        }

        // SHOW ALL TASKS
        else if (choice == 7) {
            taskList.display();
        }

        // SHOW HISTORY
        else if (choice == 8) {
            history.printHistory();
        }

        // EXIT
        else if (choice == 0) {
            std::cout << "\nGoodbye!" << std::endl;
            break;
        }

        else {
            std::cout << "Invalid choice! Try again." << std::endl;
        }
    }

    return 0;
}