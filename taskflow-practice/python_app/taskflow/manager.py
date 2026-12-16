from typing import List, Optional
from .models import Task
from .validator import validate_task_data

class TaskManager:
    def __init__(self) -> None:
        self._tasks: List[Task] = []
        self._next_id: int = 1

    def add_task(self, title: str, priority: int, tags: Optional[List[str]] = None) -> Task:
        is_valid, msg = validate_task_data(title, priority)
        if not is_valid:
            raise ValueError(msg)
        task = Task(id=self._next_id, title=title.strip(), priority=priority, tags=tags or [])
        self._tasks.append(task)
        self._next_id += 1
        return task

    def complete_task(self, task_id: int) -> bool:
        for task in self._tasks:
            if task.id == task_id:
                task.is_done = True
                return True
        return False

    def delete_task(self, task_id: int) -> bool:
        for i, task in enumerate(self._tasks):
            if task.id == task_id:
                self._tasks.pop(i)
                return True
        return False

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
