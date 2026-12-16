#include <cassert>
#include <iostream>
#include <filesystem>
#include "../include/manager.hpp"
#include "../include/storage.hpp"
#include "../include/exceptions.hpp"

using namespace taskflow;

class MockStorage : public IStorage {
public:
    std::vector<Task> mem;
    bool fail_on_save = false;
    bool save_all(const std::vector<Task>& t) override {
        if (fail_on_save) throw StorageError("Disk error");
        mem = t;
        return true;
    }
    std::vector<Task> load_all() override { return mem; }
};

int main() {
    EventBus bus;

    // 1. Добавление задачи
    {
        TaskManager mgr(std::make_unique<MockStorage>(), bus);
        Task t = mgr.add_task("  Тест C++  ", 2);
        assert(t.id == 1 && t.title == "Тест C++");
    }

    // 2. Ошибка валидации пустого имени
    {
        TaskManager mgr(std::make_unique<MockStorage>(), bus);
        bool thrown = false;
        try { mgr.add_task("  ", 2); } catch (const ValidationError&) { thrown = true; }
        assert(thrown);
    }

    // 3. Ошибка валидации приоритета
    {
        TaskManager mgr(std::make_unique<MockStorage>(), bus);
        bool thrown = false;
        try { mgr.add_task("Задача", 9); } catch (const ValidationError&) { thrown = true; }
        assert(thrown);
    }

    // 4. Завершение задачи
    {
        TaskManager mgr(std::make_unique<MockStorage>(), bus);
        mgr.add_task("Сделать лабу", 1);
        mgr.complete_task(1);
        assert(mgr.get_all_tasks()[0].is_done == true);
    }

    // 5. Ошибка завершения несуществующей задачи
    {
        TaskManager mgr(std::make_unique<MockStorage>(), bus);
        bool thrown = false;
        try { mgr.complete_task(999); } catch (const TaskNotFoundError&) { thrown = true; }
        assert(thrown);
    }

    // 6. Удаление задачи
    {
        TaskManager mgr(std::make_unique<MockStorage>(), bus);
        mgr.add_task("На удаление", 3);
        mgr.delete_task(1);
        assert(mgr.get_all_tasks().empty());
    }

    // 7. Отмена действия (undo)
    {
        TaskManager mgr(std::make_unique<MockStorage>(), bus);
        mgr.add_task("Первая", 2);
        mgr.add_task("Вторая", 2);
        mgr.undo();
        assert(mgr.get_all_tasks().size() == 1);
    }

    // 8. Интеграционный тест с временным CSV-файлом
    {
        auto tmp = std::filesystem::temp_directory_path() / "taskflow_test.csv";
        std::filesystem::remove(tmp);
        {
            TaskManager mgr(std::make_unique<CsvStorage>(tmp.string()), bus);
            mgr.add_task("Файл тест", 4);
        }
        TaskManager mgr2(std::make_unique<CsvStorage>(tmp.string()), bus);
        assert(mgr2.get_all_tasks().size() == 1);
        std::filesystem::remove(tmp);
    }

    std::cout << "All 8 C++ tests passed!\n";
    return 0;
}
