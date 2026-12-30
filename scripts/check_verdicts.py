#!/usr/bin/env python3
"""The verdict rule of the deck optimizer (owner, 2026-12-25): no card stays out of a deck without a written reason.

Every owned card in a deck's colors gets a verdict: IN (the job it does and what the deck loses without it) or OUT (the job
it would do, the cards of the list that already do it, and why the deck gains nothing with one more). This script refuses a build whose verdicts are missing, vague or
false. No network. With the "Run Python File" button (no arguments) it checks every deck that has a verdict file.

  python scripts/check_verdicts.py blind <slug>      write the blind pool (no holders, no trace of today's deck)
  python scripts/check_verdicts.py triage <slug>     check the first pass (Sonnet) over that pool
  python scripts/check_verdicts.py fill <slug>       add the OUT verdicts of the "no" cards from the triage and the floors
  python scripts/check_verdicts.py check <slug>      the gate: every card, every reason, every claim
  python scripts/check_verdicts.py evidence <slug>   only the proof: every serious card measured inside the whole deck
  python scripts/check_verdicts.py reasons <slug>    only the four-point reason of every serious card left out
  python scripts/check_verdicts.py combos <slug>     every combo piece must also help alone (owner, 2026-12-28)
  python scripts/check_verdicts.py conflicts         copies wanted by more decks than there are, and idle serious cards

Files (formats in docs/proposals/iteration-3.5-brief-20261225.md): data/model/phase2/iter35/blind-<slug>.json and
triage-<slug>.json; decks/phase2/iter35/<slug>.txt and <slug>.verdicts.json. `check` writes
decks/phase2/iter35/<slug>.verdicts.md, the table the owner reads. The proof (owner, 2026-12-26: a written reason is not enough,
it has to be true) is decks/phase2/optimal/<slug>.measure.json, with the rule fixed beforehand in
docs/proposals/optimality-round-brief-20261226.md; `check` includes it, so no list is final without it.
"X is out because Y is better" is not a reason, both could play (owner, 2026-12-27): decks/phase2/optimal/<slug>.reasons.json
gives, for each card left out, {job, doers: the cards of the list that do it, needed: how many the plan needs, needed_from: the density
sweep that shows it, fit: what the DECK gains or loses with one more card of this job, seat_test: the block measured when the list has
fewer than needed}; the card that would leave for it and the cost come from the measurement row.
"""
import json
import re
import sys
from collections import Counter, defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import layer_a as la  # noqa: E402
from assign_copies import is_basic  # noqa: E402

ROOT = la.ROOT
MODEL = ROOT / "data" / "model" / "phase2"
DECKS = ROOT / "decks" / "phase2"
MANDATORY = DECKS / "mandatory-verdicts.json"
HISTORY_NAME = {"toph-the-first-metalbender": "toph", "fire-lord-azula": "azula", "ezio-auditore-da-firenze": "ezio",
                "spanish-deck": "kilo"}
SLUGS = ("fire-lord-azula", "ezio-auditore-da-firenze", "toph-the-first-metalbender", "spanish-deck")
BASE_FUNCTIONS = {"ramp", "draw", "removal", "wipe", "counterspell", "protection", "tutor", "land", "win_line", "engine",
                  "payoff", "recursion", "evasion", "haste", "graveyard_hate", "combat_trick", "creature_body", "lifegain",
                  "tax_defense", "other"}
SERIOUS_INCLUSION = 0.25  # an EDHREC inclusion this high always deserves a full comparison (judgment)
MIN_WHY = {"in": 40, "serious": 70, "no": 25, "for_it": 25, "change": 40, "floor": 30}
MIN_GAIN, MAX_POD_LOSS, MAX_UNSEEN, MIN_PILOTS = 0.50, 0.30, 0.50, 9  # points of W; the brief, sections 3, 6 and 10
MAX_SAME_REASON = 4  # the same sentence for more cards than this is boilerplate, not a verdict
VAGUE = re.compile(r"\bno (more )?(room|slots?|space)\b|not enough (room|slots?|space)|no hay (cupo|espacio)|"
                   r"(low|lower|less) (edhrec )?(synergy|inclusion|popularity)|not popular|better options|"
                   r"does ?n[o']t fit( the (deck|plan))?\s*[.;]?$|(already )?enough (of these|already)", re.I)
COPY_CLAIM = re.compile(r"\bno (free |spare )?cop(y|ies)\b|\b(only|last|single|sole) cop(y|ies)\b|\b(an)?other decks?\b|"
                        r"\b(held|taken|used|needed) by (azula|ezio|toph|kilo)\b|"
                        r"\b(goes|belongs|reserved|left) (to|in|for) (azula|ezio|toph|kilo)\b", re.I)


def key(name):
    """Comparable name: normalized front face, so "A // B" and "A" are the same card."""
    return la.normalize(name.split(" // ")[0])


def read_json(path):
    return json.loads(Path(path).read_text(encoding="utf-8"))


def write_json(path, data):
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(json.dumps(data, indent=1, ensure_ascii=False) + "\n", encoding="utf-8")


def read_list(path):
    """(commander keys, {key: quantity} of the main deck) of a decklist."""
    commanders, main, bad = la.parse_decklist(Path(path).read_text(encoding="utf-8-sig"))
    if bad:
        raise ValueError(f"unparsed lines in {path}: {bad[:3]}")
    count = Counter()
    for entry in main:
        count[key(entry["name"])] += int(entry["qty"])
    return {key(e["name"]) for e in commanders}, dict(count)


def mandatory_for(slug, listed):
    """The owner's cards that need a full verdict in this deck: all of them, except those he asked about for other decks only
    (`only_in`: {card: [slugs]}); there the written reason of the first pass is enough."""
    only = {key(n): slugs for n, slugs in listed.get("only_in", {}).items()}
    return {key(n) for n in listed["cards"] if slug in only.get(key(n), (slug,))}


def forced_serious(card, mandatory):
    """Why this pool card must get a full comparison whatever the first pass thinks, or None."""
    if key(card["name"]) in mandatory:
        return "on the owner's mandatory list"
    if card.get("game_changer"):
        return "a Game Changer"
    if (card.get("edhrec") or {}).get("inclusion", 0) >= SERIOUS_INCLUSION:
        return f"EDHREC inclusion {card['edhrec']['inclusion']:.0%}"
    return None


def blind_pool(pool, mandatory):
    """The pool without holders, printings or any trace of the decks as built today."""
    cards = []
    for c in pool["cards"]:
        row = {"name": c["name"], "type": c["type"], "mana_cost": c["mana_cost"], "cmc": c["cmc"], "text": c["oracle_text"],
               "copies": c["copies"]}
        if c.get("basic"):
            row["basic"] = True
        if c.get("game_changer"):
            row["game_changer"] = True
        if c.get("edhrec"):
            row["edhrec"] = {k: round(c["edhrec"][k], 3) for k in ("synergy", "inclusion") if c["edhrec"].get(k) is not None}
        why = forced_serious(c, mandatory)
        if why:
            row["must_be_serious"] = why
        cards.append(row)
    return {"slug": pool["slug"], "commander": pool["commander"], "language_policy": pool["language_policy"],
            "color_identity": pool["color_identity"], "cards": cards}


def text_problems(label, text, kind):
    """Problems of one written reason: missing, too short, or a phrase that says nothing."""
    text = (text or "").strip()
    if len(text) < MIN_WHY[kind]:
        return [f"{label}: the reason is too short ({len(text)} characters, at least {MIN_WHY[kind]})"]
    hit = VAGUE.search(text)
    return [f'{label}: "{hit.group(0)}" is not a reason; say what the deck gains or loses with it'] if hit else []


def repeated(rows):
    """Reasons reused word for word (the card's own name aside) for more than MAX_SAME_REASON cards."""
    seen = defaultdict(list)
    for name, text in rows:
        seen[re.sub(r"\W+", " ", (text or "").casefold().replace(name.casefold(), "")).strip()].append(name)
    return [f"the same reason is pasted on {len(names)} cards ({', '.join(names[:4])}...): \"{text[:60]}\""
            for text, names in seen.items() if text and len(names) > MAX_SAME_REASON]


def function_problems(label, functions, allowed):
    if not functions or not isinstance(functions, list):
        return [f"{label}: no functions"]
    unknown = [f for f in functions if f not in allowed]
    return [f"{label}: unknown functions {unknown}"] if unknown else []


def check_triage(pool, triage, mandatory):
    """Problems of the first pass: every non-basic pool card once, forced cards serious, a concrete reason each."""
    problems, rows = [], triage.get("cards", {})
    allowed = BASE_FUNCTIONS | set(triage.get("plan_functions", {}))
    by_key = {key(c["name"]): c for c in pool["cards"] if not c.get("basic") and key(c["name"]) != key(pool["commander"])}
    given = {key(n): (n, r) for n, r in rows.items()}
    problems += [f"{by_key[k]['name']}: no row" for k in by_key if k not in given]
    problems += [f"{n}: not a card of the pool" for k, (n, _) in given.items() if k not in by_key]
    for k, (name, row) in given.items():
        if k not in by_key:
            continue
        if row.get("class") not in ("serious", "no"):
            problems.append(f"{name}: class must be serious or no")
        forced = forced_serious(by_key[k], mandatory)
        if forced and row.get("class") != "serious":
            problems.append(f"{name}: must be serious ({forced})")
        problems += function_problems(name, row.get("functions"), allowed)
        problems += text_problems(name, row.get("why"), "no")
    problems += repeated([(n, r.get("why")) for n, r in rows.items() if r.get("class") == "no"])
    return problems


def fill(pool, triage, verdicts):
    """Add an OUT verdict for every card the builder did not write: the triage reason plus the floor of its function."""
    written = {key(n) for n in list(verdicts.get("in", {})) + list(verdicts.get("out", {}))}
    floors, missing, added = verdicts.get("floors", {}), set(), 0
    for name, row in triage["cards"].items():
        if key(name) in written:
            continue
        if row["class"] == "serious":
            missing.add(f"{name}: serious in the first pass, the builder must write its verdict")
            continue
        function = next((f for f in row["functions"] if f in floors), None)
        if function is None:
            missing.add(f"{name}: no floor for any of its functions {row['functions']}")
            continue
        better = floors[function].get("card")
        verdicts.setdefault("out", {})[name] = {"class": "no", "functions": row["functions"], "compared_as": function,
                                                "better": [better] if better else [], "why": row["why"]}
        added += 1
    return added, sorted(missing)


def check_verdicts(pool, verdicts, deck, current, mandatory, other_lists=None):
    """Every problem of one build. `deck` and `current` are read_list() results, `other_lists` {slug: {key: quantity}}."""
    problems = []
    commanders, main = deck
    allowed = BASE_FUNCTIONS | set(verdicts.get("plan_functions", {}))
    by_key = {key(c["name"]): c for c in pool["cards"]}
    shown = {k: c["name"] for k, c in by_key.items()}
    for k, qty in main.items():
        if k not in by_key:
            problems.append(f"{k}: in the list but not in the pool")
        elif qty > by_key[k]["copies"]:
            problems.append(f"{shown[k]}: the list plays {qty}, the owner has {by_key[k]['copies']}")
    size = sum(main.values()) + len(commanders)
    if size != 100:
        problems.append(f"the list has {size} cards, not 100")
    ins = {key(n): (n, v) for n, v in verdicts.get("in", {}).items()}
    outs = {key(n): (n, v) for n, v in verdicts.get("out", {}).items()}
    spells = {k for k in main if not is_basic(k)}
    problems += [f"{shown.get(k, k)}: in the list without an IN verdict" for k in sorted(spells - set(ins))]
    problems += [f"{ins[k][0]}: IN verdict but not in the list" for k in sorted(set(ins) - spells)]
    pool_out = {k for k, c in by_key.items() if not c.get("basic") and k not in main and k not in commanders}
    problems += [f"{shown[k]}: left out with no verdict" for k in sorted(pool_out - set(outs))]
    problems += [f"{outs[k][0]}: OUT verdict but it is in the list or not in the pool" for k in sorted(set(outs) - pool_out)]

    in_functions = {k: set(v.get("functions") or []) for k, (_, v) in ins.items() if k in spells}
    serious = {k: set(v.get("functions") or []) for k, (_, v) in outs.items() if v.get("class") == "serious" and k in pool_out}
    for k, (name, v) in ins.items():
        problems += function_problems(name, v.get("functions"), allowed)
        problems += text_problems(name, v.get("why"), "in")
        if card_against_card(v.get("why") or "", [shown[o] for o in serious]):
            problems.append(f"{name}: the reason is card against card; say what the DECK loses without it")
    current_cards = {k for k in current[1] if not is_basic(k)}
    for k, (name, v) in outs.items():
        if k not in pool_out:
            continue
        problems += function_problems(name, v.get("functions"), allowed)
        full = v.get("class") == "serious"
        forced = forced_serious(by_key[k], mandatory) or ("in the deck as built today" if k in current_cards else None)
        if forced and not full:
            problems.append(f"{name}: needs a serious verdict ({forced})")
        problems += text_problems(name, v.get("why"), "serious" if full else "no")
        better = v.get("better") or []
        floor = verdicts.get("floors", {}).get(v.get("compared_as"), {})
        if not better and (full or floor.get("card") or not floor):
            problems.append(f"{name}: names no card of the list that does this job")
        for b in better:
            if key(b) not in in_functions:
                problems.append(f"{name}: {b} is not in the list")
            elif not in_functions[key(b)] & set(v.get("functions") or []):
                problems.append(f"{name}: {b} does not share its function")
        if full:
            problems += [f"{name}: strongest case for it: {p.split(': ', 1)[1]}" for p in
                         text_problems(name, v.get("for_it"), "for_it")]
            if card_against_card(v.get("why") or "", list(main)):
                problems.append(f"{name}: the reason is card against card; say why the DECK gains nothing with one more of this job")
        if COPY_CLAIM.search(v.get("why") or ""):
            problems += copy_problems(name, k, v, by_key[k], other_lists)
    for function, floor in verdicts.get("floors", {}).items():
        if function not in allowed:
            problems.append(f"floor {function}: unknown function")
        problems += text_problems(f"floor {function}", floor.get("why"), "floor")
        having = [shown[k] for k, f in in_functions.items() if function in f]
        if floor.get("card"):
            if function not in in_functions.get(key(floor["card"]), set()):
                problems.append(f"floor {function}: {floor['card']} is not in the list with that function")
        elif having:
            problems.append(f"floor {function}: says the deck skips it, but the list has {', '.join(having[:3])}")
    problems += change_problems(verdicts.get("changes", []), spells, current_cards, shown)
    problems += repeated([(n, v.get("why")) for n, v in outs.values()])
    problems += repeated([(n, v.get("why")) for n, v in ins.values()])
    return problems


def serious_left_out(deck, verdicts):
    """{key: name} of every card that needs its proof and its reason outside: the serious cards the draft left out AND the cards the draft
    played that the final list no longer does (they were in no check until 2026-12-27: a card could leave without a reason)."""
    names = [n for n, v in verdicts.get("out", {}).items() if v.get("class") == "serious"] + list(verdicts.get("in", {}))
    return {key(n): n for n in names if key(n) not in deck[1] and key(n) not in deck[0] and not is_basic(key(n))}


RANK = {"in": 2, "close": 1, "out": 0}  # the blind expert's three answers
MIN_REAL = 0.15  # share of real decks that defends a card, the mark of scripts/edhrec_alarm.py


def seat_defence(slug, pool):
    """Who defends a card of the list when the simulator prefers a rival (owner, 2026-12-26: a card leaves only when the simulator, the
    real decks and the blind expert agree; otherwise it stays and he sees the disagreement). Returns f(seat, rival) -> text or None."""
    path = DECKS / "optimal" / f"{slug}.expert.json"
    experts = {key(n): r.get("verdict") for n, r in read_json(path)["cards"].items()} if path.exists() else {}
    real = {key(c["name"]): (c.get("edhrec") or {}).get("inclusion") or 0 for c in pool["cards"]}
    config = read_json(DECKS.parent / "phase2.json")
    proven = {key(n) for n in config.get("proven_cards", {}).get(slug, ())}
    path = paths(slug)["verdicts"]
    rows = read_json(path) if path.exists() else {"in": {}, "out": {}}
    jobs = {key(n): set(r.get("functions") or ()) for side in ("out", "in") for n, r in rows[side].items()}
    count = Counter(f for n in rows["in"] for f in jobs[key(n)])
    least = {f: n for f, n in config.get("answer_minimums", {}).get(slug, {}).items() if count[f] <= n}  # the jobs with no card to spare

    def defence(seat, rival):
        a, b, why = key(seat), key(rival), []
        if a in proven:
            why.append("proven by the owner at the table")
        if real.get(a, 0) >= MIN_REAL:
            why.append(f"{real[a]:.0%} of the real decks play it")
        if RANK.get(experts.get(a), -1) > RANK.get(experts.get(b), 0) or experts.get(a) == "in":
            why.append(f"the blind expert says {experts[a]} for it and {experts.get(b) or 'nothing'} for the rival")
        short = [f for f in least if f in jobs.get(a, ()) and f not in jobs.get(b, ())]
        if short:
            why.append("the plan would fall under its minimum of " + ", ".join(f"{f} ({least[f]})" for f in short))
        return "; ".join(why) or None
    return defence


def evidence_problems(deck, verdicts, measure, declared_blind=(), defence=None, disagreements=None):
    """The proof behind the verdicts: whole deck with the card against whole deck without it (delta_W > 0 favors the card).

    With `defence`, a contested seat that somebody defends is a disagreement (added to the list `disagreements`), not a problem."""
    if not measure:
        return ["no measurement file: the written reasons are not proven"]
    problems = []
    rows = {key(n): (n, r) for n, r in measure.get("cards", {}).items()}
    spells = {k for k in deck[1] if not is_basic(k)}
    blind = {key(n) for n in declared_blind}
    need = {**serious_left_out(deck, verdicts), **{k: k for k in spells}}
    problems += [f"{need[k]}: no measurement" for k in sorted(need) if k not in rows]
    for k, (name, r) in rows.items():
        inside, kind = k in spells, r.get("evidence")
        if r.get("side") != ("in" if inside else "out"):
            problems.append(f"{name}: measured as {r.get('side')}, but it is {'in' if inside else 'out of'} the list")
        if kind in ("gate", "illegal"):
            if inside:
                problems.append(f"{name}: in the list, but its row says {kind}")
            if len(r.get("note") or "") < MIN_WHY["change"]:
                problems.append(f"{name}: the note must name the {kind} rule it breaks")
            continue
        if kind == "declared_blind":
            if k not in blind:
                problems.append(f"{name}: not declared as a blind card before measuring")
            if len(r.get("note") or "") < MIN_WHY["change"]:
                problems.append(f"{name}: a blind card needs its debate in the note")
            continue
        if kind != "measured":
            problems.append(f"{name}: evidence must be measured, declared_blind, gate or illegal")
            continue
        try:
            delta, (low, high), pods = float(r["delta_W"]), map(float, r["ci99"]), [float(v) for v in r["pods"].values()]
        except (KeyError, TypeError, ValueError):
            problems.append(f"{name}: needs delta_W, ci99 and pods")
            continue
        if not low <= delta <= high:
            problems.append(f"{name}: delta_W {delta} is outside its own interval")
        if inside:  # seen from the rival that would take the slot
            delta, low, high, pods = -delta, -high, -low, [-v for v in pods]
        wins = delta >= MIN_GAIN and low > 0 and min(pods, default=0) >= -MAX_POD_LOSS
        seat, rival = (name, str(r.get("slot"))) if inside else (str(r.get("slot")), name)
        why = defence(seat, rival) if wins and defence else None
        if why:
            if disagreements is not None:
                disagreements.append((delta, seat, rival, why))
            continue
        if wins and not r.get("pilots"):
            problems.append(f"{name}: a gain of {delta:.2f} needs the test with the 12 pilots")
        elif wins and int(str(r["pilots"]).split("/")[0]) >= MIN_PILOTS:
            problems.append(f"{name}: {'its rival ' + str(r.get('slot')) if inside else 'it'} beats the list by {delta:.2f}; the list is not final")
        elif low <= 0 and high > MAX_UNSEEN:
            problems.append(f"{name}: measured with too few games, a gain of {high:.2f} is still possible")
    return problems


def copy_problems(name, k, verdict, card, other_lists):
    """A reason that leans on copies is true only when the named decks really use up every copy."""
    holders = verdict.get("held_by") or []
    if not holders:
        return [f"{name}: the reason talks about copies or another deck; judge the card, or name the decks in held_by"]
    using = [s for s in holders if (other_lists or {}).get(s, {}).get(k)]
    if len(using) != len(holders):
        return [f"{name}: held_by {sorted(set(holders) - set(using))} does not play it"]
    return [f"{name}: {card['copies']} copies owned, only {len(using)} used by {using}: a copy is free"] \
        if len(using) < card["copies"] else []


def change_problems(changes, spells, current_cards, shown):
    """Against the deck as built today: every card in and out is paired and argued; on a tie the current card stays."""
    problems = []
    came, left = spells - current_cards, current_cards - spells
    named_in, named_out = Counter(key(c.get("in") or "") for c in changes), Counter(key(c.get("out") or "") for c in changes)
    problems += [f"change: {shown.get(k, k)} comes in and no change explains it" for k in sorted(came) if not named_in[k]]
    problems += [f"change: {shown.get(k, k)} leaves and no change explains it" for k in sorted(left) if not named_out[k]]
    for c in changes:
        label = f"change {c.get('out') or 'a basic land'} -> {c.get('in') or 'a basic land'}"
        if c.get("in") and key(c["in"]) not in came:
            problems.append(f"{label}: {c['in']} is not a new card of the list")
        if c.get("out") and key(c["out"]) not in left:
            problems.append(f"{label}: {c['out']} did not leave the deck")
        if c.get("margin") not in ("clear", "slight"):
            problems.append(f"{label}: margin must be clear or slight; on a tie the current card stays")
        problems += text_problems(label, c.get("why"), "change")
    return problems


def conflicts(pools, lists, verdicts):
    """(cards wanted by more decks than there are copies, serious cards left out of every list with their decks)."""
    owned, spanish, wanted, serious = {}, {}, defaultdict(list), defaultdict(list)
    for slug, pool in pools.items():
        for c in pool["cards"]:
            if not c.get("basic"):
                k = key(c["name"])
                owned[k] = max(owned.get(k, 0), sum(c["by_language"].values()))
                spanish[k] = c["by_language"].get("es", 0)
                if lists.get(slug, {}).get(k):
                    wanted[k].append(slug)
    for slug, v in verdicts.items():
        for name, row in v.get("out", {}).items():
            if row.get("class") == "serious":
                serious[key(name)].append(slug)
    short = {k: (owned[k], s) for k, s in wanted.items()
             if len(s) > owned[k] or ("spanish-deck" in s and spanish.get(k, 0) < 1)}
    return short, {k: s for k, s in serious.items() if not wanted.get(k)}


def markdown(slug, verdicts):
    """The owner's table: changes, the serious cards left out, the cards in, and the rest."""
    lines = [f"# Verdicts: {slug}", "", "## Changes against the deck as built today", "", "| Out | In | Margin | Why |", "|---|---|---|---|"]
    lines += [f"| {c.get('out') or '(basic)'} | {c.get('in') or '(basic)'} | {c['margin']} | {c['why']} |" for c in verdicts.get("changes", [])]
    lines += ["", "## Serious cards left out", "", "| Card | Job | Better in the list | Why | Strongest case for it |", "|---|---|---|---|---|"]
    outs = sorted(verdicts["out"].items())
    lines += [f"| {n} | {', '.join(v['functions'])} | {', '.join(v['better'])} | {v['why']} | {v['for_it']} |"
              for n, v in outs if v["class"] == "serious"]
    lines += ["", "## Cards in", "", "| Card | Job | Why |", "|---|---|---|"]
    lines += [f"| {n} | {', '.join(v['functions'])} | {v['why']} |" for n, v in sorted(verdicts["in"].items())]
    lines += ["", "## The rest of the pool", "", "| Card | Compared as | Better in the list | Why |", "|---|---|---|---|"]
    lines += [f"| {n} | {v['compared_as']} | {', '.join(v['better']) or 'the deck skips this job'} | {v['why']} |"
              for n, v in outs if v["class"] != "serious"]
    return "\n".join(lines) + "\n"


VERSUS = re.compile(r"\b(better|cheaper|stronger|faster|instead|same (job|effect|mana)|for (less|half)|outclass\w*|does (it|this|that) for)\b", re.I)


def card_against_card(text, names):
    """True when a comparison rests on ONE other card and nothing is said about the deck, the plan or the number of pieces."""
    low = la.normalize(text)
    short = {n: re.split(r"[,/]", key(n))[0].strip() for n in names}
    named = {k for k in short.values() if len(k) > 3 and re.search(r"\b" + re.escape(k) + r"\b", low)}
    return bool(VERSUS.search(text)) and len(named) == 1 and not re.search(r"\b(deck|plan|list|pieces|copies|enough|already has|sweep)\b", text, re.I)


def list_names(names, commander=""):
    """{short name: full name} of the cards of a list, as a written reason would call them; "Toph, Hardheaded Teacher" keeps its full
    name in the deck of another Toph."""
    out, boss = {}, re.split(r"[,/]", commander)[0].strip()
    for n in names:
        short = re.split(r"[,/]", n)[0].strip()
        if not is_basic(key(n)):
            out[n if short in boss or len(short) < 4 else short] = n
    return out


def named_in(text, names):
    """Cards of the list that a reason names (capital letters count: "Consider" is a card, "consider" is not)."""
    return sorted({full for short, full in names.items() if re.search(r"(?<!\w)" + re.escape(short) + r"(?!\w)", text)})


STALE_IN = re.compile(r"\b(it stays out|why it stays out|stays out because)\b|open decision for the owner", re.I)
STALE_OUT = re.compile(r"so the card is in the list|open decision for the owner", re.I)


def wording_problems(verdicts, reasons, commander=""):
    """Reasons about the deck, never card against card, and in agreement with the final list (owner, 2026-12-28).

    Until that day only comparisons with one single card and certain words were refused, so 524 short reasons still said "X does it
    better". Now the reason of a card left out may name a card of the list only when that card is declared in `mentions` (a partner or
    a victim of it, not its replacement). A text that says "it stays out" of a card that is in, or the opposite, is refused too."""
    problems, names = [], list_names(verdicts.get("in", {}), commander)
    for name, v in verdicts.get("out", {}).items():
        extra = [c for c in named_in(v.get("why") or "", names) if c not in (v.get("mentions") or [])]
        if extra:
            problems.append(f"{name}: the reason names {', '.join(extra)}; say what the DECK gains or loses, or declare a partner in mentions")
    rows = {key(n): r for n, r in (reasons or {}).get("cards", {}).items()}
    for side, stale in (("in", STALE_IN), ("out", STALE_OUT)):
        for name, v in verdicts.get(side, {}).items():
            texts = [v.get("why")] + [x for x in rows.get(key(name), {}).values() if isinstance(x, str)]
            hit = next((stale.search(x) for x in texts if x and stale.search(x)), None)
            if hit:
                problems.append(f'{name}: it is {side.upper()} but its text says "{hit.group(0)}"')
    return problems


DECK_WORDS = {"azula": "fire-lord-azula", "fire": "fire-lord-azula", "toph": "toph-the-first-metalbender", "ezio": "ezio-auditore-da-firenze",
              "kilo": "spanish-deck", "spanish": "spanish-deck", **{s: s for s in ("fire-lord-azula", "toph-the-first-metalbender",
              "ezio-auditore-da-firenze", "spanish-deck")}}
_DECK = "(" + "|".join(sorted(DECK_WORDS, key=len, reverse=True)) + ")"
HOLDS = [re.compile(p + _DECK + r"(?![\w-])", re.I) for p in (r"\bheld by ", r"\b(?:copy is |copies are |copy plays in |copies play in |copies are in |copy is in )(?:in )?")]
NO_SPANISH = re.compile(r"\bno free Spanish copy\b", re.I)


def location_problems(reasons, holders, copies):
    """A reason that says where a card is must be true of the final lists (owner, 2026-12-29: texts written before the copies were shared
    still said "both copies are in Azula", and two free Spanish cards read as taken). holders: {slug: card keys of its list};
    copies: {card key: (owned copies, Spanish copies)}."""
    problems = []
    for name, row in (reasons or {}).get("cards", {}).items():
        where = {s for s, cards in holders.items() if key(name) in cards}
        owned, spanish = copies.get(key(name), (0, 0))
        for text in (x for x in row.values() if isinstance(x, str)):
            if "joint sharing step" in text:
                problems.append(f"{name}: the copies are shared already; say where they are, not that a sharing step will decide")
            for pattern in HOLDS:
                for word in pattern.findall(text):
                    if DECK_WORDS[word.lower()] not in where:
                        problems.append(f"{name}: the text puts a copy in {word}, and that list does not have the card")
            if NO_SPANISH.search(text) and spanish and owned > len(where):
                problems.append(f"{name}: the text says no Spanish copy is free, and {owned - len(where)} of {owned} is in no list")
    return problems


def no_seat_pays(reason, row, defended=False):
    """The deck would use more pieces of this job and still has no seat for one: true only with proof, `seat_test` (the text and number of
    the block of such cards measured in the whole deck) and a row of this card under the mark. `needed` stays as the sweep says."""
    text, delta, gain = str(reason.get("seat_test") or ""), row.get("delta_W"), reason.get("seat_gain")
    proven = len(text) >= MIN_WHY["serious"] and re.search(r"\bblocks?\b", text, re.I) and re.search(r"[+-]\d+\.\d+", text)
    # seat_gain: the best block of the open seats, in its worst condition; the text alone let a block over the mark pass (2026-12-27)
    # defended: the card only wins in a seat that somebody defends (seat_defence), so the block of the open seats is what counts
    return bool(proven and all(isinstance(v, (int, float)) and v < MIN_GAIN for v in ((gain,) if defended else (delta, gain))))


def shared_copy(row):
    """True when the only copy plays in another deck and the row says, with numbers, what each deck gains and loses with it."""
    joint = row.get("joint") or ""
    return row.get("evidence") == "illegal" and len(re.findall(r"\d+\.\d+", joint)) >= 2


def reason_problems(deck, verdicts, reasons, measure, defence=None):
    """The four points behind every serious card left out: its job, who does it, why the deck needs no more, and the price of the swap.

    Until 2026-12-27 the fit had to NAME a card that does the job, which pushed every writer to card against card ("Electro keeps the
    mana for less, so Horizon Stone leaves"). Two cards of one job may both belong, so the number needed must come from a density sweep
    of the whole deck (`needed_from`), and a fit that rests on one better card is refused."""
    if not reasons:
        return ["no reasons file: the cards left out have no four-point reason"]
    problems, rows = [], {key(n): r for n, r in reasons.get("cards", {}).items()}
    measured = {key(n): r for n, r in (measure or {}).get("cards", {}).items()}
    for name in sorted(serious_left_out(deck, verdicts).values()):
        r = rows.get(key(name))
        if not r:
            problems.append(f"{name}: no four-point reason")
            continue
        doers, needed, fit = r.get("doers") or [], r.get("needed"), r.get("fit") or ""
        problems += text_problems(f"{name}: job", r.get("job"), "no") + text_problems(f"{name}: fit", fit, "serious")
        absent = [d for d in doers if key(d) not in deck[1] and key(d) not in deck[0]]
        if absent:
            problems.append(f"{name}: {', '.join(absent)} not in the list")
        if type(needed) is not int or needed < 0:
            problems.append(f"{name}: say how many cards of this job the plan needs")
        elif len({key(d) for d in doers}) < needed and not shared_copy(measured.get(key(name)) or {}) and not no_seat_pays(
                r, measured.get(key(name)) or {}, bool(defence and defence((measured.get(key(name)) or {}).get("slot") or "", name))):
            problems.append(f"{name}: the plan needs {needed} cards of this job and has {len(doers)}; that argues for the card")
        if not re.search(r"sweep", str(r.get("needed_from") or ""), re.I):
            problems.append(f"{name}: needed_from must cite the density sweep that shows how many cards of this job help the deck")
        if card_against_card(fit, [d for d in list(deck[0]) + list(deck[1])]):
            problems.append(f"{name}: the fit is card against card; say what the DECK gains or loses with one more card of this job")
        row = measured.get(key(name)) or {}
        if row.get("evidence") == "measured" and key(row.get("slot") or "") not in deck[1]:
            problems.append(f"{name}: the measured swap takes out {row.get('slot')}, which is not in the list")
    return problems + repeated([(n, r.get("fit")) for n, r in reasons.get("cards", {}).items()])


def combo_pieces(sets, commanders, lands=()):
    """{piece: its partners} of the combos inside a list. The commander is always at hand, so it is no partner; a land costs no seat."""
    pieces = {}
    for cards in sets:
        names = {n for n in cards if key(n) not in {key(c) for c in commanders} | {key(x) for x in lands}}
        if len(names) >= 2:
            for n in names:
                pieces.setdefault(n, set()).update(names - {n})
    return pieces


HUB = 3  # a card that makes a combo with this many different cards of the list is no exact pair (owner, 2026-10-26: "with many others")


def combo_problems(pieces, alone, notes=None):
    """A combo piece stays only when it also helps the deck alone (owner's lesson of iteration 3; broken again on 2026-12-27 because Godo
    and Helm of the Host were measured only as a pair). Its row in <slug>.combo-alone.json: the partners replaced by normal cards
    (`without`) and the piece against normal cards (`rivals`, delta_W > 0 favors the piece). On average it may not lose MIN_GAIN.
    A hub (HUB partners or more) under the mark is not a problem but a line in `notes`, which is always printed for the owner."""
    rows, problems = {key(n): r for n, r in (alone or {}).get("cards", {}).items()}, []
    for name, partners in sorted(pieces.items()):
        r = rows.get(key(name))
        if not r or not r.get("rivals"):
            problems.append(f"{name}: a combo piece with no measurement alone (partners: {', '.join(sorted(partners))})")
            continue
        missing = sorted(p for p in partners if key(p) not in {key(w) for w in r.get("without", ())})
        if missing:
            problems.append(f"{name}: measured alone with {', '.join(missing)} still in the deck")
        mean = sum(float(v["delta_W"]) for v in r["rivals"].values()) / len(r["rivals"])
        if mean <= -MIN_GAIN and len(partners) >= HUB:
            if notes is not None:
                notes.append(f"{name}: {mean:.2f} without all its {len(partners)} partners; it stays because it works with each of them")
        elif mean <= -MIN_GAIN:
            problems.append(f"{name}: alone it is {mean:.2f} against a normal card; a combo piece must help the deck by itself")
    return problems


def list_combos(path):
    """(combos inside a list, its commanders, its lands), from the Commander Spellbook data and the Scryfall bulk file."""
    index, spellbook = la.build_index(list(la.iter_cards(la.latest_bulk()))), la.load_spellbook()
    commanders, main_cards, _ = la.parse_decklist(path.read_text(encoding="utf-8-sig"))
    find = lambda e: index.get(la.normalize(e["name"])) or index.get(la.normalize(e["name"].split(" // ")[0]))  # noqa: E731
    heads, cards = [find(e) for e in commanders], [find(e) for e in commanders + main_cards]
    names = {c["oracle_id"]: c["name"] for c in cards if c}
    included, _ = la.match_spellbook(spellbook, set(names), {c["oracle_id"] for c in heads if c})
    lands = [c["name"] for c in cards if c and "Land" in c["type_line"].split("//")[0]]
    return [[names[o] for o in v["_oids"]] for v in included], [c["name"] for c in heads if c], lands


def check_combos(p):
    notes = []
    problems = combo_problems(combo_pieces(*list_combos(p["list"])), read_json(p["alone"]) if p["alone"].exists() else None, notes)
    for n in notes:
        print("  NOTE for the owner,", n)
    return problems


def paths(slug):
    final = DECKS / "optimal" / f"{slug}.txt"  # the list of the optimality round once it exists, else the draft
    return {"pool": MODEL / f"pool-{slug}.json", "blind": MODEL / "iter35" / f"blind-{slug}.json",
            "triage": MODEL / "iter35" / f"triage-{slug}.json", "list": final if final.exists() else DECKS / "iter35" / f"{slug}.txt",
            "verdicts": DECKS / "iter35" / f"{slug}.verdicts.json", "table": DECKS / "iter35" / f"{slug}.verdicts.md",
            "measure": DECKS / "optimal" / f"{slug}.measure.json", "reasons": DECKS / "optimal" / f"{slug}.reasons.json",
            "alone": DECKS / "optimal" / f"{slug}.combo-alone.json",
            "current": ROOT / "decks" / "history" / f"{HISTORY_NAME[slug]}-iter3.txt"}  # the deck the drafts replaced


def write_disagreements(slug, rows):
    """The seats where the simulator prefers another card and somebody defends the one in the list: the owner reads this table."""
    lines = [f"# Disagreements, {slug}", "", "The simulator gains with the rival, but a card leaves only when the simulator, the real decks and the blind expert agree.",
             "", "| Card in the list | Rival outside | Gain in W | Why the card stays |", "|---|---|---|---|"]
    lines += [f"| {seat} | {rival} | +{delta:.2f} | {why} |" for delta, seat, rival, why in sorted(set(rows), key=lambda x: (x[1], -x[0], x[2]))]
    (DECKS / "optimal" / f"{slug}.disagreements.md").write_text("\n".join(lines) + "\n", encoding="utf-8")


def show(slug, what, problems, limit=60):
    print(f"{slug} {what}: {'FAIL' if problems else 'PASS'} ({len(problems)} problems)")
    for p in problems[:limit]:
        print("  -", p)
    if len(problems) > limit:
        print(f"  ... and {len(problems) - limit} more")
    return 1 if problems else 0


def final_holders():
    """{slug: card keys of its final list}, the commander included."""
    return {s: set().union(*read_list(paths(s)["list"])) for s in SLUGS if paths(s)["list"].exists()}


def pool_copies(pool):
    """{card key: (owned copies, Spanish copies)} of a pool."""
    return {key(c["name"]): (int(c.get("copies") or 0), int((c.get("by_language") or {}).get("es") or 0)) for c in pool.get("cards", [])}


def run(command, slug, mandatory):
    p = paths(slug)
    pool = read_json(p["pool"])
    if command == "blind":
        write_json(p["blind"], blind_pool(pool, mandatory))
        print(f"wrote {p['blind'].relative_to(ROOT)} ({len(pool['cards'])} cards)")
        return 0
    if command == "triage":
        return show(slug, "triage", check_triage(pool, read_json(p["triage"]), mandatory))
    if command == "combos":
        return show(slug, "combos", check_combos(p))
    verdicts = read_json(p["verdicts"])
    if command == "fill":
        added, missing = fill(pool, read_json(p["triage"]), verdicts)
        write_json(p["verdicts"], verdicts)
        print(f"{slug}: {added} OUT verdicts added from the first pass")
        return show(slug, "fill", missing)
    others = {s: read_list(paths(s)["list"])[1] for s in SLUGS if s != slug and paths(s)["list"].exists()}
    deck = read_list(p["list"])
    measure = read_json(p["measure"]) if p["measure"].exists() else None
    disagreements = []
    proof = evidence_problems(deck, verdicts, measure, (measure or {}).get("blind_cards", ()), seat_defence(slug, pool), disagreements)
    write_disagreements(slug, disagreements)
    if command == "evidence":
        return show(slug, "evidence", proof)
    reasons = reason_problems(deck, verdicts, read_json(p["reasons"]) if p["reasons"].exists() else None, measure, seat_defence(slug, pool))
    if command == "reasons":
        return show(slug, "reasons", reasons)
    problems = check_verdicts(pool, verdicts, deck, read_list(p["current"]), mandatory, others) + proof + reasons + check_combos(p) + wording_problems(
        verdicts, read_json(p["reasons"]) if p["reasons"].exists() else None, pool["commander"])
    problems += location_problems(read_json(p["reasons"]) if p["reasons"].exists() else None, final_holders(), pool_copies(pool))
    if not problems:
        p["table"].write_text(markdown(slug, verdicts), encoding="utf-8")
    return show(slug, "verdicts", problems)


def main(argv=None):
    args = list(argv if argv is not None else sys.argv[1:])
    listed = read_json(MANDATORY)
    mandatory = {key(n) for n in listed["cards"]}
    if len(args) == 2:
        mandatory = mandatory_for(args[1], listed)
    if args[:1] == ["conflicts"]:
        ready = [s for s in SLUGS if paths(s)["verdicts"].exists() and paths(s)["list"].exists()]
        short, idle = conflicts({s: read_json(paths(s)["pool"]) for s in ready}, {s: read_list(paths(s)["list"])[1] for s in ready},
                                {s: read_json(paths(s)["verdicts"]) for s in ready})
        for k, (copies, slugs) in sorted(short.items()):
            print(f"SHORT {k}: {copies} owned, wanted by {', '.join(slugs)}")
        for k, slugs in sorted(idle.items()):
            print(f"IDLE {k}: in no list, serious for {', '.join(slugs)}")
        print(f"{len(ready)} decks, {len(short)} short, {len(idle)} idle")
        return 0
    if len(args) == 2 and args[0] in ("blind", "triage", "fill", "check", "evidence", "reasons", "combos"):
        return run(args[0], args[1], mandatory)
    if args:
        print(__doc__)
        return 2
    ready = [s for s in SLUGS if paths(s)["verdicts"].exists()]
    if not ready:
        print("No decks/phase2/iter35/<slug>.verdicts.json yet.")
    return max([run("check", s, mandatory_for(s, listed)) for s in ready], default=0)


if __name__ == "__main__":
    sys.stdout.reconfigure(encoding="utf-8")
    sys.exit(main())
