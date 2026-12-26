# Iteration 3.5 brief (owner, 2026-12-25)

A complete re-optimization of the same four decks (Azula, Ezio, Toph, Kilo; same commanders) from the whole collection, with no
purchases, on Opus 5.6 and Sonnet 5.6. It replaces `collection-optimization-brief-20261114.md` wherever they differ.

Goal: the strongest decks this collection can make, as the greatest Commander champion would build them. The target is Bracket 4
(owner, 2026-12-25, after Wizards' update of 2026-12-14); the bracket is a RULES check, never a power cap. Consistency first, Commander Salt second (floors 6.5; Kilo 4.5), real power in 3 to 4 player pods decides.

## Why this iteration exists
In iteration 3 the owner found, by hand, good cards that had been cut (Torrential Gearhulk, Frostcliff Siege, Octopus Form,
Kolaghan's Command and more). The causes, and what fixes each one:

| Cause | Fix |
|---|---|
| Cards left out with no written reason | The verdict rule: every owned card in the deck's colors gets one, checked by a script |
| Weak reasons ("no slot", "another deck's") | A reason names the card of the list that does the job better and says why |
| The build started from the previous list and inherited its cuts | The list is built blind, from the pool; today's deck is opened only afterwards |
| Decks built in series, each frozen: good copies fell between decks | Every deck is built as if all the owned copies were free; one joint step shares the scarce copies at the end |
| False "no copy is free" claims | `scripts/check_verdicts.py` checks every copy claim against the lists |

## Steps, one agent at a time (Azula, Ezio, Toph, Kilo)

| Step | What | Who |
|---|---|---|
| 2.x | Triage: every pool card read once, serious or not | `pool-classifier` (Sonnet 5.6 high) |
| 3.x | Blind build, comparison with today's deck, verdicts | `deck-builder` (Opus 5.6 high) |
| 4 | Joint sharing of the scarce copies; whatever stays idle is offered again to every deck | Opus 5.6 high |
| 5.x | Independent review that tries to break the verdicts | `deck-reviewer` (Opus 5.6 high) |
| 6 | The owner reads the changes and the best cards left out, and decides | Owner |
| 7-8 | Moxfield and Salt ("Iter 3.5", only decks that change), dashboard, guides, tokens | `browser-runner`, lead |

The decks stay physically built until step 6. Nothing here touches `decks/phase2/<slug>.*`: every draft lives in
`decks/phase2/iter35/`.

## No deck ends weaker than today (owner, 2026-12-25)
"Mi idea es que ninguno de los 4 mazos quede mas debil de lo que es actualmente": one deck may gain much more than another, but never
at the cost of a third one. It binds step 4 and the review:
- Every scarce copy, wherever it is today, goes to the deck where it adds the most (owner, same night: he does not care which deck holds
  which card). The one limit: each of the four final lists, as a whole and with its real copies, is STRONGER than its iteration 3 list.
- So a deck may lose a copy it plays today when its new list, with the named replacement, still beats its iteration 3 list. Pairs that only
  work together (Godo and Helm of the Host) move together. Write per card: what each deck gains with it, its replacement elsewhere, and why.
- Priority between decks (owner, 2026-12-26): EZIO is the one that matters most and must rise clearly; then Toph. Azula is already strong
  enough and Kilo is rarely played: for these two, equal to iteration 3 is enough. A copy whose best use is close goes to Ezio first.
- The lead and the reviewers decide these cards; the owner sees the result in step 6.
- The final list of each deck is compared as a whole with the deck built today: any function that drops, and what pays for it. If the
  comparison does not favor the new list clearly, the deck keeps its current cards in the doubtful slots.
- Settled by the owner and the lead: Cover of Darkness is Ezio's first (a team of Assassins that must connect); Azula triggers by
  attacking, so for her it is a luxury and Hidden Footblade keeps its slot unless Ezio's build leaves Cover out.

## The verdict rule
**No card stays out of a deck without a written reason, and that reason says why a card of the list is better.**

A verdict is a comparison made with THIS commander on the battlefield, from the Oracle text, in a 3 to 4 player pod: mana cost and
speed, how often the card is live, what it does alone, what it does with the deck's other pieces, how it plays from behind.

- Good: "Mortify costs three and hits one permanent; Kolaghan's Command costs three too, but its two modes are both copied while
  Azula attacks, so it trades for two cards or three."
- Not reasons: no room, enough of these already, lower synergy or inclusion, does not fit, "it is another deck's card". If the list
  already has enough of a job, compare the card with the WEAKEST card doing that job; if it is better than that one, it goes in.
- Never argue with copies. Judge the card. Scarce copies are settled in step 4.
- Before writing "cannot", "does not work" or "never", read the Oracle text again. Never judge a card from memory.
- Make the honest case for the card first (`for_it`). If it beats your reason, change the list, not the text.

## Triage (step 2.x)
Input: `data/model/phase2/iter35/blind-<slug>.json` (the pool with no trace of today's deck; `must_be_serious` marks the owner's cards,
Game Changers and cards with an EDHREC inclusion of 25 % or more). Output: `data/model/phase2/iter35/triage-<slug>.json`:

```json
{"plan_functions": {"window_mana": "mana the commander banks or doubles while she attacks"},
 "cards": {"Card Name": {"class": "serious", "functions": ["removal"], "why": "one concrete sentence"}}}
```

- Every card except the basic lands and the commander, lands included. `serious`: an expert could defend it in a strong list of this
  commander. Expect 100 to 170 serious cards (Kilo: about 100). In doubt, serious.
- `functions`: main job first. Base names: ramp, draw, removal, wipe, counterspell, protection, tutor, land, win_line, engine, payoff,
  recursion, evasion, haste, graveyard_hate, combat_trick, creature_body, lifegain, tax_defense, other. Add the functions of the
  archetype's profile and the commander's own under `plan_functions` with a definition.
- `why` for a `no`: what the card does that is too little, too slow or dead HERE (at least 25 characters, its own sentence; the same
  sentence on more than four cards fails).
- Check: `python scripts/check_verdicts.py triage <slug>` must say PASS.

## Build (step 3.x)
**Part A, blind.** Do not open `decks/phase2/<slug>.*`, `decks/history/`, the pull lists, `assignment.json`, `pool-<slug>.json` (it names
the holders), the reviews of old lists or the dashboard data.
1. Knowledge first: the skill, its references and `archetypes.json`; `docs/research/commander-deckbuilding/` (champion addendum, notes 01
   to 13, the study and primers of this commander); `docs/research/phase2-owner-lessons-20261031.md`;
   `docs/research/phase2-gate-review-20261031.md` section (f); the play reviews; the Spellbook, EDHREC and Oracle caches; the web
   (primers, the cEDH decklist database, articles), as much as it helps.
2. Read the blind pool in full, not only the serious cards: the triage is a first pass by a smaller model. Promote whatever it missed.
3. Derive the profile and build the best 100 as if every owned copy were free. Save it as `decks/phase2/iter35/<slug>.blind.txt`, with
   `<slug>.txt` and `<slug>.plan.json`.

**Part B, comparison.** Only now open today's deck (`decks/phase2/<slug>.txt`, its `.build.md` and `.plan.json`),
`decks/phase2/owner-card-review-20261114.md` and `decks/phase2/owner-decisions.md`.
4. Compare slot by slot. Each difference is argued as a change with a margin, `clear` or `slight`; on a tie the card of today's deck
   stays, because he has built and played it. Either side may win.
5. The owner's games are evidence: a card he saw win or draw a lot needs a strong reason to go.

**Part C, verdicts.** Write `decks/phase2/iter35/<slug>.verdicts.json`:

```json
{"plan_functions": {"name": "definition"},
 "in":  {"Card": {"functions": ["draw"], "beats": "Best serious card left out that shares a job", "why": "..."}},
 "out": {"Card": {"class": "serious", "functions": ["draw"], "better": ["Card of the list"], "why": "...", "for_it": "..."}},
 "floors": {"draw": {"card": "Weakest card of the list doing this job", "why": "why it still earns its slot"},
            "lifegain": {"card": null, "why": "why the deck skips this job"}},
 "changes": [{"out": "Card", "in": "Card", "margin": "clear", "why": "..."}]}
```

- Every nonbasic card of the list goes in `in`, lands included. `beats` may be null only when no serious card shares its job.
- `out` by hand: every serious card, every card of today's deck that leaves, every mandatory card. The reason mentions the better card.
- `floors`: one entry per function the triage used. Then `python scripts/check_verdicts.py fill <slug>` writes the verdicts of the `no`
  cards from the triage reason and the floor. Read the filled rows: a wrong one becomes a serious verdict or goes in the list.
- `changes`: every card that enters or leaves today's deck, paired; use `null` for a basic land.

Checks that must pass (all of them write next to the draft):

```
python scripts/check_verdicts.py check <slug>
python scripts/plan_density.py decks/phase2/iter35/<slug>.plan.json
python scripts/check_phase2_bracket.py decks/phase2/iter35/<slug>.txt
```

Then write `decks/phase2/iter35/<slug>.build.md`: the profile and plan; the win lines; the mana (lands, colored sources, curve); the
mulligan and play pattern; every gate WARN with its reason; the owner's cards; the scarce copies (cards other decks will want, how much
each adds here, and the fallback); an honest estimate of real power against today's deck; the sources used.

## Review (step 5.x)
The reviewer reads the verdicts as an opponent. It starts with the owner's cards, the changes and the `slight` margins, then every serious
card left out, then a sample of at least 60 `no` rows. For each it asks: is the claim true in the Oracle text, is the named card really
better, would the deck win more with the card in? It also proposes its own best ten swaps. Output
`decks/phase2/iter35/<slug>.review.md`: verdicts overturned (with the swap), verdicts whose reason is false though the choice holds, the
rules checks, and ACCEPT or FIX. One round of fixes at most.

## Rules
Bracket 4 (owner, 2026-12-25; Wizards' update of 2026-12-14): up to 6 Game Changers, at most 3 of them permanent fast mana; two-card
infinite combos and extra turns are allowed at any speed; no mass land denial. This replaces every Bracket 3 limit written in the skill
or in older notes (three Game Changers, no early two-card combo, no chained extra turns). A combo still earns its slots under the
consistency gate: pieces that do something alone. The Azula and Ezio drafts were built under the old limits, so their reviewer also
judges what those limits closed.
No reversible cards (transform, modal double-faced, meld, flip). Commander-legal only. Only owned cards. Kilo plays Spanish copies only;
the other decks take the English copy when both languages are free. The Ezio commander is a proxy. No purchases, no commits.
