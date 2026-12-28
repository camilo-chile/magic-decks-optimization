# Fire Lord Azula: optimality round, 2026-12-27

**Result: today's list (iteration 3.5) with one change: Solstice Revelations enters, Theater of Horrors leaves.**
W goes from 50.02 to **51.40: +1.38 [+1.28, +1.49]**. W is wins by turns 8 to 15 per 100 simulated games; it compares lists and is not a real win rate. Intervals are 99 %.
Lands 36, 99 cards and the commander. Consistency gate: PASS with 3 warnings. Bracket 4: PASS, 2 Game Changers (Entomb, Narset).

"Reversal off" below means the same games with no win and no loop through Narset's Reversal. Those lines are most of the simulated wins, and they favour digging, so every decision needed both readings.

## Against every earlier version (240,000 games each; W of the final list minus W of the version)
| Condition | W final | iteration 3.5 | iteration 3 | iteration 2 | iteration 1 | base |
|---|---|---|---|---|---|---|
| as measured | 51.40 | +1.38 [+1.28, +1.49] | +9.03 | +8.67 | +16.89 | +46.34 |
| threats 1.5 | 43.54 | +1.31 [+1.20, +1.42] | +8.32 | +7.70 | +14.46 | +40.71 |
| one turn faster | 41.92 | +1.22 [+1.11, +1.33] | +7.74 | +7.29 | +13.91 | +38.73 |
| Reversal off | 40.11 | +1.49 [+1.36, +1.62] | +7.37 | +8.09 | +13.78 | +35.15 |
| every combination off (information) | 26.47 | +0.88 [+0.73, +1.02] | +2.36 | +2.93 | +10.52 | +21.56 |
| Reversal off, threats 1.5 | 32.91 | +1.35 [+1.23, +1.48] | +6.56 | +7.15 | +11.50 | +30.02 |
| Reversal off, one turn faster | 31.82 | +1.23 [+1.11, +1.36] | +6.16 | +6.87 | +10.98 | +28.56 |

By pod, as measured, against iteration 3.5: wide +1.57, mid +1.36, control +0.87, friends +1.56.

## The change
| Test | Solstice Revelations for Theater of Horrors |
|---|---|
| As measured / threats 1.5x / one turn faster | +1.36 [+1.26, +1.47] / +1.33 / +1.26 |
| Returned alone, fresh seeds | +1.35 [+1.25, +1.46] |
| Reversal off | +1.48 [+1.34, +1.61] |
| Pilots | 12 of 12 |
- **Job:** draw. The list keeps 12 draw cards, the minimum of the plan.
- **Why it fits:** it is an instant, so Azula copies it: two cards or two spells for three mana, half paid by firebending, and once more from the graveyard late.
- **Why Theater leaves:** its cards can be played only in our own turn and after an opponent lost life, so the counterspells and redirects it exiles are lost.
- **Against the change:** we do not choose the card. It is cast free only when it costs less than the number of Mountains we have; otherwise it goes to the hand. A permanent that draws every turn leaves for a single spell, a kind of swap this engine likes.

## Last question: does haste pay for draw? (Hidden Footblade)

**It stays.** The list has four haste sources (Swiftfoot Boots, Haunted Cloak, Hidden Footblade, Expedite) and the plan asks for four; the expert called it the fifth because of Frostcliff Siege, which Ezio plays. The numbers favour the swap, so it is a disagreement.

| Swap | As measured | Threats 1.5x / one turn faster | Reversal off | Pilots |
|---|---|---|---|---|
| Ponder for Footblade | +0.93 [+0.82, +1.04] | +0.86 / +0.85 | +0.71 [+0.58, +0.83] | 12 of 12 |
| Ponder and Faithless Looting for Footblade and Chromatic Lantern | +1.11 [+0.95, +1.26] | +1.00 / +0.93 | +0.34 [+0.16, +0.51] | 12 of 12 |
| Ponder and Blazing Crescendo for Footblade and Ritual of Soot | +1.88 [+1.74, +2.02] | +1.85 / +1.58 | +1.58 [+1.42, +1.74] | 12 of 12 |
| Professor Zei for Footblade | +0.70 [+0.62, +0.78] | +0.61 / +0.53 | +0.51 [+0.42, +0.59] | not run |

Looting for the Lantern alone is only +0.16, and -0.39 with the Reversal off. The third row takes out one of two sweepers.

The engine models the instant-speed haste on a recast Azula, but the pilot casts her first and does not hold back the red mana. Logs of 4,000 games per list:

| | With Footblade | Ponder in its seat |
|---|---|---|
| Turns she came down and reached combat | 7,904 | 7,877 |
| She had haste | 559 (7.1 %) | 418 (5.3 %) |
| She waited a turn with no haste | 7,345 (92.9 %) | 7,459 (94.7 %) |
| Boots was the only source and she attacked | 222 | 194 |
| Cloak was the only source and she attacked | 93 | 122 |
| Footblade was the only source and she attacked | 110 | - |
| Expedite was the only source and she attacked | 83 | 66 |

Footblade was in hand with no red mana left in 436 of the waits. By the logs haste is scarce, not to spare.

## How many pieces each job wants (sweeps of the whole deck)
Net gain of one / two / three more pieces, after subtracting the same number of good cards of other jobs. 48,000 games per row.

| Job (pieces today) | As measured | Reversal off | One piece less, a good card of another job |
|---|---|---|---|
| draw (12) | +1.09 / +1.65 / +1.81 | +1.23 / +1.60 / +1.46 | +0.35 / +0.48 |
| spells worth copying (34) | +0.68 / +1.39 / +1.60 | +0.98 / +1.80 / +2.01 | +0.50 / +0.25 |
| ramp (10) | +0.32 / +0.01 / -1.01 | +0.23 / -0.14 / -0.69 | +0.26 / +0.22 |
| protection (12) | -0.59 / -0.82 / -1.77 | -0.38 / -0.36 / -1.36 | +0.68 / +0.69 |
| haste (4) | no free card / no free card / no free card | no free card / no free card / no free card | +0.89 / +0.81 |
| team evasion (3) | -0.78 / -1.20 / no free card | -0.66 / -1.22 / no free card | +1.15 / +1.21 |
| answers (14) | +0.02 / -0.36 / -1.04 | +0.07 / -0.34 / -1.04 | +0.72 / +0.58 |
| payoffs (9) | -0.68 / -1.71 / -2.18 | -0.51 / -1.25 / -1.68 | +0.15 / +0.76 |

Mana keepers (Electro, Ozai, Horizon Stone, The Last Agni Kai), 0 to 4 of them, against today's list with 3:
| Free seats hold | As measured | Reversal off |
|---|---|---|
| Good cards of other jobs | +2.36 / +1.83 / +1.28 / +0.89 / +0.30 | +0.60 / +0.59 / +0.36 / +0.53 / +0.50 |
| Blank cards | -0.60 / -0.33 / -0.06 / +0.18 / +0.30 | -1.84 / -1.24 / -0.66 / -0.07 / +0.50 |

Each keeper adds against a blank. With the Reversal off, keeping three costs nothing clear. With no keeper she loses 0.79 firebending mana per attack, with one 0.01.

**Four cautions**
1. Almost any good card in the seat of Haunted Cloak, Hidden Footblade or Theater of Horrors gives +0.6 to +1.2: the engine gives haste and evasion Equipment almost no value.
2. The same holds for answers and protection. No sweep was used to go below a minimum of the plan: they show no gain from more pieces and cannot prove that fewer is right.
3. The random good cards are mostly draw and digging, which works against every other job in the table.
4. The best draw entrants after Solstice Revelations are Escape Detection and Cathartic Reunion; the blind expert says out to both, so they are disagreements.

Three ceilings (a gift in every game): haste +0.73 as measured and +0.42 with the Reversal off; cannot be blocked +2.67 / +2.98; cannot be removed +19.35 / +16.19.

## Cards in the list whose rival measured better
The number would replace them; another fixed check keeps them. Gain = the rival in its seat, as measured / Reversal off.

**Answers.** The deck needs them to live to its combat and to move blockers. The simulator's opponents play few cards that must be answered at once, so it pays an answer too little: removing all removal costs only 1.01. The number of answers stays as today.

| Card | Best rival | Gain | What keeps it |
|---|---|---|---|
| Mana Leak | Cathartic Reunion | +1.21 / +0.51 | minimum: counterspells (instant) 3 of 4; expert in |
| Imprisoned in the Moon | Bender's Waterskin | +1.18 / +1.08 | minimum: spot removal, all 6 of 7 |
| Aether Gale | Cathartic Reunion | +1.14 / +0.74 | minimum: wipe 1 (minimum 2), team_evasion 3 (minimum 4) and wipes 1 of 2 |
| Ritual of Soot | Notion Rain | +0.99 / +0.36 | minimum: wipe 1 (minimum 2) and wipes 1 of 2 |
| Terminate | Notion Rain | +0.98 / +0.53 | minimum: spot removal, instant 5 of 6 and spot removal, all 6 of 7; expert in; 23 % of real decks |
| Chaos Warp | Notion Rain | +0.94 / +0.23 | minimum: spot removal, instant 5 of 6 and spot removal, all 6 of 7; expert in; 29 % of real decks |
| Bitter Triumph | Notion Rain | +0.91 / +0.45 | minimum: spot removal, instant 5 of 6 and spot removal, all 6 of 7; expert in |
| Kolaghan's Command | Cathartic Reunion | +0.79 / +0.47 | minimum: spot removal, instant 5 of 6 and spot removal, all 6 of 7; expert in |
| Amphibian Downpour | Notion Rain | +0.77 / +0.27 | minimum: spot removal, instant 5 of 6 and spot removal, all 6 of 7; expert in |
| Swan Song | Cathartic Reunion | +0.70 / +0.42 | minimum: counterspells (instant) 3 of 4; expert in; 23 % of real decks |
| Negate | Ponder | +0.59 / +0.47 | minimum: counterspells (instant) 3 of 4; expert in; 19 % of real decks |

**Protection and haste.** Azula dies more than once a game, and a deck in which she could never be removed would gain 19 points of W. The engine pays the single pieces little, so the counts stay as today. Haste is at its minimum of four, and she still waits a turn in 93 % of her arrivals.

| Card | Best rival | Gain | What keeps it |
|---|---|---|---|
| Haunted Cloak | Cathartic Reunion | +1.25 / +0.76 | minimum: haste 3 (minimum 4) and team_evasion 3 (minimum 4); expert in |
| Hidden Footblade | Cathartic Reunion | +1.15 / +0.89 | minimum: haste 3 (minimum 4) |
| Champion's Helm | Cathartic Reunion | +1.02 / +0.68 | minimum: protection, all 6 of 7 |
| Redirect | Bender's Waterskin | +0.89 / +0.87 | minimum: protection, instant 3 of 4 and protection, all 6 of 7 |
| Swiftfoot Boots | Bender's Waterskin | +0.86 / +1.18 | minimum: haste 3 (minimum 4) and protection, all 6 of 7; expert in; 55 % of real decks |
| Redirect Lightning | Bender's Waterskin | +0.67 / +0.74 | minimum: protection, instant 3 of 4 and protection, all 6 of 7; expert in; 46 % of real decks |
| Return the Favor | Notion Rain | +0.55 / -0.91 | minimum: protection, instant 3 of 4 and protection, all 6 of 7; expert in |

**Owner-proven.** The owner has proven them in play. The draw spell that beats them gains much less with the Reversal off, because it is paid mostly for digging to that line. They leave only on the owner's word.

| Card | Best rival | Gain | What keeps it |
|---|---|---|---|
| Horizon Stone | Cathartic Reunion | +1.04 / +0.67 | owner-proven. The mana keepers are a job of their own, and each keeper adds against a blank (this one 0.19 / 0.19). The number would replace it with a draw spell: a true disagreement |
| Ozai, the Phoenix King | Cathartic Reunion | +1.00 / +0.13 | owner-proven |
| Electro, Assaulting Battery | Cathartic Reunion | +0.89 / +0.29 | owner-proven |
| Propaganda | Cathartic Reunion | +0.86 / +0.46 | owner-proven |

**Other.** Each one holds a line of the plan at its minimum (ramp, cost reducers, a way past blockers), or is wanted by both the expert and the real decks.

| Card | Best rival | Gain | What keeps it |
|---|---|---|---|
| Rogue's Passage | Island | +0.65 / +0.34 | minimum: team_evasion 3 (minimum 4); 33 % of real decks |
| Nightscape Familiar | Cathartic Reunion | +0.61 / -0.07 | minimum: ramp 8 (minimum 9), defense_while_tapped 3 (minimum 4) and cost_reducers 1 (minimum 2); expert in; 42 % of real decks |
| Electrodominance | Energybending | +0.51 / -0.13 | expert in; 55 % of real decks |

## Cards out that measured +0.20 or more
Each in its best seat that keeps the minima of the plan. Seats that break one are in `disagreements.json`.

| Card | Seat | As measured | Reversal off | Why it is out |
|---|---|---|---|---|
| Experimental Augury | Electrodominance | +0.99 [+0.88, +1.10] | +0.64 | contested: Kilo |
| Black Market Connections | Electrodominance | +0.72 [+0.60, +0.84] | +0.90 | contested: Ezio |
| Diabolic Tutor | Electrodominance | +0.72 [+0.59, +0.84] | +0.12 | contested: Ezio |
| Cathartic Reunion | Electrodominance | +0.65 [+0.53, +0.76] | +0.48 | expert says out |
| Bender's Waterskin | Chromatic Lantern | +0.48 [+0.41, +0.55] | +0.63 | under the mark of 0.50 |
| Notion Rain | Electrodominance | +0.45 [+0.34, +0.56] | +0.17 | under the mark of 0.50, expert says out |
| Ponder | Electrodominance | +0.44 [+0.32, +0.56] | -0.07 | under the mark of 0.50 |
| Spire of Industry | Fire Nation Palace | +0.44 [+0.36, +0.52] | +0.19 | contested: Kilo |
| Energybending | Electrodominance | +0.43 [+0.33, +0.53] | +0.22 | under the mark of 0.50, expert says out |
| Escape Detection | Electrodominance | +0.42 [+0.32, +0.53] | +0.24 | under the mark of 0.50, expert says out |
| Faithless Looting | Electrodominance | +0.41 [+0.29, +0.53] | -0.48 | under the mark of 0.50 |
| Blazing Crescendo | Electrodominance | +0.40 [+0.30, +0.50] | +0.21 | under the mark of 0.50 |
| Waterbending Lesson | Electrodominance | +0.40 [+0.27, +0.52] | -0.34 | under the mark of 0.50, expert says out |
| Rumble Arena | Fire Nation Palace | +0.39 [+0.30, +0.48] | +0.34 | under the mark of 0.50, expert says out |
| Underground River | Fire Nation Palace | +0.38 [+0.29, +0.46] | +0.07 | contested: Ezio |
| Cryogen Relic | Electrodominance | +0.35 [+0.25, +0.46] | +0.16 | under the mark of 0.50, expert says out |
| Seat of the Synod | Fire Nation Palace | +0.34 [+0.26, +0.42] | +0.08 | contested: Kilo |
| Insight Engine | Electrodominance | +0.33 [+0.22, +0.44] | +0.20 | contested: Kilo |
| Wayfarer's Bauble | Rakdos Signet | +0.32 [+0.21, +0.44] | +0.18 | contested: Toph |
| Glimpse the Cosmos | Electrodominance | +0.32 [+0.21, +0.43] | +0.03 | under the mark of 0.50, expert says out |
| Relic of Legends | Chromatic Lantern | +0.31 [+0.23, +0.38] | +0.38 | contested: Ezio |
| Neonate's Rush | Electrodominance | +0.29 [+0.19, +0.39] | +0.10 | under the mark of 0.50, expert says out |
| Eagle Vision | Electrodominance | +0.29 [+0.19, +0.39] | -0.01 | contested: Ezio |
| Abstergo Entertainment | Fire Nation Palace | +0.27 [+0.19, +0.35] | +0.31 | contested: Ezio |
| Fellwar Stone | Izzet Signet | +0.26 [+0.14, +0.38] | +0.06 | contested: Ezio |
| Thriving Moor | Fire Nation Palace | +0.24 [+0.16, +0.33] | -0.02 | under the mark of 0.50, expert says out |
| White Lotus Hideout | Fire Nation Palace | +0.24 [+0.16, +0.32] | +0.23 | under the mark of 0.50, expert says out |
| The Mycosynth Gardens | Fire Nation Palace | +0.24 [+0.16, +0.32] | +0.15 | contested: Kilo |
| Ice Tunnel | Fire Nation Palace | +0.22 [+0.14, +0.31] | -0.09 | under the mark of 0.50, expert says out |
| Dimir Locket | Chromatic Lantern | +0.21 [+0.14, +0.28] | +0.23 | under the mark of 0.50, expert says out |
| Temple of Epiphany | Smoldering Marsh | +0.20 [+0.07, +0.34] | -0.02 | under the mark of 0.50 |

**Unleash Fury: no.** Its best legal seat gives -0.75 [-1.05, -0.44], and -0.51 with the Reversal off. It doubles her power against one player and waits in hand whenever she is not attacking.
**Mindslaver:** -0.74 [-1.05, -0.43]. The owner played it and disliked it, so it never enters on a number.

## Draw is short, and no block pays for it
The sweep says 14 draw cards help in both conditions (15 as measured); the list has 12. Blocks of draw cards were measured in the seats that no fixed check protects.

| Block | Seats | As measured | Reversal off |
|---|---|---|---|
| Ponder, Faithless Looting | Godo, Helm of the Host | +0.60 [+0.44, +0.76] | -2.09 |
| Faithless Looting, Escape Detection | Godo, Helm of the Host | +0.68 [+0.53, +0.83] | -1.82 |
| Ponder, Blazing Crescendo | Godo, Entomb | -2.16 [-2.32, -2.00] | -3.90 |
| Cathartic Reunion, Waterbending Lesson | Godo, Entomb | -1.91 [-2.08, -1.75] | -3.99 |
| Ponder, Blazing Crescendo | Helm of the Host, Entomb | -2.48 [-2.66, -2.31] | -4.80 |
| Ponder, Waterbending Lesson | Helm of the Host, Entomb | -2.44 [-2.62, -2.26] | -4.95 |
| Ponder, Blazing Crescendo, Faithless Looting | Godo, Helm of the Host, Entomb | -1.15 [-1.33, -0.97] | -3.73 |
| Cathartic Reunion, Escape Detection, Waterbending Lesson | Godo, Helm of the Host, Entomb | -0.90 [-1.08, -0.72] | -3.25 |

Cost of the seats (a blank in them): Godo 1.23 / 2.99, Helm of the Host 1.54 / 3.81, Entomb 2.85 / 2.39. **The blocks in the seats of Godo and Helm pass the mark as measured, but they lose about two points with the Reversal off**, and those two cards are the win route that goes through combat. So no block enters. The seats where draw would pay are answers, haste and owner-proven cards.

## Three cards the blind expert calls "out" and stay
| Card | A blank in its seat costs | Best rival | Reason |
|---|---|---|---|
| Entomb | 2.81 / 2.25 | Bender's Waterskin -1.62 / -1.17 | For one mana it puts Mystical Teachings in the graveyard; the flashback is copied in her attack and finds two instants of a line. The expert saw only reanimation |
| Canyon Slough | 0.88 / 0.83 | Evolving Wilds -0.00 / -0.12 | 36 lands are needed, and most must give two of her colours. The expert is right that it is always tapped; no other land gains more than 0.20 |
| Horizon Stone | 0.19 / 0.19 | Cathartic Reunion +1.04 / +0.67 | Owner-proven. Each mana keeper adds against a blank, this one little. **True disagreement**: the number prefers a draw spell |

## Permanents that would leave for a draw spell
Listed apart as ordered. On the number these permanents would leave for a draw spell; only Theater of Horrors does. As measured / Reversal off.

| Permanent | Draw spell | Change |
|---|---|---|
| Haunted Cloak | Cathartic Reunion | +1.25 / +0.76 |
| Hidden Footblade | Cathartic Reunion | +1.15 / +0.89 |
| Champion's Helm | Cathartic Reunion | +1.02 / +0.68 |
| Propaganda | Cathartic Reunion | +0.85 / +0.26 |
| Horizon Stone | Ponder | +0.81 / +0.36 |
| Amphibian Downpour | Notion Rain | +0.77 / +0.27 |
| Ozai, the Phoenix King | Waterbending Lesson | +0.66 / -0.25 |
| Nightscape Familiar | Cathartic Reunion | +0.61 / -0.07 |
| Electro, Assaulting Battery | Ponder | +0.57 / -0.16 |


## Model and gates
C++ engine of whole games with three opponents, in four pods: wide, mid, control and the owner's friends (Krenko, Ghyrson, Niv-Mizzet and Teval profiles). W = 0.6 x the mean of the first three + 0.4 x friends. Paired seeds, 639 unit checks passed, engine frozen before the run.

| Gate (120,000 games) | Result | |
|---|---|---|
| No removal | -1.01 | pass |
| No protection or counterspells | -3.31 | pass |
| No card draw | -25.58 | pass |
| Six lands fewer, ten random cards, iteration 3 | all clearly lower | pass |
| **Six lands more** | -5.73 / +0.37 / -0.15 / -1.01 / -17.10 / -8.43 | **FAIL: 2 of 6 draws do not lose** |

With the Reversal off the last gate passes in all six draws (-1.12 to -20.63). No land count was changed.
Azula's deaths in 1,000 games: 706 by spot removal, 314 by sweepers, 179 in blocks, 40 other. Four stricter attack rules were tried; the best gives +0.02, so the pilot is sound there.

## Limits
- **One gate fails** (above).
- **About nine of ten simulated wins come from the Narset's Reversal lines** (44.95 of W 50.11 before the change). With every combination off, the final list still beats iteration 3.5 by +0.88 [+0.73, +1.02].
- The engine underpays answers, protection, haste and evasion. The pilot was tuned with the Reversal line on.
- Only 7 of the 63 nonland cards could leave by the rules fixed beforehand: answers, owner-proven cards, cards the expert calls "in" and cards in 15 % or more of the real decks stay unless every check agrees. So this is the best list that those rules allow, not the best list the simulator can find.
- `check_verdicts.py evidence` reports the rows of the section "Cards in the list whose rival measured better": they gain without the 12 pilots test, and another check keeps them.
- 11 cards are played badly or in part by the engine and could not enter: Nebelgast Herald, Karn's Sylex, Intruder Alarm, Ember Island Production, Dimir Spybug, Orvar, Liquimetal Coating, Zuran Orb, Meteor Sword, Swampsnare Trap, Tranquilize. The use notes are mostly counts and digests; few whole games were read by hand.
- Pool cards that the engine does not model are in `data/cache/optimality/azula/unmodelled.txt`, each with a reason. Deadeye Navigator and Cryogen Relic are declared blind.
- **Not measured, the time limit came first:** the packages, and the separate table of permanents against draw spells (the one above comes from the rows of the cards). The gates were run on today's list, not on the final one.
- Opponents are rates, not players: no politics and no bluffs.