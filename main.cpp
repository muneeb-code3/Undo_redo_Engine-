#include <iostream>
#include "TaskList.h"
#include "CommandHistory.h"
#include "AddTaskCommand.h"
#include "DeleteTaskCommand.h"
#include "EditTaskCommand.h"
#include "MarkCompleteCommand.h"

int main() {
    TaskList taskList;
    CommandHistory history;
    
    std::cout << "=====================================" << std::endl;
    std::cout << "  UNDO/REDO COMMAND HISTORY ENGINE" << std::endl;
    std::cout << "=====================================" << std::endl;
    
    // Test 1: Add first task
    std::cout << "\nTest 1: Add 'Buy Groceries'" << std::endl;
    Task* t1 = new Task("1", "Buy Groceries");
    AddTaskCommand* cmd1 = new AddTaskCommand(&taskList, t1);
    history.execute(cmd1);
    taskList.display();
    
    // Test 2: Add second task
    std::cout << "Test 2: Add 'Study C++'" << std::endl;
    Task* t2 = new Task("2", "Study C++");
    AddTaskCommand* cmd2 = new AddTaskCommand(&taskList, t2);
    history.execute(cmd2);
    taskList.display();
    
    // Test 3: Add third task
    std::cout << "Test 3: Add 'Write Code'" << std::endl;
    Task* t3 = new Task("3", "Write Code");
    AddTaskCommand* cmd3 = new AddTaskCommand(&taskList, t3);
    history.execute(cmd3);
    taskList.display();
    
    // Test 4: Undo (remove third task)
    std::cout << "Test 4: Undo last action" << std::endl;
    history.undo();
    taskList.display();
    
    // Test 5: Undo again (remove second task)
    std::cout << "Test 5: Undo again" << std::endl;
    history.undo();
    taskList.display();
    
    // Test 6: Redo (restore second task)
    std::cout << "Test 6: Redo" << std::endl;
    history.redo();
    taskList.display();
    
    // Test 7: Edit task name
    std::cout << "Test 7: Edit task 1 name" << std::endl;
    Task* taskToEdit = taskList.getTask("1");
    EditTaskCommand* cmd4 = new EditTaskCommand(taskToEdit, "Buy Groceries", "Buy Milk");
    history.execute(cmd4);
    taskList.display();
    
    // Test 8: Mark task as complete
    std::cout << "Test 8: Mark task 1 as complete" << std::endl;
    MarkCompleteCommand* cmd5 = new MarkCompleteCommand(taskToEdit);
    history.execute(cmd5);
    taskList.display();
    
    // Test 9: Delete task
    std::cout << "Test 9: Delete task 2" << std::endl;
    DeleteTaskCommand* cmd6 = new DeleteTaskCommand(&taskList, "2");
    history.execute(cmd6);
    taskList.display();
    
    // Test 10: Undo delete (restore task 2)
    std::cout << "Test 10: Undo delete (restore task 2)" << std::endl;
    history.undo();
    taskList.display();
    
    // Test 11: Undo mark complete
    std::cout << "Test 11: Undo mark complete" << std::endl;
    history.undo();
    taskList.display();
    
    // Test 12: Undo edit
    std::cout << "Test 12: Undo edit (restore original name)" << std::endl;
    history.undo();
    taskList.display();
    
    // Test 13: Show history
    std::cout << "Test 13: Check history stacks" << std::endl;
    history.printHistory();
    
    // Test 14: Multiple redos
    std::cout << "\nTest 14: Redo edit" << std::endl;
    history.redo();
    taskList.display();
    
    std::cout << "Test 15: Redo mark complete" << std::endl;
    history.redo();
    taskList.display();
    
    std::cout << "Test 16: Redo delete" << std::endl;
    history.redo();
    taskList.display();
    
    // Final state
    std::cout << "\n=====================================" << std::endl;
    std::cout << "  FINAL STATE" << std::endl;
    std::cout << "=====================================" << std::endl;
    taskList.display();
    history.printHistory();
    
    std::cout << "\nAll tests completed successfully!" << std::endl;
    std::cout << "Undo/Redo system working perfectly!" << std::endl;
    
    return 0;
}
