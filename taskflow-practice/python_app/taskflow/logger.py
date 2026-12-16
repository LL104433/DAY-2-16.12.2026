import os
from datetime import datetime

class FileLogger:
    def __init__(self, filepath: str = "logs/taskflow.log", max_bytes: int = 51200) -> None:
        self.filepath = filepath
        self.max_bytes = max_bytes
        os.makedirs(os.path.dirname(self.filepath), exist_ok=True)

    def _rotate_if_needed(self) -> None:
        if os.path.exists(self.filepath) and os.path.getsize(self.filepath) >= self.max_bytes:
            backup = self.filepath + ".old"
            if os.path.exists(backup):
                os.remove(backup)
            os.rename(self.filepath, backup)

    def log(self, level: str, source: str, message: str) -> None:
        self._rotate_if_needed()
        ts = datetime.now().strftime("%Y-%m-%d %H:%M:%S")
        with open(self.filepath, "a", encoding="utf-8") as f:
            f.write(f"[{ts}] [{level}] [{source}] {message}\n")

    def info(self, source: str, msg: str) -> None:
        self.log("INFO", source, msg)

    def warning(self, source: str, msg: str) -> None:
        self.log("WARNING", source, msg)

    def error(self, source: str, msg: str) -> None:
        self.log("ERROR", source, msg)
