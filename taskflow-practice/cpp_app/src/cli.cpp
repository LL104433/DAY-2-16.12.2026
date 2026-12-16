#include "cli.hpp"
#include "exceptions.hpp"
#include <iostream>
#include <sstream>

namespace taskflow {
    CLIController::CLIController(TaskManager& mgr) : mgr_(mgr) {
        register_commands();
    }

    void CLIController::register_commands() {
        commands_["add"] = [this](std::istream& ss) {
            int prio = 2; ss >> prio;
            std::string title; std::getline(ss, title);
            Task t = mgr_.add_task(title, prio);
            std::cout << "[OK] Создана #" << t.id << "\n";
        };
        commands_["list"] = [this](std::istream&) {
            for (const auto& t : mgr_.get_all_tasks())
                std::cout << "[" << (t.is_done ? "x" : " ") << "] #" << t.id << " (P" << t.priority << ") " << t.title << "\n";
        };
        commands_["done"] = [this](std::istream& ss) {
            int id; ss >> id; mgr_.complete_task(id); std::cout << "[OK] Выполнена #" << id << "\n";
        };
        commands_["del"] = [this](std::istream& ss) {
            int id; ss >> id; mgr_.delete_task(id); std::cout << "[OK] Удалена #" << id << "\n";
        };
        commands_["filter"] = [this](std::istream& ss) {
            int p; ss >> p;
            for (const auto& t : mgr_.get_by_priority(p)) std::cout << "#" << t.id << " " << t.title << "\n";
        };
        commands_["stats"] = [this](std::istream&) {
            auto s = mgr_.get_stats();
            std::cout << "Всего: " << s.total << ", Выполнено: " << s.done << ", Осталось: " << s.pending << "\n";
        };
        commands_["report"] = [this](std::istream&) {
            std::cout << analytics_.build_report(mgr_.get_all_tasks()) << "\n";
        };
        commands_["undo"] = [this](std::istream&) {
            mgr_.undo(); std::cout << "[OK] Отменено\n";
        };
    }

    void CLIController::run() {
        std::cout << "TaskFlow C++ v1.0.0. Команды: add, list, done, del, filter, stats, report, undo, exit\n";
        std::string line;
        while (std::cout << "> " && std::getline(std::cin, line)) {
            std::stringstream ss(line);
            std::string cmd; ss >> cmd;
            if (cmd.empty()) continue;
            if (cmd == "exit") break;

            auto it = commands_.find(cmd);
            if (it == commands_.end()) {
                std::cout << "Неизвестная команда.\n";
                continue;
            }
            try {
                it->second(ss);
            } catch (const TaskFlowError& e) {
                std::cout << "[Ошибка] " << e.what() << "\n";
            }
        }
    }
}
