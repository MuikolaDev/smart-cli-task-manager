#include "manager.h"
#include "utils.h"
#include <iostream>
#include <algorithm>
#include <iomanip>

TaskManager::TaskManager() {
    m_tasks = m_storage.loadTasks();
    updateNextId();
}

void TaskManager::updateNextId() {
    m_nextId = 1;
    for (const auto& t : m_tasks) {
        if (t.id >= m_nextId) {
            m_nextId = t.id + 1;
        }
    }
}

int TaskManager::findTaskIndex(int id) const {
    for (size_t i = 0; i < m_tasks.size(); ++i) {
        if (m_tasks[i].id == id) {
            return i;
        }
    }
    return -1;
}

void TaskManager::addTask(const std::string& title, const std::string& category, const std::string& priority) {
    Task t;
    t.id = m_nextId++;
    t.title = title;
    t.category = category;
    
    // Validate priority
    if (priority == "Critical" || priority == "High" || priority == "Medium" || priority == "Low") {
        t.priority = priority;
    } else {
        t.priority = "Low"; // Default
    }
    
    t.completed = false;
    t.created_at = Utils::currentDateTime();
    
    m_tasks.push_back(t);
    m_storage.saveTasks(m_tasks);
    
    std::cout << Color::GREEN << "✓ Task added successfully (ID: " << t.id << ")\n" << Color::RESET;
}

void TaskManager::listTasks(const std::string& filterCategory) {
    if (m_tasks.empty()) {
        std::cout << "No tasks found.\n";
        return;
    }
    
    std::cout << "\n" << std::left 
              << std::setw(5)  << "ID" 
              << std::setw(12) << "Status" 
              << std::setw(30) << "Title" 
              << std::setw(15) << "Category" 
              << std::setw(12) << "Priority" 
              << "Created" << "\n";
    std::cout << std::string(90, '-') << "\n";
    
    int count = 0;
    for (const auto& t : m_tasks) {
        if (!filterCategory.empty() && t.category != filterCategory) {
            continue;
        }
        
        std::string status = t.completed ? "[x] Done" : "[ ] Open";
        std::string prioColor = Utils::getPriorityColor(t.priority);
        std::string statusColor = t.completed ? Color::GREEN : Color::RESET;
        
        std::cout << std::left 
                  << std::setw(5)  << t.id 
                  << statusColor << std::setw(12) << status << Color::RESET
                  << std::setw(30) << (t.title.length() > 28 ? t.title.substr(0, 25) + "..." : t.title)
                  << std::setw(15) << t.category 
                  << prioColor << std::setw(12) << t.priority << Color::RESET
                  << t.created_at << "\n";
        count++;
    }
    
    if (count == 0) {
        std::cout << "No tasks match the filter.\n";
    }
    std::cout << "\n";
}

void TaskManager::completeTask(int id) {
    int idx = findTaskIndex(id);
    if (idx != -1) {
        m_tasks[idx].completed = true;
        m_storage.saveTasks(m_tasks);
        std::cout << Color::GREEN << "✓ Task " << id << " marked as completed.\n" << Color::RESET;
    } else {
        std::cout << Color::RED << "✗ Task " << id << " not found.\n" << Color::RESET;
    }
}

void TaskManager::deleteTask(int id) {
    int idx = findTaskIndex(id);
    if (idx != -1) {
        m_tasks.erase(m_tasks.begin() + idx);
        m_storage.saveTasks(m_tasks);
        std::cout << Color::GREEN << "✓ Task " << id << " deleted.\n" << Color::RESET;
    } else {
        std::cout << Color::RED << "✗ Task " << id << " not found.\n" << Color::RESET;
    }
}
