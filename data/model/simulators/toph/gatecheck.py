"""Strategy gate of a list: writes a plan file from today's plan with the cards changed, and counts every floor (the final word is scripts/plan_density.py on that file)."""
import copy, subprocess
from screen import *
PLAN = json.load(open(P("decks/phase2/toph-the-first-metalbender.plan.json"), encoding="utf-8"))
RES = PJ
FLOOR = {"ramp": 20, "draw": 10, "removal": 6, "wipe": 1, "protection": 3}
FMIN = {"land_entries": 12, "landfall_payoffs": 10, "through_wide_board": 10, "through_big_creatures": 10, "earthbend_and_counters": 10, "artifact_lands": 10}
def text(c): return (ORA.get(c) or {}).get("oracle_text") or ""
# read by hand, by the standard of today's plan (Rampaging Baloths counts for big and wide boards): the same in plan.py
NEWF = {"Moraug, Fury of Akoum": ["landfall_payoffs", "through_wide_board"], "Omnath, Locus of Rage": ["landfall_payoffs", "through_wide_board", "through_big_creatures"], "Titania, Protector of Argoth": ["land_entries", "through_big_creatures"], "Explore": ["land_entries"], "Garruk's Uprising": ["through_wide_board"], "Hunter's Bow": ["through_big_creatures", "artifact_lands"], "Everflowing Chalice": ["artifact_lands"], "Nutrient Block": ["artifact_lands"], "Cabaretti Courtyard": ["land_entries"], "Toph, the Blind Bandit": ["earthbend_and_counters", "through_big_creatures"]}
def funcs(c):
    if c in NEWF: return set(NEWF[c])
    """plan functions of a card that is not in today's plan, from its type and Oracle text"""
    f = set(); fn = FN.get(c, set()); t = TYPES.get(c, ""); x = text(c)
    if "land_entries" in fn or ("ramp" in fn and "onto the battlefield" in x): f.add("land_entries")
    if "Artifact" in t and "Land" not in t: f.add("artifact_lands")
    if "Landfall" in x or "Forest you control enters" in x: f.add("landfall_payoffs")
    if "through_wide_board" in fn or "wipe" in fn or "each opponent" in x and "damage" in x: f.add("through_wide_board")
    if "removal" in fn and "creature" in x and not re.search(r"deals? [1-5] damage", x) or "wipe" in fn or "through_big_creatures" in fn: f.add("through_big_creatures")
    if fn & {"earthbend", "counters"}: f.add("earthbend_and_counters")
    return f
def tags(c):
    if c in PLAN["tags"]:
        t = PLAN["tags"][c]; return [t] if isinstance(t, str) else list(t)
    fn = FN.get(c, set()); o = [k for k in ("ramp", "wipe", "removal", "protection", "draw", "tutor") if k in fn]
    if is_land(c): return ["land"]
    if fn & {"payoff", "win_line"}: o.append("payoff")
    if fn & {"engine", "earthbend", "counters"} and "payoff" not in o: o.append("engine")
    return o[:2] or ["backup"]
def counts(deck):
    b = {k: 0 for k in FLOOR}; f = {k: 0 for k in FMIN}
    for c in deck:
        for t in tags(c):
            if t in b: b[t] += 1
    for k in FMIN:
        inn = [c for c in dict.fromkeys(deck) if (c in PLAN["functions"][k]["cards"]) or (c not in PLAN["tags"] and c in TYPES and k in funcs(c) and not (is_land(c) and k != "land_entries"))]
        n = len(inn) + (COMMANDER in PLAN["functions"][k]["cards"]) + sum(1 for t, w in PLAN["tutors"].items() if t in deck and k in w and t not in inn)
        f[k] = n
    l = sum(1 for c in deck if is_land(c)); return l, b, f
# Answers by what they can hit (c creature, a artifact, e enchantment) and whether they work at instant speed (i), read by hand from Oracle: the constrained list (TOPH_KEEP=1) never has fewer than today's in any column
ANS = {"Justice Strike": "ci", "Annie Joins Up": "c", "Swords to Plowshares": "ci", "Stroke of Midnight": "caei", "Fateful Absence": "ci", "Beast Within": "caei", "Haywire Mite": "aei", "Origin of Metalbending": "aei", "Collective Resistance": "aei", "Chaos Warp": "caei",
 "Banefire": "c", "Comet Storm": "ci", "Aang's Iceberg": "caei", "Abrade": "cai", "Allies at Last": "ci", "Bumi Bash": "c", "Close Encounter": "ci", "Dispatch": "ci", "Earth Kingdom Jailer": "cae", "Exorcise": "cae", "Hardlight Containment": "c", "Hunter's Bow": "c", "Insidious Fungus": "aei",
 "Master's Rebuke": "ci", "Rocky Rebuke": "ci", "Return to Nature": "aei", "Sandbenders' Storm": "ci", "Trapped in the Screen": "cae", "Barrels of Blasting Jelly": "ci", "Meteor Sword": "cae", "Lightning Axe": "ci", "Path to Exile": "ci", "Inscription of Abundance": "ci", "Angel of the Ruins": "ae",
 "Curious Farm Animals": "aei", "Drill Too Deep": "ai", "Lava Coil": "c", "Lightning Strike": "ci"}
def answers(deck):
    A = [ANS[c] for c in deck if c in ANS]; n = lambda *k: sum(all(q in a for q in k) for a in A)
    return {"removal": len(A), "instant": n("i"), "creature": n("c"), "artifact": n("a"), "enchantment": n("e"), "instant creature": n("c", "i"), "instant artifact": n("a", "i"), "instant enchantment": n("e", "i"), "wipe": sum("wipe" in tags(c) for c in deck)}
KEEP = answers(read(CUR)) if os.environ.get("TOPH_KEEP") else {}
def ok(deck):
    l, b, f = counts(deck); bad = []
    if KEEP:
        w = answers(deck); bad += ["%s answers %d (today %d)" % (k, w[k], v) for k, v in KEEP.items() if w[k] < v]
    if not 38 <= l <= 40: bad.append("lands %d (band 38-40)" % l)
    bad += ["%s %d (floor %d)" % (k, b[k], v) for k, v in FLOOR.items() if b[k] < v] + ["%s %d (minimum %d)" % (k, f[k], v) for k, v in FMIN.items() if f[k] < v]
    gc = [c for c in deck if PJ.get(c, {}).get("game_changer")]
    if len(gc) > 6: bad.append("%d Game Changers" % len(gc))
    return bad
if __name__ == "__main__":
    for k in ("cur",) + tuple(HIST) + ("ideal",):
        d = read({**HIST, "cur": CUR, "ideal": IDEAL}[k]); print(k, counts(d), ok(d))
