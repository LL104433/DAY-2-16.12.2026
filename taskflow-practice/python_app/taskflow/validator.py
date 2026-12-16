def validate_task_data(title: str, priority: int) -> tuple[bool, str]:
    clean_title = title.strip()
    if len(clean_title) < 3:
        return False, "Название задачи должно содержать минимум 3 символа"
    if priority not in (1, 2, 3, 4):
        return False, "Приоритет должен быть числом от 1 до 4"
    return True, "OK"
