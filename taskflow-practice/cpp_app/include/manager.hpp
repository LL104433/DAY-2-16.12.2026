#pragma once
#include <vector>
#include <string>
#include <memory>
#include "models.hpp"
#include "contracts.hpp"
#include "events.hpp"

namespace taskflow {
    struct TaskStats {
        int total;
        int done;
        int pending;
    };

    class TaskManager {
        std::unique_ptr<IStorage> storage_;
        EventBus& bus_;
        std::vector<Task> tasks_;
        std::vector<std::vector<Task>> history_;
        int next_id_ = 1;
        void sync();
    public:
        TaskManager(std::unique_ptr<IStorage> storage, EventBus& bus);
        Task add_task(const std::string& title, int priority, const std::vector<std::string>& tags = {});
        void complete_task(int id);
        void delete_task(int id);
        void undo();
        std::vector<Task> get_all_tasks() const;
        std::vector<Task> get_by_priority(int priority) const;
        TaskStats get_stats() const;
    };
}
