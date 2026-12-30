"""Offline tests of scripts/dashboard_functions.py and scripts/dashboard_tournament.py (run with: python tests/test_dashboard_functions.py)."""
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "scripts"))
import dashboard_functions as df  # noqa: E402
import plan_density as pd  # noqa: E402

ARCHETYPES, META = pd.load_archetypes()


def numbers(slug):
    plan = json.loads((ROOT / "decks" / "phase2" / f"{slug}.plan.json").read_text(encoding="utf-8"))
    return df.expert_numbers(ARCHETYPES, META, plan)[0]


def rows(name):
    return json.loads((ROOT / "data" / "model" / "dashboard" / f"{name}.json").read_text(encoding="utf-8"))["rows"]


def test_overlap():
    assert df.overlap([(28, 35), (20, 32)]) == (28, 32)
    assert df.overlap([(28, 34), (15, 28)]) == (28, 34)  # they meet in one number only: the main plan rules


def test_expert_numbers():
    azula, toph, ezio = numbers("fire-lord-azula"), numbers("toph-the-first-metalbender"), numbers("ezio-auditore-da-firenze")
    assert azula["ramp"] == (12, 14) and azula["protection"] == (6, 8)  # a commander of 4 mana that acts by attacking
    assert toph["ramp"] == (18, 20) and toph["protection"] == (3, 4)  # already a ramp plan: no extra
    assert ezio["ramp"] == (10, 12) and ezio["creatures"] == (28, 32)


def test_needs_rows():
    needs = rows("needs")
    assert len({r["id"] for r in needs}) == len(needs)
    for r in needs:
        assert (r["state"] == "under") == (r["low"] != "" and r["have"] < r["low"]), r["id"]
        assert bool(r["note_es"]) == bool(r["note_en"]) == (r["state"] == "under"), r["id"]


def test_tournament_rows():
    cup = rows("cup")
    assert [r["win"] for r in cup] == sorted((r["win"] for r in cup), reverse=True)
    for a in cup:
        for b in cup:
            if a is not b:
                assert abs(a[f"over_{b['id']}"] + b[f"over_{a['id']}"] - 100) < 0.2


def test_duels_and_the_narrated_game():
    duels = rows("duels")
    assert len(duels) == 6 and len({r["id"] for r in duels}) == 6
    for r in duels:
        assert abs(r["win_a"] + r["win_b"] - 100) < 0.2, r["id"]
    game = rows("cupgame")
    assert [r["order"] for r in game] == list(range(1, len(game) + 1))
    assert all(r["es"] and r["en"] for r in game)
    assert [r["turn"] for r in game] == sorted(r["turn"] for r in game)


if __name__ == "__main__":
    tests = [f for n, f in sorted(globals().items()) if n.startswith("test_")]
    for f in tests:
        f()
    print(f"{len(tests)} tests passed")
