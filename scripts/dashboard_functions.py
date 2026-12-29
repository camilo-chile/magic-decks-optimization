"""What the expert asks of each deck against what it has: writes data/model/dashboard/needs.json for the dashboard.

The numbers of the expert come from the archetype profiles of the commander-deckbuilding skill (archetypes.json), resolved for each
deck exactly as the consistency gate does (scripts/plan_density.py); the counts come from the same gate over the final lists.
Creatures use the band of the profile and the average of real decks on EDHREC. A card counts in every function it serves.
The notes on why a deck stays under a number, and the graveyard answers, are hand-written: data/model/dashboard/needs-notes.json.

Run: python scripts/dashboard_functions.py
"""
import gzip
import json
import sys
from datetime import datetime

import layer_a as la
import plan_density as pd

LISTS = la.ROOT / "decks" / "phase2"
OUT = la.ROOT / "data" / "model" / "dashboard"
EDHREC = la.ROOT / "data" / "cache" / "edhrec"
DECKS = {"Azula": ("fire-lord-azula", "fire-lord-azula"), "Ezio": ("ezio-auditore-da-firenze", "ezio-auditore-da-firenze"),
         "Toph": ("toph-the-first-metalbender", "toph-the-first-metalbender"), "Kilo": ("spanish-deck", "kilo-apogee-mind")}
GRAVEYARD_MIN = 1  # SKILL.md: graveyard hate at least 1
LABELS = {
    "lands": ("Tierras", "Lands"), "creatures": ("Criaturas", "Creatures"), "ramp": ("Ramp (maná extra)", "Ramp"),
    "draw": ("Robo de cartas", "Card draw"), "removal": ("Remoción", "Removal"), "wipe": ("Limpiezas de mesa", "Board wipes"),
    "protection": ("Protección", "Protection"), "graveyard_hate": ("Remoción de cementerios", "Graveyard hate"),
    "tutor": ("Tutores", "Tutors"),
    "attackers": ("Atacantes", "Attackers"), "haste": ("Prisa", "Haste"), "team_evasion": ("Evasión para el equipo", "Team evasion"),
    "evasion": ("Evasión", "Evasion"), "defense_while_tapped": ("Defensa con los atacantes girados", "Defense while tapped"),
    "combat_draw": ("Robo al hacer daño", "Draw from combat"), "wipe_insurance": ("Rehacerse tras una limpieza", "Recovery after a wipe"),
    "through_wide_board": ("Pasar una mesa con muchas criaturas", "Ways past a wide board"),
    "through_big_creatures": ("Pasar criaturas grandes", "Ways past big creatures"),
    "condition_enablers": ("Cartas que activan freerunning y ataques", "Enablers of the plan's condition"),
    "payment_enablers": ("Maná para el pago de Ezio", "Mana for Ezio's payment"), "team_finishers": ("Remates", "Finishers"),
    "spell_density": ("Hechizos para copiar", "Spells to copy"), "spell_payoffs": ("Premios por lanzar hechizos", "Spell payoffs"),
    "cost_reducers": ("Reductores de costo", "Cost reducers"), "window_mana": ("Maná durante el ataque", "Mana during the attack"),
    "land_entries": ("Tierras que entran de más", "Extra land entries"), "extra_land_drops": ("Bajadas de tierra extra", "Extra land drops"),
    "land_recursion": ("Tierras desde el cementerio", "Lands from the graveyard"), "landfall_payoffs": ("Premios por bajar tierras", "Landfall payoffs"),
    "mana_sinks": ("En qué gastar el maná sobrante", "Mana sinks"), "earthbend_and_counters": ("Earthbend y contadores", "Earthbend and counters"),
    "artifact_lands": ("Artefactos que Toph vuelve tierras", "Artifacts that Toph makes lands"),
    "counter_sources": ("Fuentes de contadores", "Counter sources"), "counter_payoffs": ("Premios por contadores", "Counter payoffs"),
    "counter_doublers": ("Multiplicadores de contadores", "Counter multipliers"), "kilo_tap_outlets": ("Formas de girar a Kilo", "Ways to tap Kilo"),
    "artifact_density": ("Artefactos", "Artifacts"), "artifact_payoffs": ("Premios por artefactos", "Artifact payoffs"), "closers": ("Remates", "Finishers")}


def log(text):
    print(f"[{datetime.now():%H:%M:%S}] {text}", flush=True)


def overlap(bands):
    """The common part of the bands, or the first band when they do not meet in a range."""
    low, high = max(b[0] for b in bands), min(b[1] for b in bands)
    return (low, high) if low < high else tuple(bands[0])


def expert_numbers(archetypes, meta, plan):
    """{function: (min, target)} for one deck: the minimum as the gate resolves it, the target the higher of the two profiles."""
    role = plan.get("secondary_role") or "plan"
    names = [plan["archetype"]] + ([plan["secondary"]] if plan.get("secondary") else [])
    profile = pd.resolve_profile(archetypes, plan["archetype"], plan.get("secondary"), role)
    sources = [archetypes[n] for n in names]
    numbers = {tag: (profile["base"][tag], max(a["base"][tag]["target"] for a in sources)) for tag in pd.BASE_TAGS}
    dependence = meta["commander_dependence"].get(plan.get("commander_dependence"))
    if dependence:
        numbers["protection"] = (dependence["min"], dependence["target"])
    if (plan.get("commander_mv") or 0) >= 4:  # the gate asks for two more ramp pieces then, unless the profile is built on ramp
        low, high = numbers["ramp"]
        numbers["ramp"] = (low + 2, high + 2) if low < 18 else (low, high)
    for fn, spec in profile["functions"].items():
        numbers[fn] = (spec["min"], max([a["functions"][fn]["target"] for a in sources if fn in a["functions"]] + [spec["min"]]))
    plans = sources if role == "plan" else sources[:1]
    numbers["creatures"] = overlap([a["curve"]["creature_count"] for a in plans])
    return numbers, profile


def load_types():
    """{normalized card name: type line} from the Scryfall bulk file."""
    types = {}
    with gzip.open(la.latest_bulk(), "rt", encoding="utf-8") as lines:
        for line in lines:
            line = line.strip().rstrip(",")
            if not line.startswith("{"):
                continue
            card = json.loads(line)
            if card.get("layout") in ("token", "art_series", "double_faced_token", "emblem"):
                continue
            for name in {card["name"], card["name"].split(" // ")[0]}:
                types.setdefault(la.normalize(name), card.get("type_line") or "")
    return types


def deck_rows(deck, slug, edhrec, archetypes, meta, types, hand):
    plan_path = LISTS / f"{slug}.plan.json"
    plan = json.loads(plan_path.read_text(encoding="utf-8"))
    cards, shown, commanders, library = pd.read_list(plan_path.with_name(slug + ".txt"))
    result = pd.check(cards, shown, commanders, library, plan)
    if result["fail"]:
        raise SystemExit(f"{deck}: the consistency gate fails: {result['fail']}")
    numbers, profile = expert_numbers(archetypes, meta, plan)
    asked = {w.split(" ")[2]: int(w.rsplit(" ", 3)[1]) for w in result["warn"] if w.startswith("base:") and "asks for" in w and "lands" not in w and w.endswith("or more")}
    for tag, value in asked.items():  # the gate's own warnings must agree with the numbers shown
        if value != numbers[tag][0]:
            raise SystemExit(f"{deck}: {tag} minimum {numbers[tag][0]} here, {value} in the gate")
    printed = {r["name_en"]: r["name"] for r in json.loads((OUT / f"cards-{deck.lower()}.json").read_text(encoding="utf-8"))["rows"]}
    mine = {pd.front(name): name for name in shown.values()}

    def names(listed):
        full = sorted({mine.get(pd.front(n), n) for n in listed})
        return "; ".join(printed.get(n, n) for n in full)

    tagged = {tag: [n for n, t in plan["tags"].items() if tag in (t if isinstance(t, list) else [t])] for tag in pd.BASE_TAGS}
    creatures = [shown[k] for k in cards if k not in commanders and "Creature" in types[la.normalize(shown[k])].split("//")[0]]
    average = json.loads((EDHREC / f"{edhrec}.json").read_text(encoding="utf-8"))["creature"]
    hate = hand["graveyard_hate"][deck]
    missing = [n for n in hate if n not in shown.values()]
    if missing:
        raise SystemExit(f"{deck}: graveyard answers that are not in the list: {missing}")
    rows = [("lands", result["tags"]["land"], *profile["land_band"], "", ""),
            ("creatures", len(creatures), *numbers["creatures"], average, names(creatures))]
    rows += [(tag, result["base_counts"][tag], *numbers[tag], "", names(tagged[tag])) for tag in ("ramp", "draw", "removal", "wipe", "protection")]
    rows += [("graveyard_hate", len(hate), GRAVEYARD_MIN, "", "", names(hate)), ("tutor", len(plan["tutors"]), "", "", "", names(plan["tutors"]))]
    for fn, info in result["functions"].items():
        # `required` already holds the lower number when the commander itself is the payoff; a function of this plan alone has no target
        low, high = numbers.get(fn, (info["required"], ""))
        low, high = (info["required"], 8) if info["required"] < low else (low, high)
        rows.append((fn, info["pieces"], low, high, "", names(pd.as_function(plan["functions"][fn])["cards"])))
    for fn, info in result["support"].items():
        low, high = numbers.get(fn, (info["min"], ""))
        rows.append((fn, info["pieces"], low, high, "", names(pd.as_function(plan["support"][fn])["cards"])))
    notes, used, out = hand["notes"].get(deck, {}), set(), []
    for order, (fn, have, low, high, avg, listed) in enumerate(rows):
        state = "none" if low == "" else "under" if have < low else "over" if high != "" and have > high else "ok"
        if state == "under":
            if fn not in notes:
                raise SystemExit(f"{deck}: {fn} is under the number ({have} of {low}) and has no note")
            used.add(fn)
        note = notes.get(fn, {}) if state == "under" else {}
        out.append({"id": f"{deck.lower()}-{fn}", "deck": deck, "order": order, "part": "base" if order < 9 else "plan", "function": fn,
                    "name_es": LABELS[fn][0], "name_en": LABELS[fn][1], "have": have, "low": low, "high": high, "average": avg,
                    "state": state, "note_es": note.get("es", ""), "note_en": note.get("en", ""), "cards": listed})
    stale = set(notes) - used
    if stale:
        raise SystemExit(f"{deck}: notes for functions that are not short: {sorted(stale)}")
    return out


def main():
    archetypes, meta = pd.load_archetypes()
    hand = json.loads((OUT / "needs-notes.json").read_text(encoding="utf-8"))
    log("reading the card types")
    types, rows = load_types(), []
    for i, (deck, (slug, edhrec)) in enumerate(DECKS.items(), 1):
        mine = deck_rows(deck, slug, edhrec, archetypes, meta, types, hand)
        rows += mine
        short = [f"{r['function']} {r['have']}/{r['low']}" for r in mine if r["state"] == "under"]
        log(f"{i}/{len(DECKS)} {deck}: {len(mine)} functions, under the number: {', '.join(short) or 'none'}")
    (OUT / "needs.json").write_text(json.dumps({"rows": rows}, ensure_ascii=False, indent=1) + "\n", encoding="utf-8")
    log(f"needs.json: {len(rows)} rows")


if __name__ == "__main__":
    sys.stdout.reconfigure(encoding="utf-8")
    main()
