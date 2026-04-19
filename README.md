# 🖥️ Smart CLI Task Manager

A robust command-line task management application built in C++17. It supports full CRUD operations, task categorization, priority levels, and persists data to a local JSON file.

## 🚀 Features

- **CRUD Operations**: Add, list, complete, and delete tasks.
- **Priority Levels**: Tasks can be assigned Low, Medium, High, or Critical priorities.
- **Categorization**: Group tasks by category and filter lists by category.
- **JSON Persistence**: Uses `nlohmann/json` to save tasks locally to `data/tasks.json`.
- **Colored Output**: ANSI escape codes provide visual distinction for task priorities and completion status (strictly using Green, Yellow, and Red; avoiding blue and purple).

## 🛠️ Tech Stack

- **C++17**
- **nlohmann/json** (Header-only JSON library)
- **Make** (Build system)

## 📦 Building from Source

1. Clone the repository:
   ```bash
   git clone <repository-url>
   cd smart-cli-task-manager
   ```

2. Compile the project using Make:
   ```bash
   make
   ```

3. The executable will be generated at `bin/task`.

## 🎮 Usage Examples

**Add a task:**
```bash
./bin/task add "Write documentation" "Work" "High"
```

**List all tasks:**
```bash
./bin/task list
```

**List tasks by category:**
```bash
./bin/task list "Work"
```

**Complete a task:**
```bash
./bin/task complete 1
```

**Delete a task:**
```bash
./bin/task delete 2
```

## 📂 Project Structure

- `src/main.cpp`: CLI entry point and argument routing.
- `src/task.h / task.cpp`: Task data model and JSON serialization.
- `src/manager.h / manager.cpp`: Business logic for task management.
- `src/storage.h / storage.cpp`: File I/O operations for JSON persistence.
- `src/utils.h / utils.cpp`: Helpers for date/time formatting and CLI colors.
- `include/nlohmann/json.hpp`: Third-party JSON library.
