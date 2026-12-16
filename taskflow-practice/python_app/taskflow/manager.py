from typing import List, Optional
from .models import Task
from .contracts import StorageProtocol
from .validator import validate_task_data
from .exceptions import TaskNotFoundError
from .logger import FileLogger

class TaskManager:
    def __init__(self, storage: Optional[StorageProtocol] = None, logger: Optional[FileLogger] = None) -> None:
        self._storage = storage
        self._logger = logger or FileLogger()
        self._tasks: List[Task] = self._storage.load_all() if self._storage else []
        self._next_id: int = max((t.id for t in self._tasks), default=0) + 1

    def _sync(self) -> None:
        if self._storage:
            self._storage.save_all(self._tasks)

    def add_task(self, title: str, priority: int, tags: Optional[List[str]] = None) -> Task:
        clean_title = validate_task_data(title, priority)
        task = Task(id=self._next_id, title=clean_title, priority=priority, tags=tags or [])
        self._tasks.append(task)
        self._next_id += 1
        self._sync()
        self._logger.info("TaskManager", f"Создана задача #{task.id}: {task.title}")
        return task

    def complete_task(self, task_id: int) -> Task:
        for task in self._tasks:
            if task.id == task_id:
                task.is_done = True
                self._sync()
                self._logger.info("TaskManager", f"Выполнена задача #{task_id}")
                return task
        self._logger.warning("TaskManager", f"Попытка завершить несуществующую задачу #{task_id}")
        raise TaskNotFoundError(f"Задача #{task_id} не найдена")

    def delete_task(self, task_id: int) -> None:
        for i, task in enumerate(self._tasks):
            if task.id == task_id:
                self._tasks.pop(i)
                self._sync()
                self._logger.info("TaskManager", f"Удалена задача #{task_id}")
                return
        self._logger.warning("TaskManager", f"Попытка удалить несуществующую задачу #{task_id}")
        raise TaskNotFoundError(f"Задача #{task_id} не найдена")

    def get_all_tasks(self) -> List[Task]:
        return list(self._tasks)

    def get_by_priority(self, priority: int) -> List[Task]:
        return [t for t in self._tasks if t.priority == priority]

    def search_by_title(self, query: str) -> List[Task]:
        q = query.strip().lower()
        return [t for t in self._tasks if q in t.title.lower()]

    def get_stats(self) -> dict:
        total = len(self._tasks)
        done = sum(1 for t in self._tasks if t.is_done)
        return {"total": total, "done": done, "pending": total - done}
