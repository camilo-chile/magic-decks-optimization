#!/usr/bin/env python3
"""Owned-card inventory: ManaBox collection CSV -> one record per card (oracle ID).

Run it with the "Run Python File" button (no arguments). No network. It reads
the newest data/collection/ManaBox_Collection_<date>.csv (every binder and deck of the export; tracked in
git as the collection backup) and the Scryfall oracle
bulk file cached under data/cache/, and writes data/cache/collection_inventory.json plus a
short text summary next to it. Phases 7 and 8 read that file: an owned copy costs 0, and one
physical copy can sit in only one deck (decision D5).

Per card: total copies, copies by language, the printings (set, number, language, finish,
condition) and the places (binder or deck name and type). Problems are listed, never hidden:
names the bulk file does not know, proxies, languages other than English or Spanish, and
conditions worse than lightly played (decision D6).

RESERVED_BINDERS (owner rule, 2026-10-18): a binder whose copies are `reserved` never counts as usable. It held
the cards of his Standard decks ("Assassin's Creed"); on 2026-10-26, for Phase 2, he decided not to scan those cards
at all, so the set is empty again and the mechanism stays for future restrictions. A creature of a reserved binder, and
any proxy (four good-quality proxies are allowed as commanders only), may be the COMMANDER of a project deck: those
cards are listed in `commander_ok`.

Phase 2 layout (owner, 2026-10-26): after a full rescan every card, basic lands and tokens included, sits in a
binder by language (Spanish, English); the decks are plain decklists that are not registered in the collection, so
nothing counts twice. The language of each row is the one ManaBox recorded; a binder whose name says Spanish or English
and holds a card of the other language is reported as `language_binder_mismatch` (a scan error to fix in the app).
Tokens and emblems (rows of a set whose name says Tokens or Emblems) are listed apart in `tokens`, never as cards.
"""
import csv
import json
import re
import sys
from collections import Counter, defaultdict
from datetime import datetime, timezone
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import layer_a as la  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
COLLECTION_DIR = ROOT / "data" / "collection"


# owner 2026-10-30: the decks are scanned one at a time, each export is cumulative; "purchase" (2026-11-13) adds the cards
# bought on 2026-11-09, the last change to the collection (owner, 2026-11-14: frozen, no more purchases)
# "gift" adds the boosters given to the owner: 14 cards on 2026-12-25 and an Avatar booster on 2026-12-26 (newest export wins)
STAGES = ("ezio", "azula", "toph", "rest", "purchase", "gift")
STAGE_FILE_RE = re.compile(r"^ManaBox_Collection_(\d{4}-\d{2}-\d{2})(?:_([a-z]+))?\.csv$")


def collection_sort_key(path):
    """(date, stage rank): the newest export wins and, on one day, the later stage (the more complete export)."""
    m = STAGE_FILE_RE.match(Path(path).name)
    if not m:
        return ("", -1)
    return (m.group(1), STAGES.index(m.group(2)) if m.group(2) in STAGES else -1)


def latest_collection_csv(directory=COLLECTION_DIR):
    """The newest data/collection/ManaBox_Collection_<YYYY-MM-DD>[_<stage>].csv, or None."""
    files = sorted(Path(directory).glob("ManaBox_Collection_*.csv"), key=collection_sort_key)
    return files[-1] if files else None


CSV_PATH = latest_collection_csv()
OUT_PATH = ROOT / "data" / "cache" / "collection_inventory.json"
RESERVED_BINDERS = set()  # owner rule 2026-10-18 reserved "Assassin's Creed"; dropped 2026-10-26 (those cards are not scanned)
PROJECT_DECKS = {"toph": "toph-the-first-metalbender", "azula": "fire-lord-azula", "ezio": "ezio-auditore-da-firenze"}
TOKEN_SET_RE = re.compile(r"\b(tokens?|emblems?)\b", re.I)
BINDER_LANGUAGE_RES = (("es", re.compile(r"span|espa", re.I)), ("en", re.compile(r"engl|ingl", re.I)))
LANGUAGES_OK = {"en", "es"}
CONDITIONS_OK = {"near_mint", "mint", "excellent", "lightly_played", "good", ""}  # ManaBox spellings vary


def read_rows(path):
    """The rows of a ManaBox CSV as dicts with lower-case header names."""
    with open(path, encoding="utf-8-sig", newline="") as fh:
        reader = csv.DictReader(fh)
        reader.fieldnames = [h.strip().lower() for h in reader.fieldnames or []]
        return list(reader)


def truthy(value):
    return str(value or "").strip().lower() in ("true", "1", "yes")


def is_token_row(row):
    """True for a token or emblem: ManaBox names the set "<Set> Tokens" or "<Set> Emblems"."""
    return bool(TOKEN_SET_RE.search(row.get("set name") or ""))


def binder_language(binder):
    """The language a binder's name promises ("Spanish Cards", "Inglés"), or None for any other name."""
    for lang, pattern in BINDER_LANGUAGE_RES:
        if pattern.search(binder or ""):
            return lang
    return None


def build_inventory(rows, index, reserved=frozenset()):
    """Aggregate CSV rows into the inventory dict. `index` is layer_a.build_index(...)."""
    reserved = {r.strip().lower() for r in reserved}
    cards = {}
    commander_ok = {}
    problems = defaultdict(list)
    totals = Counter()
    tokens = {}

    def commander_source(card, source):
        key = card.get("oracle_id") or card["name"]
        entry = commander_ok.setdefault(key, {"oracle_id": card.get("oracle_id"), "name": card["name"], "sources": []})
        entry["sources"].append(source)

    for r in rows:
        qty = int(r.get("quantity") or 1)
        name = (r.get("name") or "").strip()
        binder = (r.get("binder name") or "").strip()
        btype = (r.get("binder type") or "").strip().lower()
        lang = (r.get("language") or "").strip().lower()
        cond = (r.get("condition") or "").strip().lower().replace(" ", "_")
        totals["rows"] += 1
        totals["copies"] += qty
        if is_token_row(r):
            tkey = (name.casefold(), (r.get("set code") or "").strip().lower(), (r.get("collector number") or "").strip(), lang)
            tok = tokens.setdefault(tkey, {"name": name, "set": tkey[1], "number": tkey[2], "language": lang,
                                           "quantity": 0, "scryfall_id": (r.get("scryfall id") or "").strip(), "binders": set()})
            tok["quantity"] += qty
            tok["binders"].add(binder)
            totals["tokens"] += qty
            continue
        if truthy(r.get("proxy")):
            problems["proxies"].append(f"{name} x{qty} ({binder})")
            card = index.get(la.normalize(name))
            if card is not None:
                commander_source(card, f"proxy:{binder}")  # proxies may only be commanders (owner rule)
            continue  # no proxies (D6): never counted as owned
        card = index.get(la.normalize(name))
        if card is None:
            problems["unknown_names"].append(f"{name} x{qty} ({binder})")
            continue
        if binder.lower() in reserved and "creature" in (card.get("type_line") or "").lower():
            commander_source(card, f"reserved:{binder}")
        if lang not in LANGUAGES_OK:
            problems["languages_other_than_en_es"].append(f"{name} [{lang or '?'}] x{qty} ({binder})")
        promised = binder_language(binder)
        if promised and lang in LANGUAGES_OK and lang != promised:
            problems["language_binder_mismatch"].append(f"{name} [{lang}] x{qty} in {binder}")
        if cond not in CONDITIONS_OK:
            problems["worse_than_lightly_played"].append(f"{name} [{cond}] x{qty} ({binder})")
        key = card.get("oracle_id") or card["name"]
        entry = cards.setdefault(key, {
            "oracle_id": card.get("oracle_id"), "name": card["name"], "copies": 0,
            "by_language": Counter(), "printings": [], "places": Counter(),
            "reserved_copies": 0, "reserved_by_language": Counter(), "in_project_deck": Counter(),
        })
        entry["copies"] += qty
        entry["by_language"][lang or "?"] += qty
        entry["places"][f"{btype}:{binder}"] += qty
        entry["printings"].append({
            "set": (r.get("set code") or "").strip().lower(),
            "number": (r.get("collector number") or "").strip(),
            "language": lang, "foil": (r.get("foil") or "").strip().lower(),
            "condition": cond, "quantity": qty, "scryfall_id": (r.get("scryfall id") or "").strip(),
            "binder": binder, "binder_type": btype,
        })
        if binder.lower() in reserved:
            entry["reserved_copies"] += qty
            entry["reserved_by_language"][lang or "?"] += qty
        if btype == "deck" and binder.lower() in PROJECT_DECKS:
            entry["in_project_deck"][PROJECT_DECKS[binder.lower()]] += qty
    out_cards = []
    for entry in sorted(cards.values(), key=lambda e: e["name"].casefold()):
        entry["by_language"] = dict(entry["by_language"])
        entry["reserved_by_language"] = dict(entry["reserved_by_language"])
        entry["places"] = dict(entry["places"])
        entry["in_project_deck"] = dict(entry["in_project_deck"])
        out_cards.append(entry)
    return {
        "generated_utc": datetime.now(timezone.utc).strftime("%Y-%m-%dT%H:%M:%SZ"),
        "reserved_binders": sorted(reserved),
        "rows": totals["rows"], "copies_in_csv": totals["copies"],
        "unique_cards": len(out_cards), "owned_copies": sum(c["copies"] for c in out_cards),
        "token_copies": totals["tokens"],
        "tokens": [dict(t, binders=sorted(t["binders"])) for t in sorted(tokens.values(), key=lambda t: (t["name"].casefold(), t["set"], t["number"]))],
        "problems": {k: v for k, v in problems.items()},
        "commander_ok": sorted(commander_ok.values(), key=lambda e: e["name"].casefold()),
        "cards": out_cards,
    }


def summary(inv):
    """A short human-readable summary."""
    langs = Counter()
    for c in inv["cards"]:
        langs.update(c["by_language"])
    lines = [
        f"rows {inv['rows']}, copies in the CSV {inv['copies_in_csv']}",
        f"owned copies counted {inv['owned_copies']} of {inv['unique_cards']} unique cards "
        f"(by language: {dict(langs)})",
        f"tokens and emblems (not cards): {inv['token_copies']} copies in {len(inv['tokens'])} printings",
        f"reserved binders: {inv['reserved_binders'] or 'none'}; reserved copies "
        f"{sum(c['reserved_copies'] for c in inv['cards'])} (never usable); cards allowed as commander only: "
        f"{len(inv.get('commander_ok', []))}",
    ]
    for kind, items in inv["problems"].items():
        lines.append(f"PROBLEM {kind}: {len(items)} e.g. {items[:3]}")
    if not inv["problems"]:
        lines.append("no problems")
    return "\n".join(lines)


def main():
    """Read the collection CSV and write the inventory file."""
    if CSV_PATH is None:
        print("No data/collection/ManaBox_Collection_<YYYY-MM-DD>.csv found. Export the collection "
              "from ManaBox and save it there first.")
        sys.exit(2)
    print(f"Reading {CSV_PATH.relative_to(ROOT)}")
    bulk = la.latest_bulk()
    if bulk is None:
        print("No oracle bulk file in data/cache/. Run scripts/collect_research_data.py first.")
        sys.exit(2)
    index = la.build_index(list(la.iter_cards(bulk)))
    inv = build_inventory(read_rows(CSV_PATH), index, RESERVED_BINDERS)
    inv["bulk_file"] = bulk.name
    OUT_PATH.parent.mkdir(parents=True, exist_ok=True)
    OUT_PATH.write_text(json.dumps(inv, indent=1, ensure_ascii=False), encoding="utf-8")
    text = summary(inv)
    OUT_PATH.with_suffix(".txt").write_text(text + "\n", encoding="utf-8")
    print(text)
    print(f"wrote {OUT_PATH.relative_to(ROOT)} (and .txt)")


if __name__ == "__main__":
    main()
