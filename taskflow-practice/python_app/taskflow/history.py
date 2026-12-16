import copy
from typing import List
from .models import Task

class HistoryStack:
    def __init__(self) -> None:
        self._snapshots: List[List[Task]] = []

    def push(self, tasks: List[Task]) -> None:
        self._snapshots.append(copy.deepcopy(tasks))

    def pop(self) -> List[Task]:
        if not self._snapshots:
            raise ValueError("Нечего отменять")
        return self._snapshots.pop()
