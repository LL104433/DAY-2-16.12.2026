#include "validator.hpp"

namespace taskflow {
    ValidationResult validate_task_data(const std::string& title, int priority) {
        size_t first = title.find_first_not_of(" \t\n\r");
        if (first == std::string::npos) {
            return {false, "Название задачи не может быть пустым"};
        }
        size_t last = title.find_last_not_of(" \t\n\r");
        std::string clean = title.substr(first, last - first + 1);
        if (clean.size() < 3) {
            return {false, "Название задачи короче 3 символов"};
        }
        if (priority < 1 || priority > 4) {
            return {false, "Приоритет должен быть от 1 до 4"};
        }
        return {true, "OK"};
    }
}
