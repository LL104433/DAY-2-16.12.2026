#include "manager.hpp"
#include "validator.hpp"
#include "exceptions.hpp"

namespace taskflow {
    TaskManager::TaskManager(std::unique_ptr<IStorage> storage, EventBus& bus)
        : storage_(std::move(storage)), bus_(bus) {
        if (storage_) {
            tasks_ = storage_->load_all();
            for (const auto& t : tasks_) {
                if (t.id >= next_id_) next_id_ = t.id + 1;
            }
        }
    }

    void TaskManager::sync() {
        if (storage_) storage_->save_all(tasks_);
    }

    Task TaskManager::add_task(const std::string& title, int priority, const std::vector<std::string>& tags) {
        std::string clean = validate_task_data(title, priority);
        history_.push_back(tasks_);
        Task t{next_id_++, clean, priority, false, tags};
        tasks_.push_back(t);
        sync();
        bus_.emit("task_added", t);
        return t;
    }

    void TaskManager::complete_task(int id) {
        for (auto& t : tasks_) {
            if (t.id == id) {
                history_.push_back(tasks_);
                t.is_done = true;
                sync();
                bus_.emit("task_completed", t);
                return;
            }
        }
        throw TaskNotFoundError("Задача #" + std::to_string(id) + " не найдена");
    }

    void TaskManager::delete_task(int id) {
        for (auto it = tasks_.begin(); it != tasks_.end(); ++it) {
            if (it->id == id) {
                history_.push_back(tasks_);
                Task copy = *it;
                tasks_.erase(it);
                sync();
                bus_.emit("task_deleted", copy);
                return;
            }
        }
        throw TaskNotFoundError("Задача #" + std::to_string(id) + " не найдена");
    }

    void TaskManager::undo() {
        if (history_.empty()) throw TaskFlowError("Нечего отменять");
        tasks_ = history_.back();
        history_.pop_back();
        sync();
    }

    std::vector<Task> TaskManager::get_all_tasks() const { return tasks_; }

    std::vector<Task> TaskManager::get_by_priority(int priority) const {
        std::vector<Task> out;
        for (const auto& t : tasks_) if (t.priority == priority) out.push_back(t);
        return out;
    }

    TaskStats TaskManager::get_stats() const {
        int total = static_cast<int>(tasks_.size()), done = 0;
        for (const auto& t : tasks_) if (t.is_done) done++;
        return {total, done, total - done};
    }
}
