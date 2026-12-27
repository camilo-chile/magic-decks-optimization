#!/usr/bin/env python3
"""Coverage ledger of EVERY owned card (owner, 2026-12-27: "tu debes ser la capa de seguridad y para todas las cartas").

One row per nonbasic card of each deck's pool, in the list or not, with the independent checks it has. A deck is COVERED only when every
card has what it needs; the command exits with 1 while one is missing, so no list is shown as final by mistake.
  sim     measured in the whole deck (`decks/phase2/optimal/<slug>.measure.json`, evidence "measured")
  usage   the logs show that the simulator plays it well (`<slug>.usage.json`: {"cards": {name: {"ok": bool, "note": str}}}); asked of every sim card
  expert  blind verdict without any number (`<slug>.expert.json`: {"cards": {name: {"verdict": "in|close|out", "reason": str}}}); asked of ALL cards
  real    % of the real decks of the commander (page cached by scripts/edhrec_alarm.py)
CONFLICT rows (today's or a new list against the expert, a popular card, or a card played badly by the simulator) go to the top: each needs
a written answer. Run with no arguments. Output: decks/reports/card-ledger.md and .progress.log.
"""
import datetime, json, sys, time
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import edhrec_alarm as ea

ROOT, OUT = ea.ROOT, ea.ROOT / "decks/reports/card-ledger.md"
OPT = ROOT / "decks/phase2/optimal"


def rows_of(pool, new, measure, usage, expert, real):
    """[(name, in_list, sim, usage, expert, real %, missing checks, conflicts)]"""
    by = lambda d: {ea.front(k): v for k, v in d.items()}
    measure, usage, expert, rows = by(measure), by(usage), by(expert), []
    for name in pool:
        c = ea.front(name); inn = c in new
        sim = measure.get(c, {}).get("evidence") == "measured"
        use, exp, pct = usage.get(c, {}).get("ok"), expert.get(c, {}).get("verdict"), real.get(c, (0,))[0]
        missing = [k for k, bad in (("usage", sim and use is None), ("expert", exp is None)) if bad]
        conflict = [t for t, bad in (("simulator plays it badly", use is False), ("expert says in, list says out", exp == "in" and not inn),
                                     ("expert says out, list says in", exp == "out" and inn), (f"in {pct} % of real decks, out", pct >= ea.MIN_PCT and not inn)) if bad]
        rows.append((name, inn, sim, use, exp, pct, missing, conflict))
    return rows


def load(path):
    return json.loads(path.read_text(encoding="utf-8")).get("cards", {}) if path.exists() else {}


def main():
    t0, log, ok = time.time(), OUT.with_suffix(".progress.log"), True
    head = [f"# Coverage of every owned card, {datetime.date.today()}", "", "| Deck | Cards | Measured | Use checked | Blind expert | Without all its checks | Conflicts |", "|---|---|---|---|---|---|---|"]
    body = []; log.write_text("", encoding="utf-8")
    for i, (slug, page) in enumerate(ea.SLUGS.items(), 1):
        pool = json.loads((ROOT / f"data/model/phase2/pool-{slug}.json").read_text(encoding="utf-8")); pool = pool.get("cards") or pool["candidates"]
        lst = OPT / f"{slug}.txt"; new = ea.read_list(lst if lst.exists() else ROOT / f"decks/phase2/{slug}.txt")
        rows = rows_of([c["name"] for c in pool if not c.get("basic")], new, load(OPT / f"{slug}.measure.json"), load(OPT / f"{slug}.usage.json"), load(OPT / f"{slug}.expert.json"), ea.parse_page(ea.page_of(page or slug)[0]))
        miss = [r for r in rows if r[6]]; conf = [r for r in rows if r[7]]; ok &= not miss
        head.append(f"| {slug} | {len(rows)} | {sum(r[2] for r in rows)} | {sum(r[3] is not None for r in rows)} | {sum(r[4] is not None for r in rows)} | {len(miss)} | {len(conf)} |")
        body += ["", f"## {slug}", "", "| Card | List | Conflict | Missing | Real decks % |", "|---|---|---|---|---|"]
        body += [f"| {r[0]} | {'in' if r[1] else 'out'} | {'; '.join(r[7]) or '-'} | {', '.join(r[6]) or '-'} | {r[5] or '-'} |" for r in sorted(rows, key=lambda r: (not r[7], not r[6], -r[5], r[0]))]
        line = f"{datetime.datetime.now():%H:%M:%S} {i}/{len(ea.SLUGS)} {head[-1]} ETA {(time.time() - t0) / i * (len(ea.SLUGS) - i):.0f} s"
        print(line, flush=True)
        with log.open("a", encoding="utf-8") as h:
            h.write(line + "\n")
    OUT.write_text("\n".join(head + body) + "\n", encoding="utf-8")
    print("COVERED" if ok else "NOT COVERED", "->", OUT.relative_to(ROOT))
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
