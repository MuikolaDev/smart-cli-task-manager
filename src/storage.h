#ifndef STORAGE_H
#define STORAGE_H

#include "task.h"
#include <vector>
#include <string>

class Storage {
public:
    Storage(const std::string& filename = "data/tasks.json");
    std::vector<Task> loadTasks();
    void saveTasks(const std::vector<Task>& tasks);

private:
    std::string m_filename;
    void ensureDirectoryExists();
};

#endif // STORAGE_H
