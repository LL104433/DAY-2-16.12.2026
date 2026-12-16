import pytest
from taskflow.validator import validate_task_data
from taskflow.exceptions import ValidationError

def test_valid_task_strips_spaces():
    assert validate_task_data("  Купить молоко  ", 2) == "Купить молоко"

@pytest.mark.parametrize("bad_title", ["", "   ", "ab", "  a "])
def test_invalid_title_raises(bad_title):
    with pytest.raises(ValidationError):
        validate_task_data(bad_title, 2)

@pytest.mark.parametrize("bad_prio", [0, -1, 5, 10])
def test_invalid_priority_raises(bad_prio):
    with pytest.raises(ValidationError):
        validate_task_data("Нормальная задача", bad_prio)
