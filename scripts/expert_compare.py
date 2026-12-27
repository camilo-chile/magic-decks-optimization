#!/usr/bin/env python3
"""The blind expert's verdicts (decks/phase2/optimal/<slug>.expert.json) against today's list: who disagrees, and the candidates to measure.

Run with no arguments. For each deck with an expert file it checks that every pool card has a verdict and writes
decks/reports/expert-compare.md (.progress.log) and decks/phase2/optimal/<slug>.candidates.json: the ONE measuring run of brief section 12
takes these cards: today's, expert "in" or "close", cards in edhrec_alarm.MIN_PCT % or more of the real decks, every card that an earlier
version of the deck played (Gavel of the Righteous was lost in iteration 2 and nobody noticed) or this round found, every card the 3.5 build judged serious
(the two judgments disagree, so it is measured; 106 were lost until 2026-12-27), and every "out" whose reason
leans on another owned card: "X does it better" is card against card, not a reason (owner, 2026-12-27: two cards of one job may both belong).
"""
import datetime, json, re, sys, time
from collections import Counter
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import edhrec_alarm as ea

OPT, OUT = ea.ROOT / "decks/phase2/optimal", ea.ROOT / "decks/reports/expert-compare.md"


HISTORY = {"ezio-auditore-da-firenze": "ezio", "toph-the-first-metalbender": "toph", "fire-lord-azula": "azula", "spanish-deck": "kilo"}


def played_before(slug):
    """Cards of every earlier version (decks/history) and of the lists this round delivered before its engines were corrected."""
    files = [*(ea.ROOT / "decks/history").glob(f"{HISTORY[slug]}-*.txt"), OPT / f"{slug}.txt", *(ea.ROOT / f"data/cache/optimality/{HISTORY[slug]}").glob("list-[KN].txt")]
    return {c for f in files if f.exists() for c in ea.read_list(f)}


def serious_out(verdicts):
    """Cards that the 3.5 build left out as serious candidates. If the blind expert says "out", the two disagree: measure."""
    return {ea.front(n) for n, v in verdicts.get("out", {}).items() if v.get("class") == "serious"}


def leaning(reasons):
    """The "out" cards whose reason names another owned card. reasons {name: (verdict, reason)}"""
    short = {n: n.split(" // ")[0].split(",")[0] for n in reasons}
    rx = {n: re.compile(r"\b" + re.escape(k) + r"\b") for n, k in short.items() if len(k) > 5}
    return {n for n, (v, why) in reasons.items() if v == "out" and any(o != n and short[o] != short[n] and x.search(why) for o, x in rx.items())}


def compare(pool, today, expert, real, weak=frozenset()):
    """pool {front: (name, holders)}, today {front: name}, expert {front: verdict}, real {front: (pct, ..)}"""
    pct = lambda c: real.get(c, (0,))[0]
    row = lambda c: (pool[c][0], pool[c][1], pct(c))
    return {"missing": sorted(pool[c][0] for c in pool if c not in expert),
            "today_out": [row(c) for c in pool if c in today and expert.get(c) == "out"],
            "today_close": [row(c) for c in pool if c in today and expert.get(c) == "close"],
            "in_not_today": [row(c) for c in pool if c not in today and expert.get(c) == "in"],
            "candidates": sorted(pool[c][0] for c in pool if c not in today and (expert.get(c) in ("in", "close") or pct(c) >= ea.MIN_PCT or c in weak))}


def main():
    t0, log = time.time(), OUT.with_suffix(".progress.log"); log.write_text("", encoding="utf-8")
    text = [f"# Blind expert against today's lists, {datetime.date.today()}", ""]
    for i, (slug, page) in enumerate(ea.SLUGS.items(), 1):
        f = OPT / f"{slug}.expert.json"
        if f.exists():
            cards = json.loads(f.read_text(encoding="utf-8"))["cards"]; e = {ea.front(k): v["verdict"] for k, v in cards.items()}
            weak = {ea.front(n) for n in leaning({k: (v["verdict"], v["reason"]) for k, v in cards.items()})}
            built = ea.ROOT / f"decks/phase2/iter35/{slug}.verdicts.json"
            before = played_before(slug) | (serious_out(json.loads(built.read_text(encoding="utf-8"))) if built.exists() else set())
            p = json.loads((ea.ROOT / f"data/model/phase2/pool-{slug}.json").read_text(encoding="utf-8")); p = p.get("cards") or p["candidates"]
            pool = {ea.front(c["name"]): (c["name"], ", ".join(k[:4] for k in c["held_by"]) or "free") for c in p if not c.get("basic")}
            r = compare(pool, ea.read_list(ea.ROOT / f"decks/phase2/{slug}.txt"), e, ea.parse_page(ea.page_of(page or slug)[0]), weak | before)
            (OPT / f"{slug}.candidates.json").write_text(json.dumps(r["candidates"], ensure_ascii=False, indent=0), encoding="utf-8")
            text += [f"## {slug}", "", f"Verdicts: {dict(Counter(e.values()))}. Cards without verdict: {r['missing'] or 'none'}. Out with a card against card reason (not accepted): {len(weak)}. To measure: {len(r['candidates'])} candidates.", ""]
            for k, t in (("today_out", "In today's list, expert says out"), ("today_close", "In today's list, expert says close"), ("in_not_today", "Expert says in, not in today's list")):
                text += [f"### {t} ({len(r[k])})", ""] + [f"- {n} (held: {h}; real decks {q} %)" for n, h, q in sorted(r[k], key=lambda x: -x[2])] + [""]
        line = f"{datetime.datetime.now():%H:%M:%S} {i}/{len(ea.SLUGS)} {slug}: {'done' if f.exists() else 'no expert file yet'}; ETA {(time.time() - t0) / i * (len(ea.SLUGS) - i):.0f} s"
        print(line, flush=True)
        with log.open("a", encoding="utf-8") as h:
            h.write(line + "\n")
    OUT.write_text("\n".join(text), encoding="utf-8")


if __name__ == "__main__":
    main()
