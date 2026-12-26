# Optimality round: every verdict proven inside the whole deck (2026-12-26)

Written before any measurement of this round. Nothing in sections 2 to 5 may be changed after an agent has seen a result.

## 1. Why
The verdict rule (`iteration-3.5-brief-20261225.md`) forced a written reason for each card left out, but nothing checked that the reason was TRUE: only 35 of
506 serious verdicts cite a measurement. Three cards with a written reason to stay out (Entomb in Azula, Adéwalé and Thorn of the Black Rose in Ezio) turned
out better when measured. Then Claude announced Lion Vulture for Etrata on one number, and gave it up when the owner doubted. The owner's orders:

- "Necesito una iteración que sea el óptimo", for the four decks, with the strategy and the archetype of each deck respected.
- The comparison is never card against card. It is **the deck with X against the deck with Y**: a weaker card alone may win through its synergy with the other
  99 and its consistency with the plan, and the same card is worth something different in each deck.
- If a card wins with its real cost and conditions counted, the decision stands. A doubt, the owner's included, is answered with the evidence; it never changes a
  decision by itself. An argument that was not declared before measuring cannot overrule a result afterwards.

Constraints that stay: collection only (`data/model/phase2/pool-<slug>.json`), no purchases, no loans, Bracket 4 as a rules check, no reversible cards, Kilo plays Spanish
copies only, the same four commanders, no deck below iteration 3, priority Ezio then Toph.

## 2. The simulator must be able to judge the card
A result only counts when the model can see what the card does. Each deck gets a whole-game model against three opponents, starting from
`data/cache/simulators-iter35/<deck>/` (read-only; work in `data/cache/optimality/<deck>/`).

1. **Real mana**: colors, tapped lands, curve, commander tax, London mulligan with the first one free.
2. **Real opponents**: life totals, blockers, removal, wipes, counterspells, and THREATS. The old models gave opponents bodies only, so removal, counterspells and protection
   earned too little. Now opponents also play engines and commanders that speed up their clock, large attackers, and a chance of a combo turn from about turn 8, which removal, wipes,
   taxes, chump blocks or a counterspell can really stop. Write each rate with its reason. Three pods: wide boards, midrange, control. The main result is their plain average.
3. **Every card by its Oracle text** (`data/cache/oracle-cards-20261225220206.jsonl.gz`): cost, alternative costs, timing, conditions, both halves or modes, synergies with the other cards
   of the deck (types, sacrifice, copy, landfall, artifacts, proliferate, freerunning...). One unit test per card with a non-trivial effect.
4. **One pilot, not tuned to a card**: the pilot plays each card where it is best. A card that looks bad because the pilot misuses it is a bug of the pilot; read traces of the ten best and
   ten worst results before believing them.
5. **Sanity gates, before any comparison.** The model must show, by a clear margin: the deck without its removal is worse; without its protection and counterspells worse; without its card draw
   worse; with 6 lands more or 6 fewer worse; with ten random legal pool cards in place of ten plan cards worse; iteration 3 worse than the current list or level. If a gate fails, fix the model,
   not the gate. Record the results.
6. **Declared blind cards.** After the gates and before the first comparison, save `blind-cards.json`: the cards the model cannot judge (politics, table hate, hidden information...), each with the reason
   and the direction of the bias. Keep it short: "removal is undervalued" is not accepted any more, point 2 exists to fix it. This file is frozen. Nothing outside it may use the argument
   "the model does not see it".

## 3. The measure and the decision rule
- **W** = the mean of P(we have won by turn t) for t = 8 to 15, averaged over the three pods, in points of a hundred games. A game in which we die or nobody has won gives zero. One number, so nobody
  picks the turn that suits him. Also report: won by 10, won by 12, won by 15, dies first.
- Paired seeds (same random numbers for both lists), 95 % intervals. Screening seeds and confirming seeds are different: the size of a gain is always the one of the CONFIRMING run.
- **X replaces Y when all of these hold** in the confirming run, whole deck against whole deck:
  1. the gain in W is above zero with its whole 99 % interval, and at least 0.20 points;
  2. no pod loses more than 0.30 points;
  3. it stays positive in at least 9 of 12 pilots with card values moved at random by up to 30 %, and with removal and blockers at 0.5 and 1.5 times;
  4. the strategy gate of section 4 passes.
- Otherwise it is a tie and the card of today stays. An owner-proven card (see `decks/phase2/owner-decisions.md`, `docs/research/phase2-owner-lessons-20261031.md`) follows the same rule; if it
  leaves, the report puts it first with its numbers.

## 4. Strategy gate (a condition, not a tie-break)
A list is a candidate only if it passes `scripts/plan_density.py` (one declared plan, enough pieces of every function), `scripts/check_phase2_bracket.py`, and the profile of its archetype in
`.claude/skills/commander-deckbuilding/SKILL.md`. Never trade a function under its declared minimum for a number. For each change state what it does with the other cards of the deck: name at least three
cards it works with, and what the deck loses with the card that leaves. The plan of each deck is the one in `decks/phase2/<slug>.plan.json`:
Ezio Assassins that connect; Azula instants copied in her attack; Toph landfall with artifacts that are lands; Kilo proliferate and charge counters.

## 5. The search
1. **Pool.** Every serious card left out, and a second reading of every "short" verdict: raise each card whose reason is doubtful (Seismic Sense was "short" and measured +1.0 in Ezio). Lands and the number of
   lands and ramp cards are part of the search. Cards another of the four decks plays today are measured too, and marked `contested`.
2. **Screen**: each candidate in the whole deck in place of each of the 12 weakest nonland cards (found by measuring the deck without each card) and of each card with its same function. Lands against lands.
3. **Groups, because synergy comes in packages**: the best pairs and triples; every package whose pieces are weak alone and strong together (name them from Commander Spellbook and the skill, test them
   whole); and for each card that leaves, its return after the other changes.
4. **Repeat** from the new list until a whole pass finds no change that meets section 3. Then start again from two other lists (iteration 3 and the ideal draft of `decks/phase2/iter35/ideal/`) to see whether the search ends in the same
   place; if one of them ends higher, that one is the list.
5. **Confirm** the final list against today's list and iterations 1, 2 and 3 with new seeds.

## 6. What each deck's agent delivers, in `decks/phase2/optimal/`
- `<slug>.txt` and `<slug>.plan.json`: the best list with the copies this deck can have today (its own and the free ones).
- `<slug>.measure.json`: `{"W": {...}, "gates": {...}, "cards": {name: {"side": "in|out", "evidence": "measured|declared_blind|gate|illegal", "slot": "card it was compared with in the best case", "delta_W": n,
  "ci99": [a, b], "pods": {"wide": n, "mid": n, "control": n}, "games": n, "note": "what decides it, with the deck's cards named"}}}`. For a card IN: the best rival for its slot and the loss of W if that rival takes it.
  Signs: for a card OUT, `delta_W` = W(deck with it in `slot`) - W(final list), so a rightly rejected card is negative or level; for a card IN, `delta_W` = W(final list) - W(deck
  with the rival in its place), so a card that earns its slot is positive or level. `evidence: gate` or `illegal` needs the exact gate it breaks in `note`; `pilots` holds "n/12" for every row that
  meets points 1 and 2 of section 3. Precision: the 99 % interval must exclude a missed gain of 0.40 (upper end below 0.40 for OUT, lower end above -0.40 for IN); run more games until it does.
  Every serious card and every raised card has a row. Short cards that stay short keep the triage reason, corrected where it was false.
- `<slug>.contested.json`: for each card another deck plays today, the gain in W here if it came; for each card of this deck that another deck may want, the loss here if it left (with the best replacement).
- `<slug>.report.md` (English, at most 250 lines): model and rates, gate results, the changes with their numbers and synergies, the ten closest calls, packages tested, bugs found, limits.
- The code stays in `data/cache/optimality/<deck>/` with a `README.md` that says how to run it, and a `STATUS.md` updated after each stage, so that a cut can be resumed.

## 7. After the agents
1. An independent reviewer per deck (another agent) checks the code of the cards that decide against their Oracle text, reruns the deciding comparisons with its own seeds, looks for cards treated unfairly, and debates the declared
   blind cards, one side each. A finding goes back to the deck's agent.
2. The contested copies are shared in one joint step with the numbers of `contested.json`.
3. `scripts/check_verdicts.py` gets the evidence gate: a serious verdict without evidence, a card out that beats the list by the rule of section 3, or a change without its measurement is a FAIL.
4. Only then the lists are promoted and go to Moxfield, Commander Salt, the guides and the dashboard.

## 8. Amendment, 2026-12-26 13:17: the friends' pod (owner's order)
The owner named the commanders of his friends and asked for a weighting between their decks and any other deck: Teval, the Balanced Scale; Ghyrson Starn, Kelermorph; Niv-Mizzet, Guildpact; Krenko, Mob Boss.
It was written when some generic screens had already run, and before any result against these four. It changes what is measured, never the thresholds of section 3.

- **W = 0.6 x (mean of the wide, midrange and control pods) + 0.4 x (friends' pod).** Not half and half, because only the commanders are known, not the lists, and friends change decks.
- **Friends' pod**: each game draws three of the four at random (paired between the two lists). Section 3, point 2, now covers FOUR pods: none may lose more than 0.30, so no generic pod is sold for the friends' one.
- `measure.json`: `pods` gets a fourth key, `friends`; `delta_W` and `ci99` use the weighted W. The report shows generic and friends' results apart.

Profiles, from the average EDHREC deck of each commander (`data/cache/optimality/friends/*.txt`, read 2026-12-26). Translate them into the parameters of your engine, write each number with its reason, and freeze them before looking at any card
in this pod:

| Deck | Cards | What it does | What stops it |
|---|---|---|---|
| Krenko (mana value 4, 3/3) | 31 creatures, 10 removal (burn), 1 wipe, 0 counterspells, 11 haste sources | From turn 4 taps to double its Goblins, often the same turn (haste): about 3, 6, 12, 24 bodies in successive activations; swarm attacks from turn 6; creature combos with untap pieces | Killing Krenko before it untaps; a wipe; 1/1 bodies chump well but trade badly |
| Ghyrson (mana value 3, 3/2, ward 2) | 21 creatures, 14 pingers or burn, 5 small sweeps (corrected 13:27, was 3), 5 counterspells | Every 1 damage becomes 3: each turn it kills one or two creatures of toughness 3 or less, and takes 3 to 6 life from the table; small sweeps kill all our creatures of toughness 3 or less | Removal that pays ward 2; big or protected creatures; speed |
| Niv-Mizzet (mana value 5, 6/6 flying) | 32 creatures, 8 removal, 1 wipe, 1 counterspell, 8 or more ramp | Midrange; when Niv connects it deals X, draws X and gains X, with X from 3 to 7 | Removal that is not multicolored (hexproof from multicolored); a flying blocker; a wipe |
| Teval (mana value 4, 4/4 flying) | 31 creatures, 4 removal, 1 counterspell, 9 or more ramp | Value every attack: a land back and a 2/2 Zombie; its graveyard rebuilds the board after a wipe | Exile, graveyard hate, flying blockers, speed; plain removal and wipes work half as well |

Order of work: (1) finish the screen that is running; (2) add the pod, run the gates of section 2.5 on it, freeze it; (3) screen every candidate in the friends' pod too, in the three weakest slots and in the slots of its function, so that a card
that only shines there is not missed; (4) search, groups, restarts and confirmation with the weighted W; changes accepted earlier are tested again with it.

**Collection update during the round (2026-12-26, 13:41 export, `ManaBox_Collection_2026-12-26_gift.csv`)**: new names Raven Eagle (Ezio, Azula) and Dai Li Agents (Ezio), given to the agents in
`data/cache/optimality/new-cards-20261226.json`; the other 11 cards are extra copies. When the agents end and before the copies are shared: rebuild the pools (`scripts/build_pools.py`), add the triage row and verdict of both
cards, and refresh the free full-art basics (4 foil TLA lands left the collection).
