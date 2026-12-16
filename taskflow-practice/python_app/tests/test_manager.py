import pytest
from taskflow.manager import TaskManager
from taskflow.events import EventBus
from taskflow.exceptions import ValidationError, TaskNotFoundError, StorageError

class FakeStorage:
    def __init__(self, simulate_io_error: bool = False):
        self.data = []
        self.simulate_io_error = simulate_io_error

    def load_all(self):
        return list(self.data)

    def save_all(self, tasks):
        if self.simulate_io_error:
            raise StorageError("Сбой записи на диск")
        self.data = list(tasks)
        return True

def test_add_and_get_all():
    mgr = TaskManager(FakeStorage(), EventBus())
    t = mgr.add_task("Сдать практику", 1)
    assert t.id == 1
    assert len(mgr.get_all_tasks()) == 1

def test_complete_task():
    mgr = TaskManager(FakeStorage(), EventBus())
    t = mgr.add_task("Написать тесты", 2)
    mgr.complete_task(t.id)
    assert mgr.get_all_tasks()[0].is_done is True

def test_complete_nonexistent_raises():
    mgr = TaskManager(FakeStorage(), EventBus())
    with pytest.raises(TaskNotFoundError):
        mgr.complete_task(999)

def test_delete_task():
    mgr = TaskManager(FakeStorage(), EventBus())
    t = mgr.add_task("Удалить меня", 3)
    mgr.delete_task(t.id)
    assert mgr.get_all_tasks() == []

def test_delete_nonexistent_raises():
    mgr = TaskManager(FakeStorage(), EventBus())
    with pytest.raises(TaskNotFoundError):
        mgr.delete_task(0)

def test_filter_by_priority_and_stats():
    mgr = TaskManager(FakeStorage(), EventBus())
    t1 = mgr.add_task("Задача 1", 1)
    mgr.add_task("Задача 2", 4)
    mgr.complete_task(t1.id)
    assert len(mgr.get_by_priority(4)) == 1
    assert mgr.get_stats() == {"total": 2, "done": 1, "pending": 1}

def test_undo_reverts_last_action():
    mgr = TaskManager(FakeStorage(), EventBus())
    mgr.add_task("Первая", 2)
    mgr.add_task("Вторая", 2)
    mgr.undo()
    assert len(mgr.get_all_tasks()) == 1

def test_storage_failure_propagates():
    storage = FakeStorage(simulate_io_error=True)
    mgr = TaskManager(storage, EventBus())
    with pytest.raises(StorageError):
        mgr.add_task("Тест сбоя", 2)
