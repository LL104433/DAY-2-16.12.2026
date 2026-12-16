import time
import tracemalloc
from taskflow.manager import TaskManager
from taskflow.events import EventBus
from taskflow.models import Task

class MemoryStorage:
    def __init__(self):
        self.data = []
    def load_all(self):
        return list(self.data)
    def save_all(self, tasks):
        self.data = list(tasks)
        return True

if __name__ == "__main__":
    tracemalloc.start()
    mgr = TaskManager(MemoryStorage(), EventBus(), auto_save=False)

    t0 = time.perf_counter()
    for i in range(1, 50001):
        mgr.add_task(f"Task #{i}", (i % 4) + 1, tags=["work" if i % 2 == 0 else "home"])
    for i in range(1, 10001):
        mgr.complete_task(i)
    mgr.flush()
    dt = time.perf_counter() - t0

    t_tag0 = time.perf_counter()
    found = mgr.filter_by_tag("work")
    dt_tag = time.perf_counter() - t_tag0

    _, peak = tracemalloc.get_traced_memory()
    print(f"50 000 вставок + 10 000 обновлений: {dt:.4f}s | Поиск по тегу O(1): {dt_tag:.6f}s ({len(found)} шт.) | Пик RAM: {peak / 1024:.1f} KB")
