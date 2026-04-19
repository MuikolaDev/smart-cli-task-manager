#include "utils.h"
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>

namespace Utils {
    std::string currentDateTime() {
        auto now = std::chrono::system_clock::now();
        auto in_time_t = std::chrono::system_clock::to_time_t(now);

        std::stringstream ss;
        ss << std::put_time(std::localtime(&in_time_t), "%Y-%m-%d %H:%M");
        return ss.str();
    }

    std::string getPriorityColor(const std::string& priority) {
        if (priority == "Critical" || priority == "High") return Color::RED;
        if (priority == "Medium") return Color::YELLOW;
        if (priority == "Low") return Color::GREEN;
        return Color::RESET;
    }
}
