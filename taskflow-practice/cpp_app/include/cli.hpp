#pragma once
#include "manager.hpp"

namespace taskflow {
    class CLIController {
        TaskManager& mgr_;
    public:
        explicit CLIController(TaskManager& mgr) : mgr_(mgr) {}
        void run();
    };
}
