# Отчет о тестировании TaskFlow (День 7)

## 1. Python (`pytest`)
* **Unit-тесты (`test_validator.py`, `test_manager.py`)**: 13 тестов пройдено (использован мок `FakeStorage` в памяти с имитацией `StorageError`).
* **Интеграционные тесты (`test_integration.py`)**: 2 теста пройдено (проверка записи/чтения в `tmp_path` и отката на резервную копию `.bak`).
* **Статус**: `15 passed in 0.04s` (Exit code 0).

## 2. C++17 (`test_runner`)
* **Unit- и интеграционные тесты (`test_runner.cpp`)**: 8 тестов пройдено (использован `MockStorage` и `std::filesystem::temp_directory_path`).
* **Статус**: `All 8 C++ tests passed!` (Exit code 0).
