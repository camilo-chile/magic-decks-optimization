"""The tournament of the four final decks as dashboard rows: writes cup.json and cupbars.json in data/model/dashboard/.

Reads data/model/dashboard/tournament.json, written by data/model/simulators/table/run.py (four players at one table, every seat
order equally often). cup.json has one row per deck; cupbars.json has one row per bar or point of the charts.

Run: python scripts/dashboard_tournament.py
"""
import json
import sys
from pathlib import Path

OUT = Path(__file__).resolve().parents[1] / "data" / "model" / "dashboard"
DECKS = ("azula", "ezio", "toph", "kilo")
TURNS = range(5, 14)


def main():
    cup = json.loads((OUT / "tournament.json").read_text(encoding="utf-8"))
    ranking = sorted(DECKS, key=lambda d: -cup["decks"][d]["win"])
    rows, bars = [], []

    def bar(chart, order, key, deck, value):
        bars.append({"id": f"{chart}-{key}-{deck}", "chart": chart, "order": order, "key": str(key), "deck": deck.title(), "value": value})

    for place, deck in enumerate(ranking, 1):
        d = cup["decks"][deck]
        rows.append({"id": deck, "deck": deck.title(), "place": place, "games": cup["games"], "win": d["win"], "ci": cup["wins"][deck]["ci"],
                     "turn": d["turn"], "fast": d["fast"], "kills": d["kills"], "damage": d["damage"], "last": d["place"][3],
                     **{f"over_{o}": d["outlasts"].get(o) for o in DECKS}})
        for i, value in enumerate(d["seat"], 1):
            bar("seat", i, i, deck, value)
        for i, value in enumerate(d["place"], 1):
            bar("place", i, i, deck, value)
        for i, (key, value) in enumerate(zip(("combat", "drain", "combo"), d["cause"]), 1):
            bar("cause", i, key, deck, value)
        for turn in TURNS:
            bar("turn", turn, turn, deck, d["turns"][str(turn)])
        for i, (key, table) in enumerate((("main", d["win"]), *((k, cup["control"][k]) for k in ("answers_off", "answers_double", "no_tax"))), 1):
            value = table if key == "main" else table[deck]["pct"] if isinstance(table[deck], dict) else table[deck]
            bar("control", i, key, deck, value)
    total = sum(r["win"] for r in rows)
    if abs(total - 100) > 0.5:
        raise SystemExit(f"the wins of the four decks add up to {total}, not 100")
    for name, data in (("cup", rows), ("cupbars", bars)):
        (OUT / f"{name}.json").write_text(json.dumps({"rows": data}, ensure_ascii=False, indent=1) + "\n", encoding="utf-8")
        print(f"{name}.json: {len(data)} rows", flush=True)
    print(" > ".join(f"{r['deck']} {r['win']} %" for r in rows), flush=True)


if __name__ == "__main__":
    sys.stdout.reconfigure(encoding="utf-8")
    main()
