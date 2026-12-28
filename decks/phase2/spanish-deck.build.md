# Kilo, Apogee Mind: Spanish deck, iteration 3.5 build notes (2026-12-25/26, Opus 5.6 high)

> **Read this first (2026-12-27).** The list that is played is the one of the LAST section, "Final list of the optimality round"; every earlier section is history. The sections before "Final list" describe the ideal draft in `iter35/ideal/`, not the list that is played. The play guide is written from
> the `.txt`, the `.plan.json` and the "Final list" section, never from the older sections.

Files: `spanish-deck.txt` (the list), `.blind.txt` (saved before today's deck was opened), `.plan.json`, `.verdicts.json` and `.verdicts.md`.

| Check | Result |
|---|---|
| `check_verdicts.py check` | PASS, 0 problems (199 pool cards: 83 in, 116 out, 78 of them argued by hand) |
| `plan_density.py` | PASS, 0 failures, 1 warning (section 6) |
| `check_phase2_bracket.py` | PASS: floor 1, target 4, 0 Game Changers, 0 review items. Bracket 4 opens nothing here: the pool has no Game Changer, no extra-turn card and no two-card infinite |

## 1. Profile and plan
**Plan in one sentence.** Tap Kilo once a round, at home whenever possible, to proliferate the counters of about twenty rocks and engines, turn them into mana and cards, and close against the whole table with the first closer found.

- Kilo multiplies, he does not win: dependence "enabler". Eleven other cards proliferate, double or copy it, and every closer works without him.
- Archetype: counters plus artifacts. Backup: the same artifacts attack.
- Numbers: 62 nonland, 37 lands; average mana value 3.26 (3.16 before Torrential Gearhulk); curve 0: 2, 1: 6, 2: 13, 3: 18, 4: 13, 5: 3, 6: 3, 7: 3, 10: 1; 35 artifact spells and 4 artifact lands; 24 creatures, 15 of them artifacts; 12 instants, 6 sorceries.

## 2. Tapping and untapping Kilo
| Way to tap him | Speed | What the tap pays | Ruling relied on (Scryfall) |
|---|---|---|---|
| Attack | combat | damage, Alibou, Long-Range Sensor | his Oracle text; haste |
| Relic of Legends | instant | one mana of any color | 2022-09-09: may tap a legend with summoning sickness |
| Inspirit; Uthros Research Craft | sorcery | three charge counters (his power) | Kilo 2025-07-25: the proliferate resolves BEFORE the station counters arrive |
| Universal Surveillance, Organic Extinction, Kappa Cannoneer | when cast | {1} by improvise: he is an artifact | improvise taps an untapped artifact; sickness does not matter, it is not a {T} cost |
| Waterbending Lesson | when cast | {1} of the waterbend | 2025-10-02: untapped creatures or artifacts, sick or not |

- Seven outlets besides attacking; Trophy Mage finds three of them (Relic, Inspirit, Uthros).
- Tapping an attacking creature does not remove it from combat, but a tapped Kilo does not become tapped again.
- **Untappers: none** except my untap step, now that North Pole Patrol leaves. So he gives one trigger a turn cycle, and more only by copying it (Strionic Resonator {2}, Lithoform Engine {2}) or doubling it (Tekuthal). The Patrol gave a second tap only with a second outlet free and after surviving a turn.

## 3. Win lines, from a normal board
Normal board on turn 8 in my model (median): 10 mana, 8 artifacts, 18 counters. With Kilo removed twice: 8 mana, 6 artifacts, 9 counters.

| Closer | Normal board | Kilo removed twice | Plus a creature wipe |
|---|---|---|---|
| Darksteel Reactor (20 counters) | cast turn 6, wins turn 12 | turn 13 | turn 14 |
| Lux Artillery (30 counters, 10 to each opponent a turn) | first 10 on turn 10, third on turn 12 | 11 and 13 | 12 and 14 |
| Depthshaker Titan | turn 8, about 47 trample damage before blocks | 38 | 26 |
| Cyberdrive Awakener | turn 8, about 24 flying | 18 | 12 |
| Kappa Cannoneer | cast turn 7; 9, 13, 17 unblockable | slower growth; it needs an artifact each turn | dies to the wipe; ward does not stop it |
| Alibou | 3 to 5 at any target each attack | 2 to 4 | 1 to 2 |
| Reckless Fireweaver | about 5 to each opponent by turn 9 | same | dies |

- No single number kills three players at 40 at once: Titan and Awakener end one player, or two weakened ones. The Reactor is the one closer that ignores life and board.
- A funnel on the Reactor (Deepglow Skate, Moxite Refinery) saves up to one turn, not three.
- Depthshaker: the permanents it animates are sacrificed at the next end step. Target spare rocks and artifact lands, never the engines, unless the attack kills.
- Loyal Inventor puts any closer on top; draw it with Etched Oracle, Insight Engine or Jhoira the same turn.
- **What we lose:** Lux Artillery + Crystalline Crawler + Meticulous Excavation, the only infinite of the pool. It came up in about 2 % of model games and Etherium Sculptor breaks its mana.

## 4. Mana
| | White | Blue | Red |
|---|---|---|---|
| Land sources (Exotic Orchard counted 0.75) | 18.75 | 18.75 | 17.75 |
| Colored pips in the spells | 13 | 29 | 12 |

- 37 lands: 21 nonbasic, 7 Island, 5 Plains, 4 Mountain. Three always enter tapped (Rustvale Bridge, Mystic Monastery, Path of Ancestry); one is colorless (Karn's Bastion) and The Mycosynth Gardens needs {1} to filter. Twelve ramp cards, two of them cost reducers.
- Kilo on curve, same model for both lists: played as early as possible, turn 3 in 59 %, turn 4 in 84 %, turn 5 in 92 % of games (today's deck the same). When the model spends mana on rocks and removal first: 42 % and 75 % (today 44 % and 76 %). Today's notes say 81 % on turn 3 with another method (kept hands only), so do not compare across notes.
- Mana outside the identity is legal: Spire, Gardens, Pentad Prism and the "any color" rocks give a fourth or fifth color to Etched Oracle and Crystalline Crawler.

## 5. Mulligan and play pattern
- Keep 3 to 5 lands with a play by turn 3, or 2 lands with Sol Ring, Signet, Prism or Chalice. 82 % of hands are keepable within two looks. Ship slow hands of closers.
- Turns 1 to 3: rock, then Kilo, or a counter engine first when nothing carries counters yet. A proliferate with no counter on the table is wasted.
- Turns 4 to 6: Insight Engine, Uthros, Inspirit, Conductor. Kilo stays home: Relic or a station. He attacks only an open player.
- Turns 7 on: one closer at a time, with Swan Song, Negate or Ripples up. Keep a second closer in hand against wipes. Spare mana goes to Insight Engine, Zuko's {3} and Strionic.
- **Eight goblins and two big creatures.** Do not attack on the ground. Organic Extinction leaves only my artifacts; Starfall Invocation returns Kilo or a closer. Without a wipe: the Reactor, Lux Artillery, the Awakener in the air, exile spells for the two big ones, Alibou's shots.
- **After a wipe.** Rocks and noncreature engines stay. Wake the Past brings back artifacts, Emry one a turn. An artifact wipe is the real danger: Inspirit at eight counters, Ripples, Swan Song, Negate.

## 6. Gate warning
"13 cards are bad when drawn at some point (maximum 12)." The thirteenth is Torrential Gearhulk, which I tagged honestly as bad early. I accept it: four of the expensive cards are paid by tapping artifacts or get cheaper with them, the list has 49 mana cards, and the model shows no loss in Kilo's turn. If the reviewer disagrees, Hangarback Walker returns in its place and the warning goes away.

## 7. Changes against today's deck
Eight spells and two lands. Reasons in `.verdicts.md`.

| Out | In | Margin |
|---|---|---|
| Tranquilize | Path to Exile | clear |
| Titan Forge | Swan Song | clear |
| Barrels of Blasting Jelly | Etherium Sculptor | clear |
| Chromatic Star | Zuko, Exiled Prince | clear |
| North Pole Patrol | Loyal Inventor | clear |
| Meticulous Excavation | Depthshaker Titan | clear |
| Resourceful Defense | Wake the Past | slight |
| Hangarback Walker | Torrential Gearhulk | slight |
| Island | Battlefield Forge | slight |
| Plains | Skycloud Expanse | slight |

**Function by function** (each plan file's own tags, so read small differences with care):

| Function | Today | New | What pays for a drop |
|---|---|---|---|
| counter sources | 23 | 21 | fewer slow ones (Titan Forge) |
| ways to tap Kilo | 10 | 9 | the Patrol; Relic and the stations stay |
| through a wide board | 13 | 11 | the new count is stricter; Depthshaker Titan comes in |
| through big creatures | 16 | 14 | Patrol and Tranquilize out, Path in |
| draw | 10 | 11 | |
| protection | 4 | 6 | |
| tutors | 1 | 2 | the first that finds a closer |
| ramp | 13 | 12 | Sculptor replaces Barrels |

Spot removal at one or two mana and instant speed goes from three to four cards.

## 8. Model result
40,000 games per list against three modelled opponents (spot removal, wipes, counterspells, blockers; my assumptions, not data).

| List | Table dead by turn 10 | turn 12 | turn 14 |
|---|---|---|---|
| Today | 5.4 % | 16.8 % | 30.4 % |
| New | 7.7 % | 23.1 % | 41.0 % |
| New, four scarce copies replaced | 7.5 % | 23.2 % | 41.3 % |
| New, ten scarce copies replaced (worst case) | 7.6 % | 22.5 % | 39.7 % |

- It gives **no credit** to my own removal or to a recast by Gearhulk, so it cannot price Path, Swords or Gearhulk. Those are judgment. Differences under about one point are ties, whatever the sample.
- Largest single gains by turn 14: Loyal Inventor +2.9, Wake the Past +2.6 to +3.5, Depthshaker Titan +2.6.

## 9. The owner's cards
| Card | Verdict | Reason in short |
|---|---|---|
| Commander's Sphere | IN | casts Kilo from hands missing a color; ties Mind Stone in kills and wins on turn-4 Kilo |
| Alibou, Waterbending Lesson, Loyal Inventor | IN | repeat damage; three cards and a tap; finds a closer |
| Torrential Gearhulk | IN, slight | my first verdict left it out and its case won (section 10) |
| Coastal Piracy | OUT | my creatures stay home; Insight Engine and Jhoira draw without combat |
| Propaganda, Ghostly Prison | not in the Spanish pool | |
| Aether Gale | OUT | Organic Extinction kills what Gale only returns |
| Arbaaz Mir | OUT | Reckless Fireweaver also counts tokens |
| Evie Frye, Cathartic Reunion, Fall of the First Civilization, Sokrates | OUT | they swap cards or help an opponent; the Saga's last chapter wrecks my board |
| Hookblade, Overpowering Attack, Embodiment of Fury | OUT | they need a creature that connects or land drops; the Awakener and the Titan lift the whole team |

## 10. The ten weakest against the ten strongest left out
| In | Challenger | Turn-14 kills | Result |
|---|---|---|---|
| Hangarback Walker | Torrential Gearhulk | equal | **changed**: the tie ignores the recast of Swords, Path, Warp or Thirst |
| Reckless Fireweaver | Pull from Tomorrow | +1.4 | closest call. Fireweaver stays: it is the one cheap source of damage that ignores blockers, and Universal Surveillance does Pull's job |
| Volt Charge | Arbaaz Mir | +1.1 | stays: the model gives its three damage no value |
| Commander's Sphere | Mind Stone | +0.2 | stays: Kilo by turn 4 falls 1.3 points without it |
| Coretapper | Contentious Plan | +0.2 | tie, today's card stays |
| Phyrexian Metamorph | Angel of the Ruins | +0.5 | tie; the Metamorph costs three and copies the best artifact |
| Strionic Resonator | Planetarium of Wan Shi Tong | -0.2 | stays |
| Moxite Refinery | Coastal Piracy | -0.7 | stays |
| Lithoform Engine | Threefold Thunderhulk | -0.9 | stays |
| Wake the Past | Resourceful Defense | -2.8 | stays |

Rows measured with 20,000 games (40,000 for the first two). Swan Song against Narset's Reversal and Organic Extinction against Aether Gale were argued on text only.

## 11. Scarce copies (Spanish only)
| Card | Who else holds the Spanish copy | What it adds here | Spanish fallback | Still stronger than today with it? |
|---|---|---|---|---|
| Path to Exile | Toph (1 copy) | a one-mana instant exile; the largest loss of the four, by judgment | Tranquilize | yes |
| Swan Song | Azula (1) | the cheapest shield for a closer | Contentious Plan (free), or Titan Forge | yes; shields fall to Negate and Ripples |
| Torrential Gearhulk | Azula (1) | slight | Hangarback Walker, no measurable loss | yes |
| Battlefield Forge | Toph (Spanish); Ezio has the English one | about one point of Kilo on turn 4 | Island | yes |

- With all four fallbacks: 41.3 % against today's 30.4 %. **This deck needs none of the four to beat today's.**
- Spanish copies Kilo plays today that others may ask for, with fallbacks: Swords to Plowshares (3 owned, all in decks): Rowdy Snowballers. Fateful Absence (2): Sandbenders' Storm. Negate (2): Titan Forge. Thirst for Knowledge (2): Cathartic Reunion. Soul-Guide Lantern (2): Chromatic Star. Rugged Prairie (2): Mountain.
- Losing those six too keeps 39.7 % in the model, but the model does not see removal. In a real pod I would not give up Swords, Absence and Path together: that leaves Dispatch as the only cheap answer to a big creature.
- With one Spanish copy that Kilo holds and English copies for the others: Sol Ring, Arcane Signet, Everflowing Chalice, Commander's Sphere, Shivan Reef, Sulfur Falls, Glacial Fortress, Cascade Bluffs, Path of Ancestry, Waterbending Lesson, Airbending Lesson. Leave these here, he has no other version he can play.
- Free today, in no deck: Depthshaker Titan, Etherium Sculptor, Wake the Past, Loyal Inventor, Zuko, Skycloud Expanse, Contentious Plan.
- Tokens: Loyal Inventor, Zuko, Wake the Past and Gearhulk make none; the Thopter that Walker needed is no longer wanted. The rest is as today.

## 12. Honest power estimate
Today's notes put the deck at 5.6 to 6.0 in real power. I expect the new list about half a point higher, because it finds a closer more often and protects it better. Confidence medium-low: no game has been played, and the model rests on my own assumptions. Its ceiling is the Spanish pool: closing on turns 10 to 14 is slow for Bracket 4, and a fast combo table beats it.

## 13. Triage corrections
- Promoted from "no": Zuko, Exiled Prince (now in the list), Planetarium of Wan Shi Tong (the note "more mana per scry" was false: it is {1}), Goblin Bombardment, Enter the Enigma, Astral Wingspan, Thrill of Possibility, Chromatic Star, Barrels, Meticulous Excavation, Planar Cleansing, Katara, Escarpment Fortress, Towering Viewpoint, Settlement Blacksmith, Firebender Ascension. They have full verdicts.
- The other 38 "no" rows were read against the Oracle text and stand.

## 14. Sources
Scryfall Oracle text and rulings (read 2026-12-25), Commander Spellbook API (every combo inside the pool), EDHREC data for Kilo, the project's deckbuilding skill, research notes and play reviews. Models: `sim.py`, `fin.py`, `war.py` in the session scratchpad, not kept in the repository.

## After the sharing (2026-12-26)

The list above was the ideal draft (kept in `iter35/ideal/`). The real list, with the Spanish copies left after the sharing (`allocation.md`):

- Lost to Azula: Swan Song, Torrential Gearhulk. Lost to Toph: Reckless Fireweaver, Battlefield Forge. In their place: Contentious Plan, Hangarback Walker, Titan Forge, an Island.
- Skycloud Expanse goes back to a Plains (level in the model), so the lands are those of iteration 3.
- Kept: Path to Exile, Insight Engine, Relic of Legends.
- Same model as before: table dead by turn 14 in 41 of 100 games, level with the draft (41); iteration 3 gives 31. Without Insight Engine it falls to 36, the reason it stays here.
- Cards that are bad when drawn: 12, the maximum (13 in the draft).
- Every one of the 99 cards has a Spanish copy left after the other three decks take theirs (checked by script).
- Gate: PASS with one note: Lux Artillery is alone in its win route now that Fireweaver is gone. Bracket check PASS.
- Judgment: clearly stronger than iteration 3: a tutor for closers, one more closer, one more cheap instant answer.

## Final list (step 5b, 2026-12-26)

- Path to Exile and Relic of Legends went to Ezio; Tranquilize and Chromatic Star, both in today's deck, stay.
- Reviewer's corrected model with opponents that attack, table dead by turn 14: 30.4 of 100 games; iteration 3 has 25.1. The first claim (41 against 31) came from a model that miscounted some costs.
- What is lost with the Relic: tapping Kilo at instant speed. The stations of Uthros and Inspirit tap him every turn. First card to add if he needs an outlet: Brute Suit.
- Kilo arrives by turn 4 in about 80 games of a hundred, against 84 in iteration 3; no free land or rock fixes it.
- With Etherium Sculptor out, Pentad Prism and Etched Oracle lose a color of sunburst or converge: cast them first.
- Gate PASS with two warnings (Lux Artillery alone in its route; 14 cards bad when drawn, and iteration 3 also has 14 with the same yardstick). Bracket check PASS, no floor.

## Final list of the optimality round (2026-12-27)

Against the list of 2026-12-26 (`decks/phase2/iter35/`):
- In: Gavel of the Righteous; Planetarium of Wan Shi Tong; Arbaaz Mir; Threefold Thunderhulk; Mindless Automaton; Resourceful Defense; Golem Foundry.
- Out: Zuko, Exiled Prince; Lithoform Engine; Commander's Sphere; Titan Forge; Strionic Resonator; Loyal Inventor; Contentious Plan.
- Whole deck, W = wins by turns 8 to 15 per 100 simulated games (it compares lists, it is not a real win rate): +4.69 (±0.26) against the list of 2026-12-26, +7.07 (±0.28) against iteration 3, +4.69 (±0.33) against iteration 2, +2.73 (±0.31) against the unchanged precon.
- Commander Salt, 2026-12-27: 4.0 (3.7 before).
- Reason of every card, in or out: `decks/phase2/optimal/spanish-deck.reasons.json` and `.expert.json` (measured before the copies were shared; the swaps decided in the sharing step are in `owner-decisions.md` and `next-purchase.md` section 6).
- Consistency gate PASS, Bracket 4 check PASS, all copies owned.
