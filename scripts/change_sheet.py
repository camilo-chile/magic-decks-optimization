#!/usr/bin/env python3
"""Change sheet of an iteration: which physical card leaves each deck, which one enters, and where to find it.

Run it with the "Run Python File" button (no arguments). It compares the decks as built (`data/model/phase2/assignment.json`,
from scripts/assign_copies.py) with the lists of `decks/phase2/` (or the folder given as argument; a second argument
gives another assignment file for the decks as built, when the project already holds the new one) and writes
`decks/reports/change-sheet-<date>.md`, in Spanish because the owner reads it while he moves the cards. It uses the network
only for the Scryfall record of each moved copy (cached in data/cache/dashboard-cards/).

Rules
- A card that stays keeps its physical copy. A card that enters takes a copy of a language the deck may use, English first in
  the bilingual decks (owner, 2026-10-21), from the binders or from a deck that lets it go. The Spanish-only deck chooses first.
- The owner's binders (owner, 2026-12-26) are six groups, Assassin's Creed, Avatar and the rest, each in Spanish and in
  English, and inside each one the cards go by color: three or more colors first, then one color, with the two-color cards between
  their two colors. Every row gives the group, the color, and the Spanish name when the copy is in Spanish.
- Nothing is guessed: a card without a copy is printed as a problem and the exit code is 1.
"""
import json
import sys
from collections import Counter
from datetime import date
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import assign_copies as ac  # noqa: E402
import dashboard_cards as dc  # noqa: E402
import layer_a as la  # noqa: E402

ROOT = la.ROOT
DRAFTS = ROOT / "decks" / "phase2"
COLOR = {"W": "blanco", "U": "azul", "B": "negro", "R": "rojo", "G": "verde"}
LANGUAGE = {"es": "español", "en": "inglés"}
AC_SETS = {"acr", "pacr", "aacr"}
AVATAR_SETS = {"tla", "tle", "ptla", "atla"}


def group(set_code, language):
    """The owner's sub-collection of a copy, one of six."""
    code = set_code.lower()
    family = "Assassin's Creed" if code in AC_SETS else "Avatar" if code in AVATAR_SETS else "Otros"
    return f"{family} en {LANGUAGE[language]}"


def color_label(card):
    """The color section of a card: its own colors; a land shows the colors it makes, a colorless card its type."""
    type_line = card.get("type_line") or ""
    front = (card.get("card_faces") or [{}])[0]
    colors = card.get("colors") if card.get("colors") is not None else front.get("colors") or []
    if "Land" in type_line.split("//")[0]:
        made = [c for c in "WUBRG" if c in (card.get("color_identity") or [])]
        return "Tierra (" + ("-".join(COLOR[c] for c in made) if made else "sin color propio") + ")"
    colors = [c for c in "WUBRG" if c in colors]
    if not colors:
        return "Incoloro (artefacto)" if "Artifact" in type_line else "Incoloro"
    if len(colors) >= 3:
        return "Multicolor (" + "-".join(COLOR[c] for c in colors) + ")"
    return "-".join(COLOR[c] for c in colors).capitalize()


def copy_key(printing):
    """What makes two copies interchangeable: set, number, language, finish."""
    return (str(printing.get("set", "")).lower(), str(printing.get("number", "")), printing["language"],
            printing.get("foil") or "normal")


def plan(built, wanted, supply, policies):
    """Copies that move. `built` {slug: {oid: [(printing, qty)]}}, `wanted` {slug: {oid: qty}}, `supply` {oid: [(printing, qty)]}
    (the whole collection), `policies` {slug: "both" | "es"}.

    Returns ({slug: {"out": [(oid, printing, destination)], "in": [(oid, printing, source)]}}, problems); one row per copy;
    source and destination are None for the binders or the slug of a deck."""
    free = {oid: Counter() for oid in supply}
    shown = {}
    for oid, rows in supply.items():
        for printing, qty in rows:
            free[oid][copy_key(printing)] += qty
            shown[(oid, copy_key(printing))] = printing
    moves = {slug: {"out": [], "in": []} for slug in wanted}
    released, problems = [], []
    for slug, cards in built.items():
        for oid, rows in cards.items():
            units = [p for p, qty in rows for _ in range(qty)]
            for printing in units:
                free.setdefault(oid, Counter())[copy_key(printing)] -= 1
                shown.setdefault((oid, copy_key(printing)), printing)
            for printing in units[wanted.get(slug, {}).get(oid, 0):]:
                released.append({"oid": oid, "printing": printing, "from": slug, "to": None})
    for slug in sorted(wanted, key=lambda s: policies[s] == "both"):  # the restricted deck chooses first
        languages = ac.language_order(policies[slug])
        for oid, qty in wanted[slug].items():
            have = sum(q for _, q in built.get(slug, {}).get(oid, []))
            for _ in range(qty - have):
                options = [(shown[(oid, k)], None) for k, n in free.get(oid, {}).items() if n > 0]
                options += [(r["printing"], r) for r in released if r["oid"] == oid and r["to"] is None and r["from"] != slug]
                options = [o for o in options if o[0]["language"] in languages]
                if not options:
                    problems.append((slug, oid))
                    continue
                printing, moved = min(options, key=lambda o: (languages.index(o[0]["language"]), o[1] is not None,
                                                              ac.pick_order(o[0], languages)))
                if moved is None:
                    free[oid][copy_key(printing)] -= 1
                else:
                    moved["to"] = slug
                moves[slug]["in"].append((oid, printing, moved["from"] if moved else None))
    for r in released:
        moves[r["from"]]["out"].append((r["oid"], r["printing"], r["to"]))
    return moves, problems


def describe(name, printing):
    """The row cells that identify one copy: names, group and color (the owner does not want the edition)."""
    card, lang = dc.card_facts(name, printing)
    spanish = ""
    if printing["language"] == "es":
        spanish = card.get("printed_name") if lang == "es" else None
        if not spanish:
            other = dc.spanish_name(name)
            spanish = other[0] if other else "(sin nombre en español en Scryfall)"
    return {"name": name, "spanish": spanish, "group": group(printing["set"], printing["language"]),
            "color": color_label(card)}


def table(rows, last):
    """Markdown rows sorted the way he searches: group, then color, then name; equal copies are counted together."""
    count = Counter(tuple(r.items()) for r in rows)
    lines = [f"| Carta | Nombre en español | {last} | Grupo | Color |", "|---|---|---|---|---|"]
    for key, qty in sorted(count.items(), key=lambda kv: (dict(kv[0])["group"], dict(kv[0])["color"], dict(kv[0])["name"])):
        r = dict(key)
        lines.append(f"| {f'{qty} ' if qty > 1 else ''}{r['name']} | {r['spanish'] or '-'} | {r['place']} | {r['group']} | "
                     f"{r['color']} |")
    return lines


def main():
    dc.CACHE.mkdir(parents=True, exist_ok=True)
    drafts = Path(sys.argv[1]) if len(sys.argv) > 1 else DRAFTS
    config = json.loads(ac.CONFIG_PATH.read_text(encoding="utf-8"))
    assignment = json.loads((Path(sys.argv[2]) if len(sys.argv) > 2 else ac.OUT_JSON).read_text(encoding="utf-8"))["decks"]
    inventory = json.loads(ac.INVENTORY_PATH.read_text(encoding="utf-8"))
    index = la.build_index(list(la.iter_cards(la.latest_bulk())))
    title = {d["slug"]: d["name"].split(",")[0] for d in config["decks"]}
    policies = {d["slug"]: d["languages"] for d in config["decks"]}
    supply = {c["oracle_id"]: [(p, int(p["quantity"])) for p in c["printings"]] for c in inventory["cards"]}
    names, built, wanted = {}, {}, {}
    for slug in title:
        built[slug] = {}
        for card in assignment[slug]["cards"]:
            names[card["oracle_id"]] = card["name"]
            built[slug][card["oracle_id"]] = [(p, p["qty"]) for p in card["picks"]]
        commanders, entries, bad = la.parse_decklist((drafts / f"{slug}.txt").read_text(encoding="utf-8-sig"))
        if bad:
            sys.exit(f"{slug}: unparsed lines {bad[:3]}")
        wanted[slug] = Counter()
        for entry in entries:
            card = index[la.normalize(entry["name"])]
            names[card["oracle_id"]] = card["name"]
            wanted[slug][card["oracle_id"]] += entry["qty"]
        for card in assignment[slug]["cards"]:  # the commander never changes in an iteration (a proxy has no copy to move)
            if card["name"] in {c["name"] for c in commanders}:
                wanted[slug][card["oracle_id"]] = sum(p["qty"] for p in card["picks"])
    moves, problems = plan(built, wanted, supply, policies)
    total, done = sum(len(m["in"]) + len(m["out"]) for m in moves.values()), 0
    lines = [f"# Hoja de cambios ({date.today().isoformat()})", "",
             "Cada fila es una carta física. \"Grupo\" es la sub-colección y \"Color\" la sección dentro de ella."]
    for slug, move in moves.items():
        rows = {"in": [], "out": []}
        for side in ("in", "out"):
            for oid, printing, other in move[side]:
                row = describe(names[oid], printing)
                if side == "in":
                    row["place"] = f"mazo {title[other]}" if other else "colección"
                else:
                    row["place"] = f"mazo {title[other]}" if other else "guardar en la colección"
                rows[side].append(row)
                done += 1
                if done % 10 == 0 or done == total:
                    print(f"{done}/{total} copies ({100 * done // total} %)", flush=True)
        lines += ["", f"## {title[slug]}", "", f"**Entran ({len(rows['in'])})**", ""] + table(rows["in"], "Viene de")
        lines += ["", f"**Salen ({len(rows['out'])})**", ""] + table(rows["out"], "Va a")
    for slug, oid in problems:
        print(f"PROBLEM: {slug}: no copy left of {names[oid]}")
        lines.append(f"\nPROBLEMA: {title[slug]}: no queda copia de {names[oid]}")
    report = ac.REPORTS_DIR / f"change-sheet-{date.today().isoformat()}.md"
    report.write_text("\n".join(lines) + "\n", encoding="utf-8")
    print(f"wrote {report.relative_to(ROOT)}")
    return 1 if problems else 0


if __name__ == "__main__":
    sys.stdout.reconfigure(encoding="utf-8")
    sys.exit(main())
