"""Offline tests for scripts/token_needs.py: no helper card may be missed (owner, 2026-12-26: Undercity and The Monarch were)."""
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "scripts"))
import token_needs as tn  # noqa: E402

CARDS = [{"name": "Undercity // The Initiative", "id": "u", "layout": "double_faced_token", "type_line": "Dungeon // Card"},
         {"name": "The Monarch", "id": "m", "layout": "token", "type_line": "Card"},
         {"name": "Tomb of Annihilation", "id": "d", "layout": "normal", "type_line": "Dungeon"},
         {"name": "A Mysterious Creature", "id": "f", "layout": "token", "type_line": "Creature"},
         {"name": "Treasure", "id": "t", "layout": "token", "type_line": "Token Artifact"},
         {"name": "Sword", "id": "s", "layout": "normal", "type_line": "Artifact"}]
SUPPORT = tn.support_names(CARDS)


def names(text="", parts=()):
    card = {"name": "X", "oracle_text": text, "all_parts": [dict(zip(("component", "name", "type_line", "id"), p)) for p in parts]}
    return [n for n, _ in tn.linked_parts(card, SUPPORT)]


def test_playable_cards_are_not_helpers():
    assert "Sword" not in SUPPORT and "Tomb of Annihilation" in SUPPORT
    assert names(parts=[("combo_piece", "Sword", "Artifact", "s")]) == []


def test_linked_helpers_count_like_tokens():
    parts = [("token", "Treasure", "Token Artifact", "t"), ("combo_piece", "The Monarch", "Card", "m"),
             ("combo_piece", "Undercity // The Initiative", "Dungeon // Card", "u"), ("combo_piece", "Y Emblem", "Emblem", "e")]
    assert names("you become the monarch and take the initiative", parts) == ["Treasure", "The Monarch", "Undercity // The Initiative", "Y Emblem"]


def test_the_rules_text_finds_a_helper_that_scryfall_does_not_link():
    assert names("When this enters, you take the initiative.") == ["Undercity // The Initiative"]
    assert names("Disguise {B}{R}") == ["A Mysterious Creature"]
    assert names("Draw a card.") == []


if __name__ == "__main__":
    for test_name, fn in list(globals().items()):
        if test_name.startswith("test_") and callable(fn):
            fn()
            print("ok", test_name)
