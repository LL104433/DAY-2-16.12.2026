#pragma once
#include <string>
#include <functional>
#include <unordered_map>
#include "manager.hpp"

namespace taskflow {
    /**
     * @brief Консольный контроллер с таблицей диспетчеризации команд.
     */
    class CLIController {
        TaskManager& mgr_;
        std::unordered_map<std::string, std::function<void(std::istream&)>> commands_;
        void register_commands();
    public:
        explicit CLIController(TaskManager& mgr);
        /// @brief Запускает главный цикл чтения команд.
        void run();
    };
}
