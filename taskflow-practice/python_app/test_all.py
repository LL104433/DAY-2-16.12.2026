import unittest
from taskflow.manager import TaskManager
from taskflow.events import EventBus
from taskflow.analytics import AnalyticsService
from taskflow.exceptions import ValidationError, TaskNotFoundError

class MemoryStorage:
    def __init__(self):
        self.tasks = []
    def load_all(self):
        return list(self.tasks)
    def save_all(self, tasks):
        self.tasks = list(tasks)
        return True

class TestTaskFlow(unittest.TestCase):
    def test_full_cycle(self):
        mgr = TaskManager(MemoryStorage(), EventBus())
        t = mgr.add_task("Сдать практику", 1)
        self.assertEqual(t.id, 1)
        mgr.complete_task(1)
        self.assertTrue(mgr.get_all()[0].is_done)
        summary = AnalyticsService().summary(mgr.get_all())
        self.assertEqual(summary["done"], 1)
        mgr.delete_task(1)
        self.assertEqual(len(mgr.get_all()), 0)

    def test_errors(self):
        mgr = TaskManager(MemoryStorage(), EventBus())
        with self.assertRaises(ValidationError):
            mgr.add_task("ab", 2)
        with self.assertRaises(TaskNotFoundError):
            mgr.complete_task(99)

if __name__ == "__main__":
    unittest.main()
