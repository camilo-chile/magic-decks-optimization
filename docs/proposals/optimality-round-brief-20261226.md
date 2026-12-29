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
`data/cache/simulators-iter35/<deck>/` (removed on 2026-12-28, replaced by `data/model/simulators/`; read-only then; work in `data/cache/optimality/<deck>/`).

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

## 9. Four-point reasons (owner, 2026-12-27)
"X is out because Y is better" is not a reason: both could play. Each deck delivers `decks/phase2/optimal/<slug>.reasons.json`, `{"cards": {"<name>": {"job": "...", "doers": ["..."], "needed": 4, "needed_from": "sweep ...", "fit": "..."}}}`, for every serious card left out.
- `job`: what the card does in THIS deck's plan. `doers`: the cards of the final list that already do it. `needed`: how many the plan needs by the density sweep (`needed_from`, section 14), never made up to match the count. `fit`: what the DECK gains or loses with one more card of this job; never that one other card is better.
- The card that would leave for it and what the whole deck loses are the measurement row (`slot`, `delta_W`) of `measure.json`. When the number favors the card left out, say so and say why it stays out (under the mark of 0.50, or a declared blind spot).
- If the plan needs more cards of that job than the list has, the card is a candidate to enter, not a card to excuse: measure a BLOCK of such cards in the open seats. Only when the block stays under the mark may the row say so in `seat_test` (the block, its number, what the seats cost); `needed` keeps the number of the sweep.
- `python scripts/check_verdicts.py reasons <slug>` checks it. Cards of the same job may share `job`, `doers` and `needed`; the `fit` is written for each card. A script may fill the shared fields; a sentence pasted on many cards is refused.

## 10. The mark is 0.50 (coordinator, 2026-12-26 23:50, agreed with the owner on 2026-12-27)
A swap enters only when it is worth +0.50 or more returned alone from the final list, instead of 0.20: the errors that the independent review found in the four engines were larger than 0.20, so a smaller gain can be an error of the model.
The mark was set AFTER the Kilo search had shown Thunderhulk +0.49 and Viewpoint +0.24, so it is not a rule fixed beforehand for those two: they are shown to the owner as close calls. Gains from 0.20 to 0.50 are listed in every report, never hidden.

## 11. No silent mistakes (owner, 2026-12-27)

Ozai and Electro were about to leave Azula because the simulator's pilot played Ozai badly; only the owner's doubt found it. He must never
be the alarm. A swap reaches him only when THREE independent checks agree, and a simulator number alone never takes a card out:
1. **Use**: logs show that the card that leaves and the card that enters are both played as an expert would (timing, abilities, triggers).
2. **Real decks**: `scripts/edhrec_alarm.py`. Every card it flags as LEAVES or OUT gets an answer about THIS deck's plan, and its use in the
   engine is checked as in 1, because a card that the engine plays badly looks bad without anyone noticing. RARE cards that enter are
   examined for a blind spot that favors them. Popularity is not power: a flag asks, it does not decide.
3. **Expert, blind**: a reviewer who sees both cards and the deck but no simulator number.
When they disagree, today's card stays and the disagreement is shown to the owner.
These checks cover EVERY owned card of the pool, not only the suspicious ones: `scripts/card_ledger.py` lists the checks each card has and
exits with 1 while one is missing. Files per deck in `decks/phase2/optimal/`: `<slug>.usage.json` (written by the simulator's agent, every
card that it measures: {"cards": {name: {"ok": bool, "note": str}}}) and `<slug>.expert.json` (blind reviewer, every card:
{"cards": {name: {"verdict": "in|close|out", "reason": str}}}). A card the simulator does not model is decided without it.

## 12. Order of the work, so that nothing is measured twice (owner, 2026-12-27)

1. Complete pool. 2. Use of every modelled card audited and all faults fixed in one engine change; audit again. 3. Blind expert on every
owned card. 4. Candidates = expert "in" or "close" + popular in real decks + today's cards. 5. ONE measuring run on those. 6. Conflicts
answered in writing, copies shared. 7. Forge, only for the final lists. No step starts before the previous one of that deck is done.

## 13. Functions before cards (owner, 2026-12-27)

"Electro keeps the mana for three, so Horizon Stone leaves" is card against card: the deck may want BOTH. Every decision starts from the
deck: (1) its plan and its weak points, from logs and from play; (2) for each function, how many pieces the plan needs, tested as a DENSITY
sweep of the whole deck (one piece less, today's, one, two and three more, with the best cards of that job entering together and the least
useful cards of OTHER jobs leaving); (3) only then which cards fill that number. A card leaves because its function is above the number
that helps, or because the whole deck gains, never because another card of the same job exists. The odds of drawing at least one piece are
part of the answer. First sweeps: Azula mana keeping (Electro, Horizon Stone, Ozai, The Last Agni Kai: her firebending mana is lost, 30 % in
the logs of the old engine), ramp, evasion, haste and protection; Ezio team evasion, ramp, Assassins; Toph wipe insurance, land recursion, landfall
payoffs, counters; Kilo protection, tap outlets, proliferate. An expert "out" that leans on another card is not accepted: it is measured.

## 14. What the review of all the owner's messages added (2026-12-27)

- `reasons.json` rows need `needed_from` (the density sweep that gives the number). A fit that rests on one better card is refused. A
  "doer" does the job itself: a tutor is not a doer of the job of the card it finds. The same for the cards that stay in.
- The final list is compared with EVERY earlier version in `decks/history/` (base, iterations 1, 2, 3 and 3.5), the same table for the
  four decks. It must be the best of all; none may be weaker than iteration 3.
- Every card of an earlier version is measured again (in `<slug>.candidates.json`): Gavel of the Righteous was lost in iteration 2.
- Owner-proven cards leave only with +0.50 against their best seat in every stress test, and he decides. Toph: Hardened Scales, Annie Joins
  Up, Terrasymbiosis, The Earth King, Seismic Tutelage, Horizon Stone, The Stasis Coffin. Ezio: Etrata the Silencer, Eagle Vision, Cover of
  Darkness, Propaganda, Magister Sphinx, Ramses. Azula: Electro, Ozai, Archmage Emeritus, Horizon Stone, Propaganda.
- Mindslaver: he played it and disliked it, because it turns the whole table against him. The engine does not see that cost: it does
  not enter on a number alone; report it to him as his choice.
- Time (owner, 2026-12-27, lowered from 4 h): at most 2 hours of measuring per deck, about 1 h to choose the list and 1 h to give every card its row. Short runs first, long ones only for what
  can still pass the mark. No open search. At the limit, deliver what is proven; today's card stays wherever the proof is missing.
- Kilo plays Spanish copies only. No purchases, no loans. Priority: Ezio, Toph, Azula, Kilo.
- The search starts from today's list AND, when an earlier version (the precon included) is less than 2 W behind the result, from that version
  too: one start gives only a local best (Kilo, 2026-12-27: the precon with one change beat the list that the search had called final).
- **Every combo piece must help alone** (owner's lesson of iteration 3; broken again on 2026-12-27, when Godo and Helm of the Host
  entered Ezio because the pair measured +3.3, while each one alone was 0.8 worse than a normal card). Measure each piece with its
  partners replaced by normal cards, never only the pair; a piece that loses 0.50 or more on average leaves, whatever the pair gives.
  The commander is no partner (always at hand). A card that combines with three or more different cards of the list is broad synergy:
  it may stay, with its number shown to the owner. `scripts/check_verdicts.py combos <slug>` enforces it.
