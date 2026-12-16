import pytest
from taskflow.storage import JsonStorage
from taskflow.manager import TaskManager
from taskflow.events import EventBus
from taskflow.exceptions import StorageError

def test_json_storage_persistence_and_backup(tmp_path):
    db_file = tmp_path / "tasks.json"
    storage = JsonStorage(str(db_file))
    mgr = TaskManager(storage, EventBus())
    mgr.add_task("Первая задача", 1)
    mgr.add_task("Вторая задача", 3)

    # Перезапускаем менеджер на том же файле
    mgr2 = TaskManager(JsonStorage(str(db_file)), EventBus())
    assert len(mgr2.get_all_tasks()) == 2
    assert (tmp_path / "tasks.bak").exists()

def test_corrupted_json_raises_storage_error(tmp_path):
    bad_file = tmp_path / "broken.json"
    bad_file.write_text("{broken json!!!", encoding="utf-8")
    storage = JsonStorage(str(bad_file))
    with pytest.raises(StorageError):
        storage.load_all()
