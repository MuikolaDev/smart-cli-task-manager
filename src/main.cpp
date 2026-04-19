#include "manager.h"
#include <iostream>
#include <string>

void printHelp() {
    std::cout << "Smart CLI Task Manager\n"
              << "Usage:\n"
              << "  task add <title> <category> <priority>\n"
              << "     Priority can be: Low, Medium, High, Critical\n"
              << "  task list [category]\n"
              << "  task complete <id>\n"
              << "  task delete <id>\n"
              << "  task help\n";
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printHelp();
        return 1;
    }

    TaskManager manager;
    std::string command = argv[1];

    if (command == "add") {
        if (argc < 5) {
            std::cout << "Error: Missing arguments for 'add'.\n"
                      << "Usage: task add \"Task Title\" \"Category\" \"Priority\"\n";
            return 1;
        }
        std::string title = argv[2];
        std::string category = argv[3];
        std::string priority = argv[4];
        manager.addTask(title, category, priority);
    } 
    else if (command == "list") {
        std::string category = "";
        if (argc >= 3) {
            category = argv[2];
        }
        manager.listTasks(category);
    } 
    else if (command == "complete") {
        if (argc < 3) {
            std::cout << "Error: Missing task ID.\n";
            return 1;
        }
        int id = std::stoi(argv[2]);
        manager.completeTask(id);
    } 
    else if (command == "delete") {
        if (argc < 3) {
            std::cout << "Error: Missing task ID.\n";
            return 1;
        }
        int id = std::stoi(argv[2]);
        manager.deleteTask(id);
    } 
    else if (command == "help") {
        printHelp();
    } 
    else {
        std::cout << "Unknown command: " << command << "\n";
        printHelp();
        return 1;
    }

    return 0;
}
