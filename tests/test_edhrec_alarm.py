"""Offline test of scripts/edhrec_alarm.py: python tests/test_edhrec_alarm.py"""
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "scripts"))
import edhrec_alarm as ea


def test_alarms():
    page = {"container": {"json_dict": {"cardlists": [{"cardviews": [
        {"name": "Ozai, the Phoenix King", "num_decks": 42, "potential_decks": 100, "synergy": .37},
        {"name": "Glamdring, Foe-hammer // Gleam of Death", "num_decks": 50, "potential_decks": 100},
        {"name": "Never Owned", "num_decks": 90, "potential_decks": 100}, {"name": "The Last Agni Kai", "num_decks": 46, "potential_decks": 100},
        {"name": "Seldom Played", "num_decks": 14, "potential_decks": 100}]}]}}}
    real = ea.parse_page(page)
    today = {"ozai, the phoenix king": "Ozai, the Phoenix King", "seldom played": "Seldom Played", "glamdring, foe-hammer": "Glamdring, Foe-hammer"}
    new = {"glamdring, foe-hammer": "Glamdring, Foe-hammer", "notion rain": "Notion Rain"}
    leaves, out, rare = ea.alarms(today, new, real, {"the last agni kai", "seldom played"})
    assert leaves == [(42, 37, "Ozai, the Phoenix King")] and out == [(46, 0, "The Last Agni Kai")] and rare == ["Notion Rain"], (leaves, out, rare)


if __name__ == "__main__":
    test_alarms(); print("ok")
