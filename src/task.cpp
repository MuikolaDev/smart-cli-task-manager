#include "task.h"

json Task::toJson() const {
    return json{
        {"id", id},
        {"title", title},
        {"category", category},
        {"priority", priority},
        {"completed", completed},
        {"created_at", created_at}
    };
}

Task Task::fromJson(const json& j) {
    Task t;
    j.at("id").get_to(t.id);
    j.at("title").get_to(t.title);
    j.at("category").get_to(t.category);
    j.at("priority").get_to(t.priority);
    j.at("completed").get_to(t.completed);
    j.at("created_at").get_to(t.created_at);
    return t;
}
