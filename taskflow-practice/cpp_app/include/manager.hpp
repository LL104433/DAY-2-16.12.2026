#pragma once
#include <vector>
#include <string>
#include "models.hpp"
#include "logger.hpp"

namespace taskflow {
    struct TaskStats {
        int total;
        int done;
        int pending;
    };

    class TaskManager {
        std::vector<Task> tasks_;
        int next_id_ = 1;
        FileLogger logger_;
    public:
        Task add_task(const std::string& title, int priority, const std::vector<std::string>& tags = {});
        void complete_task(int id);
        void delete_task(int id);
        std::vector<Task> get_all_tasks() const;
        std::vector<Task> get_by_priority(int priority) const;
        std::vector<Task> search_by_title(const std::string& query) const;
        TaskStats get_stats() const;
    };
}
