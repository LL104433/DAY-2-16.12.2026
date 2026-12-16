#pragma once
#include <string>

namespace taskflow {
    struct ValidationResult {
        bool is_valid;
        std::string message;
    };

    ValidationResult validate_task_data(const std::string& title, int priority);
}
