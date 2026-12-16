# Спецификация моделей и контрактов (День 2)

## Модель Task
* `id: int` — уникальный номер задачи.
* `title: str` — название задачи.
* `priority: int` — приоритет (от 1 до 4).
* `is_done: bool` — статус выполнения (по умолчанию `False`).
* `tags: list[str]` — список строковых тегов (по умолчанию пустой).

## Контракты (Интерфейсы)
* **StorageProtocol / IStorage**:
  * `save_all(tasks) -> bool` — сохраняет список задач.
  * `load_all() -> list[Task]` — загружает список задач.
* **TaskManagerProtocol / ITaskManager**:
  * `add_task(title, priority, tags) -> Task` — создает задачу.
  * `complete_task(task_id) -> Task` — завершает задачу.
  * `delete_task(task_id) -> None` — удаляет задачу.
  * `get_all() -> list[Task]` — возвращает все задачи.
  * `filter_by_tag(tag) -> list[Task]` — ищет задачи по тегу.
