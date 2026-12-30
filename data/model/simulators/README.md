# Deck simulators

One simulator per deck (C++17), frozen as they were when iteration 3.5 closed (2026-12-28). Each plays its own deck against four
kinds of table: wide, mid, control and the friends' pod (Teval, Ghyrson Starn, Niv-Mizzet, Krenko).

- **Score W:** games won by turns 8 to 15 per 100 simulated games, average; 0.6 generic tables plus 0.4 friends' pod.
- It compares versions of ONE deck. It is not a real win rate, and two decks cannot be compared (each has its own model).
- Only the cards written in `<deck>/cards.h` exist for the simulator: a new card has to be modelled and tested first.
- `<deck>/STATUS.md` is the work log of each model: tuning, sanity gates, known limits.

| Step | Command (from the project root unless noted) |
|---|---|
| 1. Build (once per clone or after a change; Microsoft C++ Build Tools 2022) | `python data/model/simulators/build.py` |
| 2. Score of the final list and the earlier ones | from this folder: `python close/levels.py <deck> <threads> [games]` |
| 3. Every serious outside card in the final list | `python data/model/simulators/close/recheck_final.py <deck> <threads>` |
| 4. Seats that nobody defends against every credible outside card (needs step 3) | `python data/model/simulators/close/contest.py <deck> <threads>` |

`<deck>` is `ezio`, `toph`, `azula` or `kilo`. The lists come from `decks/phase2/`. Programs, temporary files and results are ignored by
version control (`.gitignore`). Checked on 2026-12-28: a fresh build gives the same results as the programs used in iteration 3.5
(three swaps per deck, same seeds). The results of that iteration stay in `data/cache/optimality/` on the owner's PC.

Added on 2026-12-28: Dal R'El, Augment Orphan (Toph) and Lwaxana Troi, Charming Guest (Toph and Azula), with their tests. Every other card plays as before.
The combo pieces of a list are also measured alone, with their partners replaced by normal cards: `close/alone.py`, results in
`decks/phase2/optimal/<slug>.combo-alone.json`, checked by `scripts/check_verdicts.py combos <slug>`.

## The table: the four decks against each other
`table/` puts the four engines in one program, for the tournament of the final decks (2026-12-28).

- Each engine plays its own turn as always, against "shadow" opponents that copy the state of the three real players; what changes in a
  shadow (life, creatures, permanents) is then applied to the real player, who may answer with the protection of its own deck.
- `python data/model/simulators/table/build.py`, then `python data/model/simulators/table/run.py`: 240,000 games over the 24 seat orders
  and three control runs of 48,000 (no answers, twice the answers, no attack taxes), about one minute at 10 threads. It writes
  `data/model/dashboard/tournament.json`; `python scripts/dashboard_tournament.py` turns it into the rows of the dashboard.
- Duels: `python data/model/simulators/table/duels.py` plays the six pairs alone (40,000 games each, about 15 seconds) and writes
  `data/model/dashboard/duels.json`. The pilots are built for pods, and in a duel the first player also draws on turn one.
- One game turn by turn: `table.exe .. trace SEED GAME [DECK_A DECK_B]` from `table/`.
- Rivals' creatures carry their real mana value (2026-12-29: it was guessed from power and toughness, so an X wipe killed the wrong ones).
- Unlike W, these percentages do compare the four decks, but as an estimate only: each pilot is its own model, nobody plays the full rules, there is
  no politics (nobody gangs up on the leader), and the static effects of Drannith Magistrate and Narset on the other decks are not played.

Result: Azula 42.1 %, Ezio 28.5 %, Toph 20.8 %, Kilo 8.6 %; the order is the same in the three control runs.
