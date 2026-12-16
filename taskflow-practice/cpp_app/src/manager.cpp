#include "manager.hpp"
#include "validator.hpp"
#include "exceptions.hpp"
#include <algorithm>

namespace taskflow {
    TaskManager::TaskManager(std::unique_ptr<IStorage> storage, EventBus& bus, bool auto_save)
        : storage_(std::move(storage)), bus_(bus), auto_save_(auto_save) {
        if (storage_) {
            for (const auto& t : storage_->load_all()) {
                tasks_[t.id] = t;
                index_tags(t);
                if (t.id >= next_id_) next_id_ = t.id + 1;
            }
        }
    }

    void TaskManager::index_tags(const Task& t) {
        for (const auto& tag : t.tags) tag_index_[tag].insert(t.id);
    }

    void TaskManager::unindex_tags(const Task& t) {
        for (const auto& tag : t.tags) {
            auto it = tag_index_.find(tag);
            if (it != tag_index_.end()) it->second.erase(t.id);
        }
    }

    void TaskManager::sync() {
        if (auto_save_) {
            if (storage_) storage_->save_all(get_all_tasks());
            dirty_ = false;
        } else {
            dirty_ = true;
        }
    }

    void TaskManager::flush() {
        if (dirty_) {
            if (storage_) storage_->save_all(get_all_tasks());
            dirty_ = false;
        }
    }

    Task TaskManager::add_task(const std::string& title, int priority, const std::vector<std::string>& tags) {
        std::string clean = validate_task_data(title, priority);
        if (auto_save_) history_.push_back(tasks_);
        Task t{next_id_++, clean, priority, false, tags};
        tasks_[t.id] = t;
        index_tags(t);
        sync();
        bus_.emit("task_added", t);
        return t;
    }

    void TaskManager::complete_task(int id) {
        auto it = tasks_.find(id);
        if (it == tasks_.end()) throw TaskNotFoundError("Задача #" + std::to_string(id) + " не найдена");
        if (auto_save_) history_.push_back(tasks_);
        it->second.is_done = true;
        sync();
        bus_.emit("task_completed", it->second);
    }

    void TaskManager::delete_task(int id) {
        auto it = tasks_.find(id);
        if (it == tasks_.end()) throw TaskNotFoundError("Задача #" + std::to_string(id) + " не найдена");
        if (auto_save_) history_.push_back(tasks_);
        Task copy = it->second;
        unindex_tags(copy);
        tasks_.erase(it);
        sync();
        bus_.emit("task_deleted", copy);
    }

    void TaskManager::undo() {
        if (history_.empty()) throw TaskFlowError("Нечего отменять");
        tasks_ = history_.back();
        history_.pop_back();
        tag_index_.clear();
        for (const auto& [id, t] : tasks_) index_tags(t);
        sync();
    }

    std::vector<Task> TaskManager::get_all_tasks() const {
        std::vector<Task> out;
        out.reserve(tasks_.size());
        for (const auto& [id, t] : tasks_) out.push_back(t);
        std::sort(out.begin(), out.end(), [](const Task& a, const Task& b) { return a.id < b.id; });
        return out;
    }

    std::vector<Task> TaskManager::get_by_priority(int priority) const {
        std::vector<Task> out;
        for (const auto& [id, t] : tasks_) if (t.priority == priority) out.push_back(t);
        return out;
    }

    std::vector<Task> TaskManager::filter_by_tag(const std::string& tag) const {
        std::vector<Task> out;
        auto it = tag_index_.find(tag);
        if (it != tag_index_.end()) {
            for (int id : it->second) {
                auto task_it = tasks_.find(id);
                if (task_it != tasks_.end()) out.push_back(task_it->second);
            }
        }
        return out;
    }

    TaskStats TaskManager::get_stats() const {
        int total = static_cast<int>(tasks_.size()), done = 0;
        for (const auto& [id, t] : tasks_) if (t.is_done) done++;
        return {total, done, total - done};
    }
}
