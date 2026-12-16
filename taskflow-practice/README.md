# TaskFlow CLI v1.0.0

Модульный консольный трекер задач, реализованный параллельно на **Python 3.10+** и **C++17** в рамках учебной практики «Разработка программных модулей» (Дни 1–10).

## Архитектура проекта
* `docs/` — архитектурная карта, спецификация контрактов, отчеты о тестировании и бенчмарках.
* `python_app/` — реализация на Python (`dataclass`, `Protocol`, `EventBus`, `JsonStorage` с `.bak`, `O(1)` индексы, `AnalyticsService`, тесты `pytest`).
* `cpp_app/` — реализация на C++17 (чистые интерфейсы, `std::unique_ptr`, `CsvStorage`, `std::unordered_map`, сборка через `CMake`).

## Запуск
* **Python:** `python python_app/main.py` (тесты: `pytest`)
* **C++17:** `cmake -B build && cmake --build build && ./build/taskflow_cli`
