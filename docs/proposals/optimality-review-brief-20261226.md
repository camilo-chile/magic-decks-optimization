# Review of the optimality round: brief for the independent reviewers (2026-12-26)

One reviewer per deck (Opus 5.6 @ high), launched when that deck's agent delivers. Contract of the round: `optimality-round-brief-20261226.md`. You did not build anything here: your job is to break it.
Read-only on `data/cache/optimality/<deck>/`; work in `data/cache/optimality/review-<deck>/`; report in `decks/phase2/optimal/<slug>.review.md`.

1. **Code against two sources.** For every card that enters, every card that leaves and the ten closest calls: compare its code in the simulator with its Oracle text AND with its script in Forge
   (`data/cache/forge/cards/<first letter>/<name>.txt`, written and used by the Forge community). A difference is a finding: say whom it favors and measure it again when it is fixed.
2. **Reproduce** each accepted change with your own seeds, whole deck against whole deck, and the total gain; the rule is section 3 of the brief, with the friends' pod of section 8.
3. **Archetype.** Recount the functions by Oracle text and run `scripts/plan_density.py`. The owner made the strategy a condition. Ezio: Assassins and removal against the constrained alternative (at least 24 Assassins, 8 removal
   cards). Toph: the removal that leaves, against Krenko in particular. Azula: counterspells and wipes that leave. Kilo: Spanish copies only, never fewer removal cards, wipes or protection cards than today.
4. **Cards treated unfairly**: look for cards left out that the pilot misuses (a card below a blank is the sign), and test the owner's: Etrata, the Silencer against Lion Vulture; Ravenloft Adventurer; Unleash Fury; his proven cards.
5. **Blind cards** (`blind-cards.json`): debate each one, the best case for it and against it, then decide. A number that goes with the declared bias proves nothing; one that goes against it counts. Include Sokrates (Kilo), Strionic
   Resonator and Lithoform Engine (Toph), Soul-Guide Lantern against Teval (Ezio).
6. **Cards without a row**: every pool card the engine does not model needs a concrete reason, by name.
7. **Forge games** (`data/cache/forge/runs/`, `gauntlet.sh`): today's list and the new one against the friends' average decks. Its AI plays combos badly and few games are possible: it can raise an alarm, it cannot decide.
8. Verdict: which changes stand, which fall, which need a new measurement. A finding goes back to the deck's agent, and the list is not promoted until it is closed.

## Phase A: early code check, while the search still runs (owner's OK, 2026-12-26 evening)
Only step 1, on the simulator as it is now. Steps 2 to 8 are phase B, on the delivered list; nothing of phase B is dropped because of phase A.
- READ ONLY: no simulator, list, log or program of `data/cache/optimality/<deck>/` is touched, nobody else's process is stopped, and no simulation is run (the processor is full; a unit check of a few seconds is the most allowed).
- First copy the current source files into `data/cache/optimality/review-<deck>/src/` and write their md5 sums and the time: the report is about that copy. A card whose code changes later is compared again in phase B.
- Scope, in this order: (a) every card in or out in the current best list and in the accepted changes of the logs; (b) the closest calls and the cards the search rejected although a player would expect them to be good: a card coded too weak
  is as serious as one coded too strong, and it never shows up as a winner; (c) today's other nonland cards; (d) the rest of the serious candidates of the pool.
- Oracle text is the authority (the pool file or the Scryfall data in `data/cache/`); Forge is the second opinion. Where Forge and Oracle differ, Oracle wins, and say so. A simplification that is declared in the code is a finding only if
  it can change a decision.
- Each finding: card, what the code does (file and line), what the card does (short quote), who is favored, size (decides / may decide / harmless), the smallest correct fix, and which finished measurements it could affect.
- Report: `data/cache/optimality/review-<deck>/code-review.md`, saved as it grows, with a table of every card compared (match / finding / not modelled), so that phase B knows exactly what is left. Never write "all checked" without the count.
- After a fix, the deck's agent measures again everything the card could affect; results from before and after a fix are never mixed.
