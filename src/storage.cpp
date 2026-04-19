#include "storage.h"
#include <fstream>
#include <sys/stat.h>
#include <iostream>

Storage::Storage(const std::string& filename) : m_filename(filename) {
    ensureDirectoryExists();
}

void Storage::ensureDirectoryExists() {
    // Simple directory creation (POSIX)
    struct stat st = {0};
    if (stat("data", &st) == -1) {
        mkdir("data", 0700);
    }
}

std::vector<Task> Storage::loadTasks() {
    std::vector<Task> tasks;
    std::ifstream file(m_filename);
    
    if (file.is_open()) {
        try {
            json j;
            file >> j;
            for (const auto& item : j) {
                tasks.push_back(Task::fromJson(item));
            }
        } catch (const json::exception& e) {
            // Ignore parse errors on empty or invalid file, just return empty list
        }
    }
    return tasks;
}

void Storage::saveTasks(const std::vector<Task>& tasks) {
    json j = json::array();
    for (const auto& task : tasks) {
        j.push_back(task.toJson());
    }

    std::ofstream file(m_filename);
    if (file.is_open()) {
        file << j.dump(4); // 4 spaces indent
    } else {
        std::cerr << "Failed to open " << m_filename << " for writing.\n";
    }
}
