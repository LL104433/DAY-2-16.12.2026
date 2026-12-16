from taskflow.storage import JsonStorage
from taskflow.events import EventBus
from taskflow.logger import FileLogger
from taskflow.manager import TaskManager
from taskflow.cli import CLIController

if __name__ == "__main__":
    logger = FileLogger("logs/taskflow.log")
    bus = EventBus()
    bus.subscribe("task_added", lambda t: logger.info("Audit", f"Добавлена #{t.id}: {t.title}"))
    bus.subscribe("task_completed", lambda t: logger.info("Audit", f"Выполнена #{t.id}"))
    bus.subscribe("task_deleted", lambda t: logger.info("Audit", f"Удалена #{t.id}"))

    storage = JsonStorage("data/tasks.json")
    manager = TaskManager(storage=storage, bus=bus)
    cli = CLIController(manager=manager)
    cli.run()
