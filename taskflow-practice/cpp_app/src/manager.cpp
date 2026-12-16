#include "manager.hpp"
#include "validator.hpp"
#include "exceptions.hpp"
#include <algorithm>
#include <cctype>

namespace taskflow {
    TaskManager::TaskManager(IStorage* storage) : storage_(storage) {
        if (storage_) {
            tasks_ = storage_->load_all();
            for (const auto& t : tasks_) {
                if (t.id >= next_id_) next_id_ = t.id + 1;
            }
        }
    }

    void TaskManager::sync() {
        if (storage_) {
            storage_->save_all(tasks_);
        }
    }

    Task TaskManager::add_task(const std::string& title, int priority, const std::vector<std::string>& tags) {
        std::string clean = validate_task_data(title, priority);
        Task t{next_id_++, clean, priority, false, tags};
        tasks_.push_back(t);
        sync();
        logger_.info("TaskManager", "Создана задача #" + std::to_string(t.id) + ": " + t.title);
        return t;
    }

    void TaskManager::complete_task(int id) {
        for (auto& t : tasks_) {
            if (t.id == id) {
                t.is_done = true;
                sync();
                logger_.info("TaskManager", "Выполнена задача #" + std::to_string(id));
                return;
            }
        }
        logger_.warning("TaskManager", "Попытка завершить несуществующую задачу #" + std::to_string(id));
        throw TaskNotFoundError("Задача #" + std::to_string(id) + " не найдена");
    }

    void TaskManager::delete_task(int id) {
        for (auto it = tasks_.begin(); it != tasks_.end(); ++it) {
            if (it->id == id) {
                tasks_.erase(it);
                sync();
                logger_.info("TaskManager", "Удалена задача #" + std::to_string(id));
                return;
            }
        }
        logger_.warning("TaskManager", "Попытка удалить несуществующую задачу #" + std::to_string(id));
        throw TaskNotFoundError("Задача #" + std::to_string(id) + " не найдена");
    }

    std::vector<Task> TaskManager::get_all_tasks() const {
        return tasks_;
    }

    std::vector<Task> TaskManager::get_by_priority(int priority) const {
        std::vector<Task> out;
        for (const auto& t : tasks_) {
            if (t.priority == priority) out.push_back(t);
        }
        return out;
    }

    std::vector<Task> TaskManager::search_by_title(const std::string& query) const {
        std::string q = query;
        std::transform(q.begin(), q.end(), q.begin(), [](unsigned char c){ return std::tolower(c); });
        std::vector<Task> out;
        for (const auto& t : tasks_) {
            std::string title_low = t.title;
            std::transform(title_low.begin(), title_low.end(), title_low.begin(), [](unsigned char c){ return std::tolower(c); });
            if (title_low.find(q) != std::string::npos) {
                out.push_back(t);
            }
        }
        return out;
    }

    TaskStats TaskManager::get_stats() const {
        int total = static_cast<int>(tasks_.size());
        int done = 0;
        for (const auto& t : tasks_) {
            if (t.is_done) done++;
        }
        return {total, done, total - done};
    }
}
