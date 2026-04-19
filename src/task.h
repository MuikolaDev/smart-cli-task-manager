#ifndef TASK_H
#define TASK_H

#include <string>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

struct Task {
    int id;
    std::string title;
    std::string category;
    std::string priority; // Low, Medium, High, Critical
    bool completed;
    std::string created_at;

    // Convert from Task to JSON
    json toJson() const;

    // Convert from JSON to Task
    static Task fromJson(const json& j);
};

#endif // TASK_H
