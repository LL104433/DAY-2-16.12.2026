#include "storage.hpp"
#include "exceptions.hpp"
#include <fstream>
#include <sstream>
#include <filesystem>
#include <algorithm>

namespace taskflow {
    bool CsvStorage::save_all(const std::vector<Task>& tasks) {
        std::filesystem::path p(path_);
        if (p.has_parent_path()) {
            std::filesystem::create_directories(p.parent_path());
        }
        if (std::filesystem::exists(p)) {
            std::filesystem::path bak = p;
            bak.replace_extension(".bak");
            std::filesystem::copy_file(p, bak, std::filesystem::copy_options::overwrite_existing);
        }
        std::ofstream out(path_);
        if (!out.is_open()) {
            throw StorageError("Не удалось открыть файл для записи: " + path_);
        }
        for (const auto& t : tasks) {
            std::string safe_title = t.title;
            std::replace(safe_title.begin(), safe_title.end(), ';', ',');
            out << t.id << ";" << safe_title << ";" << t.priority << ";" << (t.is_done ? 1 : 0) << "\n";
        }
        return true;
    }

    std::vector<Task> CsvStorage::load_all() {
        if (!std::filesystem::exists(path_)) {
            return {};
        }
        std::ifstream in(path_);
        if (!in.is_open()) {
            throw StorageError("Ошибка чтения файла: " + path_);
        }
        std::vector<Task> result;
        std::string line;
        while (std::getline(in, line)) {
            if (line.empty()) continue;
            std::stringstream ss(line);
            std::string id_s, title, prio_s, done_s;
            if (!std::getline(ss, id_s, ';') || !std::getline(ss, title, ';') ||
                !std::getline(ss, prio_s, ';') || !std::getline(ss, done_s, ';')) {
                throw StorageError("Повреждена строка CSV: " + line);
            }
            try {
                result.push_back({std::stoi(id_s), title, std::stoi(prio_s), done_s == "1", {}});
            } catch (...) {
                throw StorageError("Ошибка формата чисел в CSV: " + line);
            }
        }
        return result;
    }
}
