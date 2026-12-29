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
