#pragma once
#include <functional>
#include <string>
#include <vector>
#include "models.hpp"

namespace taskflow {
    using EventCallback = std::function<void(const std::string&, const Task&)>;

    class EventBus {
        std::vector<EventCallback> handlers_;
    public:
        void subscribe(EventCallback cb) { handlers_.push_back(std::move(cb)); }
        void emit(const std::string& event, const Task& task) const {
            for (const auto& h : handlers_) h(event, task);
        }
    };
}
