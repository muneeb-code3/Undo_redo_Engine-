#include <iostream>

#include <vector>

#include <string>

#include <stack>

#include <memory>

#include <fstream>

#include <cstdio> // For removing files



// ==========================================

// 1. DATA MODEL & RECEIVER

// ==========================================

// The Receiver handles the actual file operations on your hard drive

class FileManager {

public:

    bool createFile(const std::string& filename, const std::string& content) {

        std::ofstream file(filename);

        if (file.is_open()) {

            file << content;

            file.close();

            return true;

        }

        return false;

    }



    bool deleteFile(const std::string& filename) {

        // std::remove returns 0 if deletion succeeds

        return std::remove(filename.c_str()) == 0;

    }

};



// ==========================================

// 2. THE COMMAND PATTERN (OOP Backbone)

// ==========================================

class Command {

public:

    virtual ~Command() = default;

    virtual void execute() = 0;

    virtual void undo() = 0;

};



// Concrete Command for handling File Creation and its inverse (deletion)

class CreateFileCommand : public Command {

private:

    FileManager& receiver;

    std::string filename;

    std::string content;

    bool isCreated;

public:

    CreateFileCommand(FileManager& fm, const std::string& fname, const std::string& text)

        : receiver(fm), filename(fname), content(text), isCreated(false) {}



    void execute() override {

        if (receiver.createFile(filename, content)) {

            isCreated = true;

            std::cout << "[SUCCESS] File '" << filename << "' created.\n";

        } else {

            std::cout << "[ERROR] Could not create file.\n";

        }

    }



    void undo() override {

        if (isCreated) {

            if (receiver.deleteFile(filename)) {

                std::cout << "[UNDO] File '" << filename << "' deleted automatically.\n";

                isCreated = false;

            }

        }

    }

};



// Concrete Command for handling File Deletion and its inverse (re-creation)

class DeleteFileCommand : public Command {

private:

    FileManager& receiver;

    std::string filename;

    std::string backupContent;

    bool isDeleted;

public:

    DeleteFileCommand(FileManager& fm, const std::string& fname)

        : receiver(fm), filename(fname), isDeleted(false) {

        // Backup content before deleting so we can undo it later

        std::ifstream file(filename);

        if (file.is_open()) {

            std::string line;

            while (std::getline(file, line)) {

                backupContent += line + "\n";

            }

            file.close();

        }

    }



    void execute() override {

        if (receiver.deleteFile(filename)) {

            isDeleted = true;

            std::cout << "[SUCCESS] File '" << filename << "' deleted from disk.\n";

        } else {

            std::cout << "[ERROR] File not found or could not be deleted.\n";

        }

    }



    void undo() override {

        if (isDeleted) {

            if (receiver.createFile(filename, backupContent)) {

                std::cout << "[UNDO] File '" << filename << "' restored automatically.\n";

                isDeleted = false;

            }

        }

    }

};



// ==========================================

// 3. THE INVOKER (Undo/Redo Engine)

// ==========================================

class UndoRedoManager {

private:

    std::stack<std::unique_ptr<Command>> undoStack;

    std::stack<std::unique_ptr<Command>> redoStack;

public:

    void executeAction(std::unique_ptr<Command> cmd) {

        cmd->execute();

        undoStack.push(std::move(cmd));

        while (!redoStack.empty()) redoStack.pop(); // Clear redo chain on new action

    }



    void undo() {

        if (undoStack.empty()) {

            std::cout << "[Notice] Nothing left to undo.\n";

            return;

        }

        std::unique_ptr<Command> cmd = std::move(undoStack.top());

        undoStack.pop();

        cmd->undo();

        redoStack.push(std::move(cmd));

    }



    void redo() {

        if (redoStack.empty()) {

            std::cout << "[Notice] Nothing left to redo.\n";

            return;

        }

        std::unique_ptr<Command> cmd = std::move(redoStack.top());

        redoStack.pop();

        cmd->execute();

        undoStack.push(std::move(cmd));

    }



    void showStatus() const {

        std::cout << " History Size -> [Undo Stack: " << undoStack.size() 

                  << " | Redo Stack: " << redoStack.size() << "]\n";

    }

};



// ==========================================

// 4. MAIN USER INTERFACE (Bug-Free Loop)

// ==========================================

int main() {

    FileManager myFileManager;

    UndoRedoManager engine;

    std::string choiceStr;



    std::cout << "=== OOP FILE MANAGER UNDO/REDO ENGINE ===\n";



    while (true) {

        engine.showStatus();

        std::cout << "\nOptions:\n";

        std::cout << "1. Create a File\n2. Delete a File\n3. Undo Last Action\n4. Redo Action\n5. Exit\n";

        std::cout << "Enter your choice (1-5): ";

        

        // Safe line-based string input prevents parsing crashes

        std::getline(std::cin, choiceStr);

        if (choiceStr.empty()) continue;



        char choice = choiceStr[0];



        if (choice == '1') {

            std::string name, content;

            std::cout << "Enter filename (e.g., notes.txt): ";

            std::getline(std::cin, name);

            std::cout << "Enter file text content: ";

            std::getline(std::cin, content);



            engine.executeAction(std::make_unique<CreateFileCommand>(myFileManager, name, content));

        } 

        else if (choice == '2') {

            std::string name;

            std::cout << "Enter filename to delete: ";

            std::getline(std::cin, name);



            engine.executeAction(std::make_unique<DeleteFileCommand>(myFileManager, name));

        } 

        else if (choice == '3') {

            engine.undo();

        } 

        else if (choice == '4') {

            engine.redo();

        } 

        else if (choice == '5') {

            std::cout << "Exiting system.\n";

            break;

        } 

        else {

            std::cout << "[Invalid Option] Please enter a number between 1 and 5.\n";

        }

        std::cout << "-------------------------------------------\n";

    }

    return 0;

}