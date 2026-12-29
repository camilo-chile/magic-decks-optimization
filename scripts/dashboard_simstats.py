"""Dataset of the dashboard with the simulated games behind the final lists (owner, 2026-12-27).

Counts only the useful games: the measurements that back a card today and the last check of every serious card outside the
final lists. The score (W) is the share of simulated games won by turns 8 to 15, average; each deck has its own simulator, so a
deck is compared with its own versions only. Scores: data/cache/optimality/close/levels.py <deck> <threads> 30000.

  python scripts/dashboard_simstats.py      writes simstats, simscores, simcards and simoutside .json in data/model/dashboard/
"""
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
OUT = ROOT / "data" / "model" / "dashboard"
RUNS = ROOT / "data" / "cache" / "optimality" / "close"  # the logs and swaps of the last check
SLUGS = {"Azula": "fire-lord-azula", "Toph": "toph-the-first-metalbender", "Ezio": "ezio-auditore-da-firenze", "Kilo": "spanish-deck"}
PODS = (("W", "All tables"), ("wide", "Go-wide"), ("mid", "Midrange"), ("control", "Control"), ("friends", "Friends' pod"))
STAGES = ("base", "iter1", "iter2", "iter3", "iter35")
MARK = 0.50  # points of W a card needs before it is even discussed


def swaps(path):
    """(comparisons, games) of one run of the last check."""
    if not path.exists():
        return 0, 0
    data = json.loads(path.read_text(encoding="utf-8"))
    rows = [x for k in ("seats", "one", "two") for x in data.get(k, {}).values()]
    return len(rows), sum(x.get("games") or 0 for x in rows)


def score_rows(deck, levels):
    """The simulator score of each version of a deck, by type of table, and what it gains over iteration 3."""
    return [{"id": f"{deck.lower()}-{stage}-{i}", "deck": deck, "stage": stage, "pod": pod, "order": i, "score": levels[stage][k],
             "gain": round(levels[stage][k] - levels["iter3"][k], 2)}
            for stage in STAGES if stage in levels for i, (k, pod) in enumerate(PODS)]


def card_rows(deck, last, top=8):
    """What each card adds: every seat of the final list gave its place to the same outside card, one at a time."""
    seats = sorted(((-v["d"], k.split("|", 1)[0], v["ci"]) for k, v in last.get("seats", {}).items()), reverse=True)
    return [{"id": f"{deck.lower()}-{i}", "deck": deck, "order": i, "card": card, "loss": round(d, 2),
             "low": round(-ci[1], 2), "high": round(-ci[0], 2)} for i, (d, card, ci) in enumerate(seats[:top], 1)]


def outside_rows(deck, last):
    """Each outside card in its best seat, from the longest run it had, sorted into three groups around MARK."""
    best = {}
    for stage in ("one", "two"):  # the second stage repeats the best seat of each card with four times the games
        found = {}
        for k, v in last.get(stage, {}).items():
            card = k.split("|", 1)[1]
            if card not in found or v["d"] > found[card]:
                found[card] = v["d"]
        best.update(found)
    groups = (("Over the mark (+0.50)", lambda d: d >= MARK), ("About the same", lambda d: -MARK < d < MARK), ("Worse", lambda d: d <= -MARK))
    return [{"id": f"{deck.lower()}-{i}", "deck": deck, "order": i, "result": name, "cards": sum(1 for d in best.values() if test(d))}
            for i, (name, test) in enumerate(groups)] if best else []


def main():
    stats, cards, outside_groups, scores = [], [], [], []
    for deck, slug in SLUGS.items():
        rows = json.loads((RUNS / "evidence-before" / f"{slug}.measure.json").read_text(encoding="utf-8"))["cards"]
        runs = [(len(rows), sum(r.get("games") or 0 for r in rows.values()))] + \
            [swaps(RUNS / f"{kind}-{deck.lower()}.json") for kind in ("re", "fin", "contest")]
        path = RUNS / f"fin-{deck.lower()}.json"
        last = json.loads(path.read_text(encoding="utf-8")) if path.exists() else {"one": {}}
        cards += card_rows(deck, last)
        levels = json.loads((RUNS / f"levels-{deck.lower()}.json").read_text(encoding="utf-8"))
        scores += score_rows(deck, levels)
        outside_groups += outside_rows(deck, last)
        outside = {k.split("|", 1)[1] for k in last["one"]}
        inside = {k.split("|", 1)[0] for k in last.get("seats", {})}  # every card of the list gave its seat too, basic lands once each
        stats.append({"id": deck.lower(), "deck": deck, "games": sum(g for _, g in runs), "comparisons": sum(n for n, _ in runs),
                      "tested_cards": len(inside | outside), "outside_cards": len(outside), "score": levels["iter35"]["W"],
                      "gain": round(levels["iter35"]["W"] - levels["iter3"]["W"], 2)})
        print(f"{deck}: {stats[-1]['games']:,} useful games, {stats[-1]['comparisons']:,} comparisons, {len(inside | outside)} cards tested ({len(inside)} of the list, {len(outside)} outside)", flush=True)
    for name, rows in (("simstats", stats), ("simscores", scores), ("simcards", cards), ("simoutside", outside_groups)):
        (OUT / f"{name}.json").write_text(json.dumps({"rows": rows}, ensure_ascii=False, indent=1) + "\n", encoding="utf-8")
        print(f"{name}.json: {len(rows)} rows", flush=True)


if __name__ == "__main__":
    sys.stdout.reconfigure(encoding="utf-8")
    main()
