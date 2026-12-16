#include <iostream>
#include <chrono>
#include "include/manager.hpp"

using namespace taskflow;

class NullStorage : public IStorage {
public:
    bool save_all(const std::vector<Task>&) override { return true; }
    std::vector<Task> load_all() override { return {}; }
};

int main() {
    EventBus bus;
    TaskManager mgr(std::make_unique<NullStorage>(), bus, false);

    auto start = std::chrono::high_resolution_clock::now();
    for (int i = 1; i <= 50000; ++i) {
        mgr.add_task("Task #" + std::to_string(i), (i % 4) + 1, {i % 2 == 0 ? "work" : "home"});
    }
    for (int i = 1; i <= 10000; ++i) {
        mgr.complete_task(i);
    }
    mgr.flush();
    auto end = std::chrono::high_resolution_clock::now();

    double ms = std::chrono::duration<double, std::milli>(end - start).count();
    auto tagged = mgr.filter_by_tag("work");
    std::cout << "50 000 вставок + 10 000 обновлений: " << ms << " мс | Найдено по тегу: " << tagged.size() << "\n";
    return 0;
}
