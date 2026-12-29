# Toph, the First Metalbender: build notes (iteration 3.5, step 3.3)

> **Read this first (2026-12-27).** The list that is played is the one of the LAST section, "Final list of the optimality round"; every earlier section is history. The sections before "Final list" describe the ideal draft in `iter35/ideal/`, not the list that is played. The play guide is written from
> the `.txt`, the `.plan.json` and the "Final list" section, never from the older sections.

List: `toph-the-first-metalbender.txt` (99 + commander, 38 lands). Rules used: Bracket 4 as the owner decided on 2026-12-25 (told by the
lead; I did not read the Wizards article myself).

## Profile and plan
- Archetype `landfall_lands`; the commander is an enabler: artifacts we control are lands, and her end step earthbends one land.
- Plan: ramp that puts real lands onto the battlefield, fetches and self-sacrificing artifacts that earthbend returns every turn, and cheap
  artifacts that enter as lands. Each entry hits every opponent or gives mana, cards and bodies; the game ends by the drain, by a loop or
  by unlimited combats.

## Win lines
| Line | Pieces | What it needs |
|---|---|---|
| Godo | Godo (6), he fetches Helm of the Host; equip (5) | 11 mana over one or two turns, no Toph, no board. Each combat makes a hasty Godo and that Godo adds a combat |
| Bumi as a land | Bumi, Unleashed + Liquimetal Coating (with Toph) or + Ashaya (without her) | Bumi must hit a player; then he untaps and attacks again without end |
| Gruul Turf loop | Toph + Hardheaded Teacher + Turf + Zuran Orb and a drain, or + Bombardment and a 0-mana artifact | The Turf returns and brings the 0-mana artifact back to hand |
| Nantuko loop | Springheart Nantuko bestowed on an earthbent basic + Cobra or Provisioner + any landfall payoff | {1}{G} once, then it pays for itself |
| Drain | Sabotender, Tannuk, Valakut, Arbaaz, Fireweaver, Ragost (Bombardment helps) | About 2.8 entries a turn on turns 4 to 8 in the simulator |
| Backup | Tutelage on Secret Tunnel; The Earth King and Titania's 5/3s | Ordinary combat |

The lock Toph + The Stasis Coffin ({2} a turn, protection from everything until our next turn) protects any of them.

## Mana (counted by script)
| | Today | New |
|---|---|---|
| Lands / basics (F, M, P) | 38 / 10, 5, 6 | 38 / 9, 6, 7 |
| Lands that make or fetch G / R / W | 21 / 17 / 17 | 20 / 17 / 17 |
| Nonland curve 0,1,2,3,4,5,6 | 2,11,20,18,7,3,0 | 2,11,21,15,7,4,1 |
| Mean mana value | 2.43 | 2.49 |
| Toph cast by turn 3 / 4 / 5 (60,000 games, no opponents) | 46.6 / 81.4 / 88.2 % | 48.8 / 83.4 / 89.6 % |

The comparisons of lands quoted in the verdicts (82.2 % base) were run with nine cheap ramp cards, before Shared Roots came back; the
differences between lands are what counts, not the level.

## Gates
- `check_verdicts.py check`: PASS. `plan_density.py`: PASS, 0 failures, 0 warnings (ramp 20, draw 11, removal 9, wipe 1, protection 6).
- `check_phase2_bracket.py`: PASS at target 4 (the lead's updated script): 2 Game Changers, no extra turns, no mass land denial, no
  reversible card. Two-card combos inside: Godo + Helm, Bumi + Ashaya.
- `landfall_payoffs` sits exactly on its minimum (10, two of them tutors). That is the price of Godo and the Helm over Baloths and Moraug.
- Drannith Magistrate carries the tag "protection"; it is disruption. The protection floor (3) is met without it.

## What Bracket 4 reopened
1. Combos. I matched the whole pool plus Toph against Commander Spellbook (114,400 variants). Two-card lines: Bumi + Ashaya (in); Godo +
   Helm (**now in**); Dualcaster + Starfall Invocation (out: eight mana, empties the table, decks one opponent); Toph + Mindslaver (out,
   below); Toph + Coffin (in). Of three cards: Toph + Bumi + Coating (in), the Nantuko lines (in), Ashaya + a second earthbender + an
   outlet (Badgermole, Blind Bandit, General, Eclectic Bumi: out, since Bumi already ends the game with Ashaya alone).
   Godo had been rejected by the first pass for a false reason ("no Equipment package"), not by the old rule. My blind list missed him too.
2. Game Changers and extra turns. The pool owns two Game Changers, Crop Rotation and Drannith Magistrate, both in. It has no extra-turn card.
3. No verdict cites the old rule.

**Mindslaver.** Real cost: 6 + 4 for the first turn, then 4 a round and the only earthbend, so no fetch or Harvest cycles that turn. It takes one
of three opponents; it is a won game only against the last one. If Toph dies while it is in the graveyard, or it is bounced, it stays away:
nothing in the list tutors it or returns it (Titania and the Tortoise return land cards, and in the graveyard it is not one). The owner played
it and it turned the table against him. Out, compared with Godo and Goblin Bombardment.

**Moraug.** Godo took its slot: same six mana, same job. The pair Godo + Helm gives 56 to 57 % by turn 10, Moraug + Baloths 42 %. As a second
six-drop in Titania's slot he gives +2 points if a third of the attack connects and 0 if 15 % does, and Titania covers wipes. He is
the first card back if Godo leaves.

## Simulation (a rough tool)
`f` is the share of combat damage that gets through (35 %). No opponents, no removal, no colors; combos counted with their mana.
| List | Win by T8 | T10 | T10 if half of the combos fail |
|---|---|---|---|
| Deck built today | 7 % | 30 % | 27 % |
| **New list** | **27 %** | **56 %** | **43 %** |
| New, Godo and Helm out (Moraug, Reckless Handling in) | 13 % | 42 % | 37 % |
| New, all five scarce cards out (fallbacks below) | 12 % | 39 % | 35 % |

It undervalues removal, protection and evasion, and ignores what opponents do. I used it for large gaps; differences of 1 or 2 points are ties
and there the built card stayed (Shared Roots, Stocking the Pantry, both Talismans, Furycalm Snarl).

## Against the deck built today
| Function | Today | New | What pays for it |
|---|---|---|---|
| Ways to win at once | Bumi + Ashaya, Turf loop, Nantuko loop | the same + Godo, + Coating | the gain |
| Ramp (same tagging) | 21 | 20 | Solemn, Wood Elves and Druid Class were the slow ones; Toph lands earlier with the new basics |
| Draw | 10 | 11 | Soul-Guide Lantern counted as draw in both cases would make it 11 and 11 |
| Spot answers | 10 | 9 | Stroke and Warp out, Inscription in. **Real drop:** instant answers to any permanent go from 3 to 1; the Coating lets the Origin and the Resistance do it with one more piece |
| Saves the whole team from a wipe | Make a Stand | none at instant speed | **Real drop:** Titania rebuilds from it, Godo wins from an empty board |
| Protection of one piece | Redirect | Redirect, Swat | the gain |
| Drain cards that need no other piece | Archers, Guildmage | Fireweaver | five mana per activation against none |

Nine spells and one land change. I judge the new list clearly stronger.

## Second pass: ten weakest in, ten strongest out
| In (weakest) | Challenger | Argued from the other side | Result |
|---|---|---|---|
| Talisman of Conviction | Elsewhere Flask | A card, an entry and a free cycle | Level (57 and 57 %); costs a turn-2 color. Stays |
| Shared Roots | Roiling Regrowth, Reckless Handling | Three entries; a tutor | Level; Roots brings Toph earlier. Stays |
| Titania | Moraug, Solemn, Baloths | More damage; more ramp | 58, 57, 56 against 57 %; only she covers wipes. Stays |
| Liquimetal Coating | Stroke of Midnight | One answer that needs nothing | 57 against 54 %. Stays, slight |
| Wrenn and Realmbreaker | Relic of Legends | Two or three mana a turn at once | 57 against 58 %; survives without Toph. Stays |
| Planar Outburst | Hour of Revelation, Blasphemous Act | Three mana, or one | Both take more of ours. Stays |
| Redirect Lightning | Swiftfoot Boots | Lasts all game, haste for Bumi | Stays, by judgment; not measurable here |
| Seismic Tutelage | Strionic Resonator | A second earthbend each turn | The model cannot see the aura; the owner has won with it. Stays |
| Blossoming Tortoise | Druid Class, Regrowth | An enchantment; three entries | 57 against 56 and 57 %, without its discount and pump. Stays |
| Drannith Magistrate | Insidious Fungus | Alone in the plan | It stops three commanders. Stays |

This pass changed the list: it brought in Godo, the Helm, the Fireweaver and the Coating, and gave Roots and the Pantry their slots back.

## The owner's cards
In: The Earth King, Seismic Tutelage, Hardened Scales, The Stasis Coffin, Inscription of Abundance, Blossoming Tortoise, Chromatic Lantern,
Arbaaz Mir. Out with a full verdict: Embodiment of Fury and of Insight, Horrid Vigor, Alibou, Moraug, Mindslaver, Commander's Sphere, Tome of
Legends, Return the Favor, Exorcise, Horizon Stone, Unleash Fury, Hookblade, Senu, Overpowering Attack, Cathartic Reunion, Fall of the First
Civilization.

## Scarce copies
| Card | Copies, holder today | Adds here | Fallback |
|---|---|---|---|
| Godo + Helm of the Host | 1 and 1 (es), both Azula | The most of all: 56 against 42 %. They only make sense together | Moraug + Reckless Handling (or Baloths), all free |
| Reckless Fireweaver | 1 (es), Kilo | 2 to 4 points; replaces the Archers | Roiling Regrowth (free); the Archers if a drain is preferred |
| Deflecting Swat | 1 (en), Azula | Free protection on the winning turn; not measured | Make a Stand, which it replaces |
| Chromatic Lantern | 2 (en), Azula and Ezio | Colors and artifact mana; 1 point measured, a tie | Wood Elves, which it replaces |

With all five fallbacks at once the list still passes both gates and stays above the deck built today (39 against 30 % by turn 10). Every other
card is free or already in this deck today. If Azula gives up Godo and the Helm, her loss must be measured first.

## Rulings I relied on
- Earthbend (CR 701.66a and Toph's rulings of 2025-10-02): base 0/0 with haste, returns tapped once if it dies or is exiled; not from the
  hand or the library. The returned card is a new object without counters (CR 400.7).
- A nontoken artifact entering while Toph is out is a land entering (CR 603.6b); tokens never are. In the graveyard an artifact is not a land.
- An earthbent artifact sacrificed for its own cost has died (CR 701.21a), so it returns and its ability resolves; exiled as a cost, as the
  Coffin, it returns as well.
- X = 0 (CR 107.3, 704.5f; Hangarback Walker ruling of 2015-06-22): Hangarback returns as a 0/0, dies at once, gives an entry and no Thopter, and does not come
  back a second time. Everflowing Chalice returns without counters. Hardened Scales adds nothing to zero counters.
- Artifact creatures cast this turn cannot tap (CR 302.6) unless earthbent; an Equipment that is a creature cannot be attached (CR 301.5c), so
  **never earthbend the Helm**.
- Helm of the Host (2018-04-27): the token is not legendary, has haste and its entry triggers work; if the equipped creature leaves before the
  trigger resolves, no token. Godo (2020-08-07): the extra combat comes at once, with no main phase between.
- Bestow: the Nantuko must be cast bestowed for its loop (CR 702.103).

## Mulligan and play
- 20 random hands: 13 keeps (nine with 3 to 5 lands, four with 2 lands and cheap ramp), 7 mulligans, all with 0 to 2 lands and no early
  play. With the free mulligan 91 % keep within two looks. Keep green plus a play on turn 1 or 2; a hand with Godo or the Helm and no ramp is not better for it.
- Turns 1 to 3: ramp and colors. Hold fetches, Baubles and Ichor for after Toph if the hand allows it.
- Turn 4: Toph, with an earthbend target already down. Best targets in order: a fetch, the Harvest, Mishra's Bauble, the Coffin when attacked.
- Turns 5 to 7: one drain, one engine, two entries a turn. Do not cast Godo into open mana without Swat or Redirect: the Helm's equip is the
  moment they will answer.
- Disrupted: without Toph the artifacts are plain artifacts, but the ramp, Sabotender, Tannuk, Valakut, Bumi + Ashaya and Godo all work.
- Weak to: artifact wipes with Toph out, graveyard-independent combo before turn 6 (nine spot answers, no counterspell), effects that stop
  attacks for Godo and Bumi.

## Honest estimate
My judgment, not a measurement: the deck built today was estimated at 7.4 to 7.9 in its notes; this one about 8 to 8.5 with Godo and the Helm,
7.7 to 8.1 without them. Commander Salt has not been run.

## Sources
Blind pool and triage of 2026-12-25; the deckbuilding skill, its notes and the Toph primers in `docs/research/commander-deckbuilding/`; EDHREC
JSON for Toph (all, upgraded, optimized, cEDH); Scryfall cards, Game Changer list and rulings; Comprehensive Rules of 2026-09-25; the local
Commander Spellbook file (October: later combos are not in it); today's list with its build notes; `owner-decisions.md` and `owner-card-review-20261114.md`.

## After the sharing (2026-12-26)

The list above was the ideal draft (kept in `iter35/ideal/`). The real list, with the copies left after the sharing (`allocation.md`):

- Lost to Azula: Godo with Helm of the Host, Deflecting Swat. Lost to Kilo: Path to Exile. In their place: Moraug, Rampaging Baloths, Make a Stand, Stroke of Midnight.
- Slight changes taken back, today's cards return: Chaos Warp (for Inscription of Abundance), Wood Elves (for Chromatic Lantern), Solemn Simulacrum (for Titania), Rugged Prairie with 10 Forest, 5 Mountain, 6 Plains.
- Kept: Reckless Fireweaver, Blossoming Tortoise, Liquimetal Coating.
- Same model as before: table dead by turn 8 / 10 in 11 / 41 of 100 games (iteration 3: 7 / 30; the draft with Godo: 26 / 56). With the attack held more often: 8 / 37 against 5 / 27.
- Instant answers to any permanent are three again: Beast Within, Chaos Warp, Stroke of Midnight.
- Gate: PASS with no notes. Bracket check PASS with the same three late lines to review by hand.
- Judgment: clearly stronger than iteration 3. Moraug and Baloths cost six each, the first expensive cards of the deck; 21 ramp cards and Chord of Calling carry them.

## Final list (step 5b, 2026-12-26)

- After the review: Moraug, Fury of Akoum -> Elsewhere Flask, Solemn Simulacrum -> Justice Strike (both free copies).
- No Godo, no Helm, no Titania, no Moraug and no Deflecting Swat in this list. Basics: 10 Forest, 5 Mountain, 6 Plains.
- Win routes: the drain of each land and artifact entry (Sabotender, Tannuk, Valakut, Arbaaz, Fireweaver, Ragost); Bumi as a land with the Coating or Ashaya; the Gruul Turf loop; the Nantuko loop;
  and Ashaya + Bumi + Goblin Bombardment without attacking.
- Reviewer's model with opponents, table dead by turn 10 / 12: 19.8 / 39.6 of 100 games; iteration 3 has 14.8 / 33.6. Harder table: 9.8 / 22.6 against 7.4 / 18.7.
- Elsewhere Flask: when it is sacrificed every land loses its other abilities until end of turn (Sol Ring as a land, the Coffin, and with Ashaya every creature). Do it at the end step.
- After a wipe the deck rebuilds from earthbent lands that return, Valakut and Wrenn: Make a Stand is the only insurance card, The Stasis Coffin saves no permanent.
- Gate PASS with two warnings (land recursion 1 besides the commander, wipe insurance 1). Bracket check PASS, floor 4 (Bumi with Ashaya).

## Final list of the optimality round (2026-12-27)

Against the list of 2026-12-26 (`decks/phase2/iter35/`):
- In: Moraug, Fury of Akoum; Omnath, Locus of Rage; Glorious Sunrise; Garruk's Uprising; Commander's Sphere.
- Out: Ragost; Arbaaz Mir; Wood Elves; Justice Strike; Make a Stand.
- Whole deck, W = wins by turns 8 to 15 per 100 simulated games (it compares lists, it is not a real win rate): +5.85 [5.49, 6.20] against the list of 2026-12-26, +8.66 [8.07, 9.25] against iteration 3.
- Commander Salt, 2026-12-27: 7.2 (7.2 before). With Godo + Helm of the Host it read 5.4 ("diluted combo pile"), under the owner's floor of 6.5, so the pair went to Ezio.
- Disagreement: the simulation prefers other cards in the seat of Liquimetal Coating (about +0.6), but 28 % of the real decks and the blind expert defend it, so it stays (rule of the three checks).
- Reason of every card, in or out: `decks/phase2/optimal/toph-the-first-metalbender.reasons.json` and `.expert.json` (measured before the copies were shared; the swaps decided in the sharing step are in `owner-decisions.md` and `next-purchase.md` section 6).
- Consistency gate PASS, Bracket 4 check PASS, all copies owned.
- 2026-12-28: Dal R'El, Augment Orphan enters for Liquimetal Coating: +1.17 W [1.08, 1.26], 12 of 12 pilots. The Coating is a combo piece that does not pay alone (-0.5 to -0.65 against a normal card), so the disagreement above is closed. Commander Salt 7.2.
