#pragma once
#include <string>
#include <functional>
#include <unordered_map>
#include "manager.hpp"
#include "analytics.hpp"

namespace taskflow {
    class CLIController {
        TaskManager& mgr_;
        AnalyticsService analytics_;
        std::unordered_map<std::string, std::function<void(std::istream&)>> commands_;
        void register_commands();
    public:
        explicit CLIController(TaskManager& mgr);
        void run();
    };
}
