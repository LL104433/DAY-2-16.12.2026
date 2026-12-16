#include "cli.hpp"
#include "exceptions.hpp"
#include <iostream>
#include <sstream>

namespace taskflow {
    void CLIController::run() {
        std::cout << "TaskFlow C++. Команды: add <prio> <title> | list | done <id> | del <id> | filter <prio> | stats | undo | exit\n";
        std::string line;
        while (std::cout << "> " && std::getline(std::cin, line)) {
            std::stringstream ss(line);
            std::string cmd; ss >> cmd;
            if (cmd.empty()) continue;
            try {
                if (cmd == "exit") break;
                else if (cmd == "add") {
                    int prio = 2; ss >> prio;
                    std::string title; std::getline(ss, title);
                    Task t = mgr_.add_task(title, prio);
                    std::cout << "[OK] Создана #" << t.id << "\n";
                } else if (cmd == "list") {
                    for (const auto& t : mgr_.get_all_tasks())
                        std::cout << "[" << (t.is_done ? "x" : " ") << "] #" << t.id << " (P" << t.priority << ") " << t.title << "\n";
                } else if (cmd == "done") {
                    int id; ss >> id; mgr_.complete_task(id); std::cout << "[OK] Выполнена #" << id << "\n";
                } else if (cmd == "del") {
                    int id; ss >> id; mgr_.delete_task(id); std::cout << "[OK] Удалена #" << id << "\n";
                } else if (cmd == "filter") {
                    int p; ss >> p;
                    for (const auto& t : mgr_.get_by_priority(p)) std::cout << "#" << t.id << " " << t.title << "\n";
                } else if (cmd == "stats") {
                    auto s = mgr_.get_stats();
                    std::cout << "Всего: " << s.total << ", Выполнено: " << s.done << ", Осталось: " << s.pending << "\n";
                } else if (cmd == "undo") {
                    mgr_.undo(); std::cout << "[OK] Отменено\n";
                }
            } catch (const TaskFlowError& e) {
                std::cout << "[Ошибка] " << e.what() << "\n";
            }
        }
    }
}
