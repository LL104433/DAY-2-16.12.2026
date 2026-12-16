#include "manager.hpp"
#include "validator.hpp"
#include <stdexcept>
#include <algorithm>
#include <cctype>

namespace taskflow {
    Task TaskManager::add_task(const std::string& title, int priority, const std::vector<std::string>& tags) {
        auto res = validate_task_data(title, priority);
        if (!res.is_valid) {
            throw std::invalid_argument(res.message);
        }
        size_t first = title.find_first_not_of(" \t\n\r");
        size_t last = title.find_last_not_of(" \t\n\r");
        std::string clean = title.substr(first, last - first + 1);

        Task t{next_id_++, clean, priority, false, tags};
        tasks_.push_back(t);
        return t;
    }

    bool TaskManager::complete_task(int id) {
        for (auto& t : tasks_) {
            if (t.id == id) {
                t.is_done = true;
                return true;
            }
        }
        return false;
    }

    bool TaskManager::delete_task(int id) {
        for (auto it = tasks_.begin(); it != tasks_.end(); ++it) {
            if (it->id == id) {
                tasks_.erase(it);
                return true;
            }
        }
        return false;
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
