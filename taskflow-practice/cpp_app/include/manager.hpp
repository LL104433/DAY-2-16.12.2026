#pragma once
#include <vector>
#include <string>
#include <memory>
#include <unordered_map>
#include <unordered_set>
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
        bool auto_save_;
        bool dirty_ = false;
        std::unordered_map<int, Task> tasks_;
        std::unordered_map<std::string, std::unordered_set<int>> tag_index_;
        std::vector<std::unordered_map<int, Task>> history_;
        int next_id_ = 1;

        void sync();
        void index_tags(const Task& t);
        void unindex_tags(const Task& t);
    public:
        TaskManager(std::unique_ptr<IStorage> storage, EventBus& bus, bool auto_save = true);
        Task add_task(const std::string& title, int priority, const std::vector<std::string>& tags = {});
        void complete_task(int id);
        void delete_task(int id);
        void undo();
        void flush();
        std::vector<Task> get_all_tasks() const;
        std::vector<Task> get_by_priority(int priority) const;
        std::vector<Task> filter_by_tag(const std::string& tag) const;
        TaskStats get_stats() const;
    };
}
