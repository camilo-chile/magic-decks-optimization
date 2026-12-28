"""Offline tests of scripts/dashboard_simstats.py (the simulation section of the dashboard)."""
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent.parent / "scripts"))
import dashboard_simstats as ds  # noqa: E402


def row(d):
    return {"d": d, "ci": [d - 0.2, d + 0.2], "pods": {}, "games": 100}


def test_the_cards_a_deck_misses_most_come_first():
    rows = ds.card_rows("Toph", {"seats": {"A|R": row(-1.0), "B|R": row(-2.5), "C|R": row(0.4)}}, top=2)
    assert [(r["card"], r["loss"], r["low"], r["high"]) for r in rows] == [("B", 2.5, 2.3, 2.7), ("A", 1.0, 0.8, 1.2)]


def test_an_outside_card_counts_once_with_its_longest_run():
    last = {"one": {"A|X": row(0.9), "B|X": row(0.1), "A|Y": row(-0.9)}, "two": {"A|X": row(0.3)}}
    assert [r["cards"] for r in ds.outside_rows("Toph", last)] == [0, 1, 1]
    assert ds.outside_rows("Toph", {}) == []


def test_scores_carry_the_gain_over_iteration_3():
    old, new = ({k: v for k, _ in ds.PODS} for v in (20.0, 27.5))
    rows = ds.score_rows("Kilo", {"iter35": new, "iter3": old})
    assert len(rows) == 10 and [r["stage"] for r in rows[::5]] == ["iter3", "iter35"]
    assert rows[0]["gain"] == 0 and (rows[5]["score"], rows[5]["gain"], rows[5]["pod"]) == (27.5, 7.5, "All tables")


if __name__ == "__main__":
    for name, test in list(globals().items()):
        if name.startswith("test_"):
            test()
            print("ok", name)
