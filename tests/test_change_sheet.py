"""Offline tests for scripts/change_sheet.py."""
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "scripts"))
import change_sheet as cs  # noqa: E402


def printing(language="en", code="tdc", number="1", foil="normal"):
    return {"set": code, "number": number, "language": language, "foil": foil, "condition": "near_mint"}


def test_the_six_groups():
    assert cs.group("ACR", "es") == "Assassin's Creed en español"
    assert cs.group("tle", "en") == "Avatar en inglés"
    assert cs.group("mom", "es") == "Otros en español"


def test_color_sections():
    assert cs.color_label({"type_line": "Instant", "colors": ["R", "U"]}) == "Azul-rojo"
    assert cs.color_label({"type_line": "Creature", "colors": ["W", "U", "B"]}) == "Multicolor (blanco-azul-negro)"
    assert cs.color_label({"type_line": "Artifact", "colors": [], "color_identity": ["R"]}) == "Incoloro (artefacto)"
    assert cs.color_label({"type_line": "Land", "colors": [], "color_identity": ["B", "U"]}) == "Tierra (azul-negro)"


def test_a_released_copy_goes_to_the_deck_that_wants_it():
    p = printing()
    moves, problems = cs.plan({"a": {"x": [(p, 1)]}, "b": {}}, {"a": {}, "b": {"x": 1}}, {"x": [(p, 1)]}, {"a": "both", "b": "both"})
    assert problems == [] and moves["b"]["in"] == [("x", p, "a")] and moves["a"]["out"] == [("x", p, "b")]


def test_the_binder_copy_goes_first_and_english_wins_in_a_bilingual_deck():
    en, es = printing("en"), printing("es")
    moves, _ = cs.plan({"a": {"x": [(en, 1)]}, "b": {}}, {"a": {}, "b": {"x": 1}}, {"x": [(en, 2), (es, 1)]}, {"a": "both", "b": "both"})
    assert moves["b"]["in"] == [("x", en, None)] and moves["a"]["out"] == [("x", en, None)]


def test_the_spanish_deck_chooses_first_and_never_takes_english():
    en, es = printing("en"), printing("es")
    policies = {"a": "both", "k": "es"}
    moves, problems = cs.plan({"a": {}, "k": {}}, {"a": {"x": 1}, "k": {"x": 1}}, {"x": [(en, 1), (es, 1)]}, policies)
    assert problems == [] and moves["k"]["in"][0][1] == es and moves["a"]["in"][0][1] == en
    _, problems = cs.plan({"k": {}}, {"k": {"x": 1}}, {"x": [(en, 1)]}, {"k": "es"})
    assert problems == [("k", "x")]


def test_a_card_that_stays_does_not_move():
    p = printing()
    moves, problems = cs.plan({"a": {"x": [(p, 3)]}}, {"a": {"x": 2}}, {"x": [(p, 3)]}, {"a": "both"})
    assert problems == [] and moves["a"] == {"out": [("x", p, None)], "in": []}


if __name__ == "__main__":
    for name, fn in list(globals().items()):
        if name.startswith("test_") and callable(fn):
            fn()
            print("ok", name)
