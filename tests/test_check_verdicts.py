"""Offline tests for scripts/check_verdicts.py (synthetic pool, no files of the project)."""
import copy
import sys
from pathlib import Path

SCRIPTS = Path(__file__).resolve().parent.parent / "scripts"
sys.path.insert(0, str(SCRIPTS))
import check_verdicts as cv  # noqa: E402

WHY = "Gale kills one creature for two mana at instant speed, which this card cannot do before turn five in a pod."


def pcard(name, copies=1, **extra):
    return dict({"name": name, "type": "Instant", "mana_cost": "{1}", "cmc": 1, "oracle_text": "x", "copies": copies,
                 "by_language": {"en": copies}, "held_by": {"d": 1}, "free_by_language": {}, "printings": []}, **extra)


POOL = {"slug": "demo", "commander": "Boss", "language_policy": "both", "color_identity": ["U"],
        "cards": [pcard("Boss"), pcard("Island", 98, basic=True), pcard("Gale"), pcard("Storm"), pcard("Breeze", 2),
                  pcard("Twig")]}
DECK = ({"boss"}, {"gale": 1, "island": 98})
CURRENT = ({"boss"}, {"storm": 1, "island": 98})
TRIAGE = {"cards": {"Gale": {"class": "serious", "functions": ["removal"], "why": "Cheap instant removal, always live."},
                    "Storm": {"class": "serious", "functions": ["removal"], "why": "A wipe on a body, slow but strong."},
                    "Breeze": {"class": "serious", "functions": ["removal"], "why": "Bounces one creature at instant speed."},
                    "Twig": {"class": "no", "functions": ["removal"], "why": "One damage at sorcery speed kills nothing here."}}}
VERDICTS = {
    "in": {"Gale": {"functions": ["removal"], "why": "The only instant answer of the deck; without it a combo turn goes unanswered."}},
    "out": {"Storm": {"class": "serious", "functions": ["removal"], "better": ["Gale"], "why": WHY,
                      "for_it": "It clears a whole board when the game goes long."},
            "Breeze": {"class": "serious", "functions": ["removal"], "better": ["Gale"],
                       "why": "Gale destroys the creature for good; a bounce gives it back next turn with its enter trigger.",
                       "for_it": "It also saves our own commander from removal."}},
    "floors": {"removal": {"card": "Gale", "why": "The only removal of the list, so it is the floor."}},
    "changes": [{"out": "Storm", "in": "Gale", "margin": "clear", "why": "Three mana cheaper and at instant speed, for the same job."}],
}


def build(**edit):
    v = copy.deepcopy(VERDICTS)
    added, missing = cv.fill(POOL, TRIAGE, v)
    assert added == 1 and not missing
    for path, value in edit.items():
        section, name, field = path.split("__")
        v[section][name][field] = value
    return v


def problems(v, deck=DECK, current=CURRENT, mandatory=(), others=None, pool=POOL):
    return cv.check_verdicts(pool, v, deck, current, set(mandatory), others)


def has(found, text):
    assert any(text in p for p in found), (text, found)


def test_a_complete_build_passes_and_prints_every_card():
    v = build()
    assert problems(v) == []
    text = cv.markdown("demo", v)
    assert all(n in text for n in ("Gale", "Storm", "Breeze", "Twig"))


def test_a_card_left_out_without_verdict_fails():
    v = build()
    del v["out"]["Twig"]
    has(problems(v), "Twig: left out with no verdict")


def test_vague_or_short_reasons_fail():
    has(problems(build(out__Storm__why="There is no room for it in this list, and Gale is simply the card we would rather play.")), "is not a reason")
    has(problems(build(out__Storm__why="Gale is better")), "too short")
    has(problems(build(out__Storm__for_it="")), "strongest case")


def test_the_cards_doing_the_job_must_be_in_the_list_and_share_it():
    has(problems(build(out__Storm__better=["Breeze"])), "Breeze is not in the list")
    has(problems(build(out__Storm__functions=["draw"])), "Gale does not share its function")
    has(problems(build(out__Storm__better=[])), "names no card of the list")
    assert problems(build(out__Storm__why="It costs five mana at sorcery speed and the deck taps out for its commander on turn four.")) == []


def test_a_reason_of_card_against_card_fails_on_both_sides():
    has(problems(build(out__Storm__why="Gale answers the same threat at instant speed for less, and it comes out two turns earlier.")), "card against card")
    has(problems(build(in__Gale__why="It is much cheaper than Storm and comes out three turns earlier in every game.")), "card against card")


def test_copy_claims_are_checked_against_the_other_lists():
    claim = "Gale does it here; the only copy is wanted elsewhere and this card would come second to it anyway."
    has(problems(build(out__Breeze__why=claim)), "name the decks in held_by")
    v = build(out__Breeze__why=claim)
    v["out"]["Breeze"]["held_by"] = ["ezio"]
    has(problems(v), "does not play it")
    has(problems(v, others={"ezio": {"breeze": 1}}), "a copy is free")
    v["out"]["Breeze"]["held_by"] = ["ezio", "toph"]
    assert problems(v, others={"ezio": {"breeze": 1}, "toph": {"breeze": 1}}) == []


def test_mandatory_and_current_cards_need_a_full_verdict():
    has(problems(build(), mandatory=["twig"]), "Twig: needs a serious verdict (on the owner's mandatory list)")
    has(problems(build(), current=({"boss"}, {"storm": 1, "twig": 1})), "Twig: needs a serious verdict (in the deck as built today)")


def test_every_change_is_paired_and_a_tie_keeps_the_current_card():
    v = build()
    v["changes"] = []
    has(problems(v), "Gale comes in and no change explains it")
    has(problems(v), "Storm leaves and no change explains it")
    v = build()
    v["changes"][0]["margin"] = "tie"
    has(problems(v), "on a tie the current card stays")


def test_list_size_copies_and_pool():
    has(problems(build(), deck=({"boss"}, {"gale": 2, "island": 98})), "plays 2, the owner has 1")
    has(problems(build(), deck=({"boss"}, {"gale": 1, "island": 90})), "not 100")
    has(problems(build(), deck=({"boss"}, {"gale": 1, "ghost": 1, "island": 97})), "not in the pool")


def test_a_floor_cannot_hide_a_job_the_list_does():
    v = build()
    v["floors"]["removal"] = {"card": None, "why": "The deck skips this job because its plan never needs it."}
    has(problems(v), "says the deck skips it")


def test_pasted_reasons_are_caught():
    rows = [(f"Card {i}", f"Card {i} is a small body with no effect on this plan.") for i in range(6)]
    has(cv.repeated(rows), "pasted on 6 cards")
    assert cv.repeated(rows[:4]) == []


def test_triage_needs_every_card_and_forced_cards_serious():
    assert cv.check_triage(POOL, TRIAGE, set()) == []
    has(cv.check_triage(POOL, TRIAGE, {"twig"}), "Twig: must be serious")
    has(cv.check_triage(POOL, {"cards": {}}, set()), "Storm: no row")


def test_the_blind_pool_hides_the_holders():
    blind = cv.blind_pool(POOL, {"twig"})
    assert all("held_by" not in c and "printings" not in c for c in blind["cards"])
    assert [c["name"] for c in blind["cards"] if c.get("must_be_serious")] == ["Twig"]


def test_conflicts_and_idle_cards():
    lists = {"a": {"gale": 1}, "spanish-deck": {"gale": 1}}
    v = {"a": {"out": {"Breeze": {"class": "serious"}}}, "spanish-deck": {"out": {}}}
    short, idle = cv.conflicts({"a": POOL, "spanish-deck": POOL}, lists, v)
    assert short["gale"] == (1, ["a", "spanish-deck"]) and idle == {"breeze": ["a"]}


def measured(side, delta, half=0.1, **extra):
    return dict({"side": side, "evidence": "measured", "slot": "x", "delta_W": delta, "ci99": [delta - half, delta + half],
                 "pods": {"wide": delta, "mid": delta, "control": delta}, "games": 1000}, **extra)


def proof(blind=(), **edit):
    rows = {"Gale": measured("in", 0.5), "Storm": measured("out", -0.5), "Breeze": measured("out", 0.1), **edit}
    return cv.evidence_problems(DECK, build(), {"cards": {n: r for n, r in rows.items() if r}}, blind)


def test_a_reason_without_proof_does_not_pass():
    assert proof() == []
    has(cv.evidence_problems(DECK, build(), None), "not proven")
    has(proof(Storm=None), "Storm: no measurement")
    has(proof(Gale=None), "gale: no measurement")


def test_a_better_card_left_out_blocks_the_list():
    has(proof(Storm=measured("out", 0.5)), "needs the test with the 12 pilots")
    has(proof(Storm=measured("out", 0.5, pilots="11/12")), "Storm: it beats the list")
    assert proof(Storm=measured("out", 0.5, pilots="6/12")) == []
    has(proof(Gale=measured("in", -0.5, pilots="12/12")), "Gale: its rival x beats the list")
    uneven = measured("out", 0.5, pods={"wide": 1.5, "mid": 0.4, "control": -0.4})
    assert proof(Storm=uneven) == []  # it wins on average but costs a whole pod


def test_noise_and_late_excuses_are_not_proof():
    has(proof(Storm=measured("out", 0.0, half=0.9)), "too few games")
    excuse = {"side": "out", "evidence": "declared_blind", "note": "The model does not see what this card does to the table."}
    has(proof(Storm=excuse), "not declared as a blind card before measuring")
    assert proof(blind=("Storm",), Storm=excuse) == []
    has(proof(Storm={"side": "out", "evidence": "gate", "note": "no"}), "must name the gate rule")


def test_a_defended_seat_is_a_disagreement_and_an_undefended_one_still_blocks():
    rows = {"Gale": measured("in", -0.9), "Storm": measured("out", -0.5), "Breeze": measured("out", 0.1)}
    said = []
    ok = cv.evidence_problems(DECK, build(), {"cards": rows}, (), lambda seat, rival: f"{seat} defended", said)
    assert ok == [] and said == [(0.9, "Gale", "x", "Gale defended")]
    has(cv.evidence_problems(DECK, build(), {"cards": rows}, (), lambda seat, rival: None, said), "needs the test with the 12 pilots")


def test_reasons_need_the_four_points():
    fit = "Gale answers at instant speed for two mana, so the deck keeps its mana for the engine on its own turn."
    good = {"job": "Removes a creature of an opponent.", "doers": ["Gale"], "needed": 1, "needed_from": "sweep 0 to 4 pieces: +1.1 for the first, nothing after", "fit": fit}
    out = {n: v for n, v in build()["out"].items() if v.get("class") == "serious"}
    slot = {n: {"side": "out", "evidence": "measured", "slot": "Gale"} for n in out}

    def check(**change):
        first = sorted(out)[0]
        rows = {n: dict(good, fit=f"{fit} Row {i}.") for i, n in enumerate(out)}
        rows[first] = {**rows[first], **change}
        return cv.reason_problems(DECK, build(), {"cards": rows}, {"cards": slot})

    assert check() == []
    has(cv.reason_problems(DECK, build(), None, None), "no reasons file")
    has(cv.reason_problems(DECK, build(), {"cards": {}}, None), "no four-point reason")
    has(check(needed=3), "argues for the card")
    first = sorted(out)[0]  # the only copy plays in another deck: allowed only with what each deck gains and loses
    rows = {n: dict(good, fit=f"{fit} Row {i}.", needed=3 if n == first else 1) for i, n in enumerate(out)}
    away = lambda joint: {**slot, first: {**slot[first], "evidence": "illegal", "joint": joint}}
    assert cv.reason_problems(DECK, build(), {"cards": rows}, {"cards": away("This deck gains 0.62 and the other loses 0.44.")}) == []
    has(cv.reason_problems(DECK, build(), {"cards": rows}, {"cards": away("The copy is taken.")}), "argues for the card")
    has(check(needed=None), "how many cards")
    has(check(doers=["Twig"], needed=1), "not in the list")
    has(check(needed_from=""), "density sweep")
    has(check(fit="Gale answers the same threat at instant speed for less, and it comes out two turns earlier."), "card against card")
    slot[sorted(out)[0]] = {"side": "out", "evidence": "measured", "slot": "Twig"}
    has(check(), "not in the list")


def test_a_short_job_needs_the_block_test():
    test = "The best block of two such cards in the open seats gives +0.37 to the whole deck, under the mark of the round."
    assert cv.no_seat_pays({"seat_test": test, "seat_gain": 0.37}, {"delta_W": 0.2})
    assert not cv.no_seat_pays({"seat_test": test}, {"delta_W": 0.2})
    assert not cv.no_seat_pays({"seat_test": test, "seat_gain": 0.68}, {"delta_W": 0.2})  # the block wins: it enters
    assert not cv.no_seat_pays({"seat_test": test, "seat_gain": 0.37}, {"delta_W": 0.66})  # it wins alone: a change or a disagreement, never a reason
    assert not cv.no_seat_pays({"seat_test": test, "seat_gain": 0.37}, {})
    assert not cv.no_seat_pays({"seat_test": "No seat was found for one more card of this job in the whole list of the deck today.", "seat_gain": 0.1}, {"delta_W": 0.2})
    assert not cv.no_seat_pays({}, {"delta_W": 0.2})


def test_a_card_that_leaves_the_draft_needs_its_reason_too():
    verdicts = build()
    gone = next(n for n in verdicts["in"] if cv.key(n) in DECK[1])
    final = (DECK[0], {k: v for k, v in DECK[1].items() if k != cv.key(gone)})
    assert cv.key(gone) not in cv.serious_left_out(DECK, verdicts)
    assert cv.key(gone) in cv.serious_left_out(final, verdicts)
    has(cv.reason_problems(final, verdicts, {"cards": {}}, None), f"{gone}: no four-point reason")
    has(cv.evidence_problems(final, verdicts, {"cards": {}}), f"{gone}: no measurement")


def test_a_mandatory_card_can_be_for_some_decks_only():
    listed = {"cards": ["Sol Ring", "Ramses"], "only_in": {"Ramses": ["ezio"]}}
    assert cv.mandatory_for("ezio", listed) == {cv.key("Sol Ring"), cv.key("Ramses")}
    assert cv.mandatory_for("toph", listed) == {cv.key("Sol Ring")}


def test_a_reason_may_name_only_partners_and_must_agree_with_the_list():
    v = {"in": {"Gale": {"why": "The only answer of the deck."}, "Toph, Hardheaded Teacher": {"why": "Entries."}},
         "out": {"Storm": {"why": "Gale kills any creature for two mana at instant speed."}}}
    has(cv.wording_problems(v, None, "Toph, the First Metalbender"), "Storm: the reason names Gale")
    v["out"]["Storm"]["mentions"] = ["Gale"]
    assert cv.wording_problems(v, None, "Toph, the First Metalbender") == []
    v["out"]["Storm"] = {"why": "Five mana on the turn of Toph, in a deck that keeps its mana when a gale blows."}
    assert cv.wording_problems(v, None, "Toph, the First Metalbender") == []
    has(cv.wording_problems(v, {"cards": {"Gale": {"fit": "The gain is small, so it stays out of the list."}}}), "Gale: it is IN but")
    has(cv.wording_problems(v, {"cards": {"Storm": {"fit": "It passes the mark: an open decision for the owner."}}}), "Storm: it is OUT but")


def test_a_combo_piece_must_help_alone():
    pieces = cv.combo_pieces([["Godo", "Helm"], ["Boss", "Coffin"], ["Boss", "Orb", "Turf", "Teacher"]], ["Boss"], ["Turf"])
    assert pieces == {"Godo": {"Helm"}, "Helm": {"Godo"}, "Orb": {"Teacher"}, "Teacher": {"Orb"}}  # the commander is no partner
    row = lambda d, w: {"without": w, "rivals": {"A": {"delta_W": d}, "B": {"delta_W": d}}}  # noqa: E731
    good = {"cards": {"Godo": row(.1, ["Helm"]), "Helm": row(-.4, ["Godo"]), "Orb": row(.8, ["Teacher"]), "Teacher": row(0, ["Orb"])}}
    assert not cv.combo_problems(pieces, good)
    has(cv.combo_problems(pieces, None), "Godo: a combo piece with no measurement alone")
    good["cards"]["Helm"] = row(-.8, ["Godo"])  # the case of 2026-12-27: great as a pair, bad alone
    has(cv.combo_problems(pieces, good), "Helm: alone it is -0.80")
    hub, notes = {"Reversal": {"A", "B", "C"}}, []  # three different partners: broad synergy, shown to the owner instead of refused
    assert not cv.combo_problems(hub, {"cards": {"Reversal": row(-.6, ["A", "B", "C"])}}, notes) and "-0.60" in notes[0]
    good["cards"]["Orb"] = row(.8, [])
    has(cv.combo_problems(pieces, good), "Orb: measured alone with Teacher still in the deck")


def test_a_reason_cannot_put_a_card_where_it_is_not():
    holders = {"fire-lord-azula": {cv.key("Sol Ring")}, "spanish-deck": set()}
    copies = {cv.key("Godo"): (1, 0), cv.key("Sol Ring"): (1, 1), cv.key("Make a Stand"): (1, 1)}
    rows = {"cards": {"Godo": {"fit": "Both copies are in Azula."}, "Make a Stand": {"swap": "No free Spanish copy: held by toph-the-first-metalbender."},
                      "Sol Ring": {"swap": "No free Spanish copy: held by fire-lord-azula.", "fit": "decided in the joint sharing step"}}}
    found = cv.location_problems(rows, holders, copies)
    assert [p.split(":")[0] for p in found] == ["Godo", "Make a Stand", "Make a Stand", "Sol Ring"]


if __name__ == "__main__":
    for test_name, fn in list(globals().items()):
        if test_name.startswith("test_") and callable(fn):
            fn()
            print("ok", test_name)
