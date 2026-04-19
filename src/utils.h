#ifndef UTILS_H
#define UTILS_H

#include <string>

namespace Color {
    const std::string RESET = "\033[0m";
    const std::string BOLD = "\033[1m";
    const std::string RED = "\033[31m";
    const std::string GREEN = "\033[32m";
    const std::string YELLOW = "\033[33m";
    // Excluded Blue/Purple colors based on aesthetic constraints.
}

namespace Utils {
    std::string currentDateTime();
    std::string getPriorityColor(const std::string& priority);
}

#endif // UTILS_H
