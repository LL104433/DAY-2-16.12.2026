from typing import Callable, Dict
from .manager import TaskManager
from .exceptions import TaskFlowError

class CLIController:
    """Консольный контроллер с таблицей диспетчеризации команд."""

    def __init__(self, manager: TaskManager) -> None:
        self.mgr = manager
        self._commands: Dict[str, Callable[[str], None]] = {
            "add": self._cmd_add,
            "list": self._cmd_list,
            "done": self._cmd_done,
            "del": self._cmd_del,
            "filter": self._cmd_filter,
            "tag": self._cmd_tag,
            "stats": self._cmd_stats,
            "undo": self._cmd_undo,
        }

    def _cmd_add(self, arg: str) -> None:
        parts = [p.strip() for p in arg.split("|")]
        prio = int(parts[1]) if len(parts) > 1 else 2
        tags = [t.strip() for t in parts[2].split(",")] if len(parts) > 2 else []
        t = self.mgr.add_task(parts[0], prio, tags=tags)
        print(f"[OK] Создана #{t.id}: {t.title} (P{t.priority})")

    def _cmd_list(self, _: str) -> None:
        for t in self.mgr.get_all_tasks():
            mark = "✔" if t.is_done else " "
            print(f"[{mark}] #{t.id} (P{t.priority}) {t.title}")

    def _cmd_done(self, arg: str) -> None:
        t = self.mgr.complete_task(int(arg))
        print(f"[OK] Выполнена #{t.id}")

    def _cmd_del(self, arg: str) -> None:
        self.mgr.delete_task(int(arg))
        print(f"[OK] Удалена #{arg}")

    def _cmd_filter(self, arg: str) -> None:
        for t in self.mgr.get_by_priority(int(arg)):
            print(f"#{t.id} (P{t.priority}) {t.title}")

    def _cmd_tag(self, arg: str) -> None:
        for t in self.mgr.filter_by_tag(arg.strip()):
            print(f"#{t.id} (P{t.priority}) {t.title}")

    def _cmd_stats(self, _: str) -> None:
        print("Статистика:", self.mgr.get_stats())

    def _cmd_undo(self, _: str) -> None:
        self.mgr.undo()
        print("[OK] Последнее действие отменено")

    def run(self) -> None:
        """Запускает интерактивный цикл обработки команд."""
        print("TaskFlow CLI v1.0. Команды: add, list, done, del, filter, tag, stats, undo, exit")
        while True:
            raw = input("> ").strip().split(maxsplit=1)
            if not raw:
                continue
            cmd = raw[0].lower()
            arg = raw[1] if len(raw) > 1 else ""
            if cmd == "exit":
                break
            handler = self._commands.get(cmd)
            if not handler:
                print("Неизвестная команда.")
                continue
            try:
                handler(arg)
            except (TaskFlowError, ValueError) as err:
                print(f"[Ошибка] {err}")
