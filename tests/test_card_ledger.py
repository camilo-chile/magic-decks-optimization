"""Offline test of scripts/card_ledger.py: python tests/test_card_ledger.py"""
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "scripts"))
import card_ledger as cl


def test_rows():
    rows = {r[0]: r for r in cl.rows_of(["Ozai, the Phoenix King", "Notion Rain", "Unknown", "Fine"], {"notion rain": 1, "fine": 1},
            {"Ozai, the Phoenix King": {"evidence": "measured"}, "Notion Rain": {"evidence": "measured"}, "Fine": {"evidence": "measured"}},
            {"Ozai, the Phoenix King": {"ok": False}, "Fine": {"ok": True}}, {"Ozai, the Phoenix King": {"verdict": "in"}, "Notion Rain": {"verdict": "out"}, "Fine": {"verdict": "in"}},
            {"ozai, the phoenix king": (42, 37, "Ozai")})}
    assert len(rows["Ozai, the Phoenix King"][7]) == 3 and not rows["Ozai, the Phoenix King"][6]
    assert rows["Notion Rain"][6] == ["usage"] and rows["Notion Rain"][7] == ["expert says out, list says in"]
    assert rows["Unknown"][6] == ["expert"] and not rows["Fine"][6] and not rows["Fine"][7]


if __name__ == "__main__":
    test_rows(); print("ok")
