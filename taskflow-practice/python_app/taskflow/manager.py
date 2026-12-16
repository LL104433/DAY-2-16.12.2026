from typing import Dict, List, Optional, Set
from .models import Task
from .contracts import StorageProtocol
from .validator import validate_task_data
from .exceptions import TaskNotFoundError
from .events import EventBus
from .history import HistoryStack

class TaskManager:
    def __init__(self, storage: StorageProtocol, bus: EventBus, auto_save: bool = True) -> None:
        self._storage = storage
        self._bus = bus
        self._auto_save = auto_save
        self._dirty = False
        self._history = HistoryStack()

        loaded = self._storage.load_all()
        self._tasks: Dict[int, Task] = {t.id: t for t in loaded}
        self._tag_index: Dict[str, Set[int]] = {}
        for t in loaded:
            self._index_tags(t)
        self._next_id: int = max(self._tasks.keys(), default=0) + 1

    def _index_tags(self, task: Task) -> None:
        for tag in task.tags:
            self._tag_index.setdefault(tag.lower(), set()).add(task.id)

    def _unindex_tags(self, task: Task) -> None:
        for tag in task.tags:
            key = tag.lower()
            if key in self._tag_index:
                self._tag_index[key].discard(task.id)

    def _sync(self) -> None:
        if self._auto_save:
            self._storage.save_all(self.get_all_tasks())
            self._dirty = False
        else:
            self._dirty = True

    def flush(self) -> None:
        if self._dirty:
            self._storage.save_all(self.get_all_tasks())
            self._dirty = False

    def add_task(self, title: str, priority: int, tags: Optional[List[str]] = None) -> Task:
        clean_title = validate_task_data(title, priority)
        if self._auto_save:
            self._history.push(self.get_all_tasks())
        task = Task(id=self._next_id, title=clean_title, priority=priority, tags=tags or [])
        self._tasks[task.id] = task
        self._index_tags(task)
        self._next_id += 1
        self._sync()
        self._bus.emit("task_added", task)
        return task

    def complete_task(self, task_id: int) -> Task:
        if task_id not in self._tasks:
            raise TaskNotFoundError(f"Задача #{task_id} не найдена")
        if self._auto_save:
            self._history.push(self.get_all_tasks())
        task = self._tasks[task_id]
        task.is_done = True
        self._sync()
        self._bus.emit("task_completed", task)
        return task

    def delete_task(self, task_id: int) -> None:
        if task_id not in self._tasks:
            raise TaskNotFoundError(f"Задача #{task_id} не найдена")
        if self._auto_save:
            self._history.push(self.get_all_tasks())
        removed = self._tasks.pop(task_id)
        self._unindex_tags(removed)
        self._sync()
        self._bus.emit("task_deleted", removed)

    def undo(self) -> None:
        restored = self._history.pop()
        self._tasks = {t.id: t for t in restored}
        self._tag_index.clear()
        for t in restored:
            self._index_tags(t)
        self._sync()

    def get_all_tasks(self) -> List[Task]:
        return list(self._tasks.values())

    def get_by_priority(self, priority: int) -> List[Task]:
        return [t for t in self._tasks.values() if t.priority == priority]

    def filter_by_tag(self, tag: str) -> List[Task]:
        ids = self._tag_index.get(tag.lower(), set())
        return [self._tasks[tid] for tid in ids if tid in self._tasks]

    def get_stats(self) -> dict:
        total = len(self._tasks)
        done = sum(1 for t in self._tasks.values() if t.is_done)
        return {"total": total, "done": done, "pending": total - done}
