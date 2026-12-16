from .manager import TaskManager
from .exceptions import TaskFlowError

class CLIController:
    def __init__(self, manager: TaskManager) -> None:
        self.mgr = manager

    def run(self) -> None:
        print("TaskFlow CLI. Команды: add <название> | <приоритет>, list, done <id>, del <id>, filter <приоритет>, stats, undo, exit")
        while True:
            raw = input("> ").strip().split(maxsplit=1)
            if not raw:
                continue
            cmd = raw[0].lower()
            arg = raw[1] if len(raw) > 1 else ""
            try:
                if cmd == "exit":
                    break
                elif cmd == "add":
                    parts = [p.strip() for p in arg.split("|")]
                    prio = int(parts[1]) if len(parts) > 1 else 2
                    t = self.mgr.add_task(parts[0], prio)
                    print(f"[OK] Создана #{t.id}: {t.title} (P{t.priority})")
                elif cmd == "list":
                    for t in self.mgr.get_all_tasks():
                        mark = "✔" if t.is_done else " "
                        print(f"[{mark}] #{t.id} (P{t.priority}) {t.title}")
                elif cmd == "done":
                    t = self.mgr.complete_task(int(arg))
                    print(f"[OK] Выполнена #{t.id}")
                elif cmd == "del":
                    self.mgr.delete_task(int(arg))
                    print(f"[OK] Удалена #{arg}")
                elif cmd == "filter":
                    for t in self.mgr.get_by_priority(int(arg)):
                        print(f"#{t.id} (P{t.priority}) {t.title}")
                elif cmd == "stats":
                    print("Статистика:", self.mgr.get_stats())
                elif cmd == "undo":
                    self.mgr.undo()
                    print("[OK] Последнее действие отменено")
                else:
                    print("Неизвестная команда.")
            except (TaskFlowError, ValueError) as err:
                print(f"[Ошибка] {err}")
