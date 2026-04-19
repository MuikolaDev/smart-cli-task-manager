#ifndef MANAGER_H
#define MANAGER_H

#include "task.h"
#include "storage.h"
#include <vector>
#include <string>

class TaskManager {
public:
    TaskManager();
    
    void addTask(const std::string& title, const std::string& category, const std::string& priority);
    void listTasks(const std::string& filterCategory = "");
    void completeTask(int id);
    void deleteTask(int id);

private:
    std::vector<Task> m_tasks;
    Storage m_storage;
    int m_nextId;

    void updateNextId();
    int findTaskIndex(int id) const;
};

#endif // MANAGER_H
