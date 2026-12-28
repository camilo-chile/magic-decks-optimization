"""Every serious card outside the final lists, for the last re-measurement (after the copies were shared)."""
import json, sys, re
from pathlib import Path
R = Path(__file__).resolve().parents[4]; sys.path.insert(0, str(R / "scripts"))
import check_verdicts as cv
def out_cards(slug):
    p = cv.paths(slug); deck = cv.read_list(p["list"]); v = cv.read_json(p["verdicts"]); m = cv.read_json(p["measure"])["cards"]; rows = {cv.key(n): n for n in m}
    old = cv.read_list(R / "decks/phase2/optimal/before-sharing" / f"{slug}.txt")
    need = {**cv.serious_left_out(deck, v)}
    for n, r in m.items():
        if cv.key(n) not in deck[1] and cv.key(n) not in deck[0] and not cv.is_basic(cv.key(n)) and r.get("evidence") == "measured": need.setdefault(cv.key(n), n)
    return {rows.get(k, n): m.get(rows.get(k, n), {}) for k, n in need.items()}
if __name__ == "__main__":
    for s in cv.SLUGS:
        o = out_cards(s); print(s, len(o), "no row:", [n for n, r in o.items() if not r], "not measured:", sum(r.get("evidence") != "measured" for r in o.values()))
