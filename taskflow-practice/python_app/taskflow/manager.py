from typing import List, Optional
from .models import Task
from .contracts import StorageProtocol
from .validator import validate_task_data
from .exceptions import TaskNotFoundError
from .events import EventBus
from .history import HistoryStack

class TaskManager:
    def __init__(self, storage: StorageProtocol, bus: EventBus) -> None:
        self._storage = storage
        self._bus = bus
        self._history = HistoryStack()
        self._tasks: List[Task] = self._storage.load_all()
        self._next_id: int = max((t.id for t in self._tasks), default=0) + 1

    def _save(self) -> None:
        self._storage.save_all(self._tasks)

    def add_task(self, title: str, priority: int, tags: Optional[List[str]] = None) -> Task:
        clean_title = validate_task_data(title, priority)
        self._history.push(self._tasks)
        task = Task(id=self._next_id, title=clean_title, priority=priority, tags=tags or [])
        self._tasks.append(task)
        self._next_id += 1
        self._save()
        self._bus.emit("task_added", task)
        return task

    def complete_task(self, task_id: int) -> Task:
        for task in self._tasks:
            if task.id == task_id:
                self._history.push(self._tasks)
                task.is_done = True
                self._save()
                self._bus.emit("task_completed", task)
                return task
        raise TaskNotFoundError(f"Задача #{task_id} не найдена")

    def delete_task(self, task_id: int) -> None:
        for i, task in enumerate(self._tasks):
            if task.id == task_id:
                self._history.push(self._tasks)
                removed = self._tasks.pop(i)
                self._save()
                self._bus.emit("task_deleted", removed)
                return
        raise TaskNotFoundError(f"Задача #{task_id} не найдена")

    def undo(self) -> None:
        self._tasks = self._history.pop()
        self._save()

    def get_all_tasks(self) -> List[Task]:
        return list(self._tasks)

    def get_by_priority(self, priority: int) -> List[Task]:
        return [t for t in self._tasks if t.priority == priority]

    def get_stats(self) -> dict:
        total = len(self._tasks)
        done = sum(1 for t in self._tasks if t.is_done)
        return {"total": total, "done": done, "pending": total - done}
