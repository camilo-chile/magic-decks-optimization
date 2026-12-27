#!/usr/bin/env python3
"""Independent alarm against silent card mistakes (owner, 2026-12-27, after Ozai and Electro were about to leave Azula).

Compares each deck list with the real decks of the same commander on EDHREC (its JSON page) and flags
  LEAVES  a card of today's list that the new list drops and that at least MIN_PCT % of the real decks play, and
  OUT     an owned card outside the new list that at least MIN_PCT % of the real decks play, and
  RARE    a card that enters and is not among the cards EDHREC lists for the commander.
Popularity is not power: a flag never decides, it demands a written answer before the owner sees the list. Run it with no arguments
(new lists in decks/phase2/optimal/, today's in decks/phase2/) or as `edhrec_alarm.py <slug>=<path of a list> ...`.
Output: decks/reports/edhrec-alarm.md and .progress.log; pages are cached in data/cache/edhrec/ (delete a file to read it again).
"""
import datetime, json, re, sys, time, urllib.request
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CACHE, OUT = ROOT / "data/cache/edhrec", ROOT / "decks/reports/edhrec-alarm.md"
SLUGS = {"ezio-auditore-da-firenze": None, "toph-the-first-metalbender": None, "fire-lord-azula": None, "spanish-deck": "kilo-apogee-mind"}
MIN_PCT = 15


def front(name):
    return name.split(" // ")[0].strip().lower()


def read_list(path):
    rows = (re.match(r"\d+ (.+?)(?: \([A-Z0-9]+\).*)?$", l.strip()) for l in Path(path).read_text(encoding="utf-8-sig").splitlines())
    return {front(m[1]): m[1] for m in rows if m}


def parse_page(page):
    """{card: (percent of decks, synergy in points, name)}"""
    cards = {}
    for group in page["container"]["json_dict"]["cardlists"]:
        for c in group["cardviews"]:
            if c.get("potential_decks"):
                cards[front(c["name"])] = (round(100 * c["num_decks"] / c["potential_decks"]), round(100 * c.get("synergy", 0)), c["name"])
    return cards


def alarms(today, new, real, owned, min_pct=MIN_PCT):
    leaves = sorted(((real[c][0], real[c][1], n) for c, n in today.items() if c not in new and c in real and real[c][0] >= min_pct), reverse=True)
    out = sorted(((p, s, n) for c, (p, s, n) in real.items() if p >= min_pct and c in owned and c not in new and c not in today), reverse=True)
    rare = sorted(n for c, n in new.items() if c not in today and c not in real)
    return leaves, out, rare


def page_of(slug):
    f = CACHE / f"{slug}.json"
    if not f.exists():
        CACHE.mkdir(parents=True, exist_ok=True)
        req = urllib.request.Request(f"https://json.edhrec.com/pages/commanders/{slug}.json",
                                     headers={"User-Agent": "mazos-magic-deck-tools/1.0", "Accept": "application/json"})
        f.write_bytes(urllib.request.urlopen(req, timeout=30).read()); time.sleep(1.5)
    return json.loads(f.read_text(encoding="utf-8")), datetime.date.fromtimestamp(f.stat().st_mtime)


def main(argv):
    given, t0, log = dict(a.split("=", 1) for a in argv), time.time(), OUT.with_suffix(".progress.log")
    text = [f"# Alarm against real decks (EDHREC), {datetime.date.today()}", "", f"Cards in {MIN_PCT} % or more of the real decks. A flag asks for a written answer; it does not decide.", ""]
    log.write_text("", encoding="utf-8")
    for i, (slug, page_slug) in enumerate(SLUGS.items(), 1):
        path = given.get(slug) or ROOT / f"decks/phase2/optimal/{slug}.txt"
        if not Path(path).exists():
            path = ROOT / f"decks/phase2/{slug}.txt"
        page, day = page_of(page_slug or slug)
        pool = json.loads((ROOT / f"data/model/phase2/pool-{slug}.json").read_text(encoding="utf-8"))
        owned = {front(c["name"]) for c in pool.get("cards") or pool["candidates"]}
        leaves, out, rare = alarms(read_list(ROOT / f"decks/phase2/{slug}.txt"), read_list(path), parse_page(page), owned)
        text += [f"## {slug} (page read {day})", "", "| Alarm | Card | % of decks | Synergy |", "|---|---|---|---|"]
        text += [f"| {k} | {n} | {p} | {s:+d} |" for k, rows in (("LEAVES", leaves), ("OUT", out)) for p, s, n in rows]
        text += [f"| RARE (enters) | {n} | - | - |" for n in rare] + [""]
        line = f"{datetime.datetime.now():%H:%M:%S} {i}/{len(SLUGS)} {slug}: {len(leaves)} leave, {len(out)} out, {len(rare)} rare; ETA {(time.time() - t0) / i * (len(SLUGS) - i):.0f} s"
        print(line, flush=True)
        with log.open("a", encoding="utf-8") as h:
            h.write(line + "\n")
    OUT.write_text("\n".join(text), encoding="utf-8")
    print("written", OUT.relative_to(ROOT))


if __name__ == "__main__":
    main(sys.argv[1:])
