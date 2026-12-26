# Review: spanish-deck (Kilo, Apogee Mind), iteration 3.5, step 5.4 (2026-12-26, Opus 5.6 high)

**Verdict: PASS.** The list is at least equal to iteration 3, and better in every setting I tested. No verdict is overturned. The margin
is smaller than the notes say (about 5 to 7 points by turn 14, not 10). Path to Exile and Relic of Legends can both go to Ezio; Insight
Engine stays.

Numbers marked "corrected model" come from a copy of the builder's own simulator with its errors fixed (section "The model"). They are
home-made assumptions, 5,000 to 6,000 games a row (3,000 in the first row of the first table), standard error 0.7 points: under 2 points is
a tie. Runs differ by up to half a point.

## Verdicts overturned
None. No free Spanish card beats a card of the list by a margin I would bet on.

## The two questions of the owner

### Is it at least equal to iteration 3? Yes
| Setting (corrected model) | Table dead by turn 14: iteration 3 | New | New without Path and Relic |
|---|---|---|---|
| Disruption only, opponents never race me | 26.1 | 31.7 | not run |
| Opponents also attack me | 25.1 | 32.0 | 30.4 |
| Kilo rarely has a safe attack | 22.6 | 28.8 | 26.9 |
| Opponents attack almost twice as hard | 21.6 | 27.2 | 25.5 |
| Both of the last two | 19.5 | 24.5 | 23.0 |

- Four changes carry the whole gain: Etherium Sculptor, Loyal Inventor, Depthshaker Titan, Wake the Past. Iteration 3 with only those four
  gives 31.8, the same as the full new list. Path, Zuko and Contentious Plan add nothing the model can see.
- **What it costs.** Kilo by turn 4 falls from about 84 % to 80 %, because Barrels of Blasting Jelly and Chromatic Star fixed colors.
  Average mana value rises from 2.98 to 3.19, and cards of mana value 5 or more from 7 to 9.
- **The lost infinite** is worth little: three named cards, no tutor for Meticulous Excavation, and Enthusiastic Mechanaut already broke
  its mana in iteration 3. Excavation in place of the Titan loses 2.4 points. I did not re-check the claim that it is the only infinite of
  the pool: the saved Spellbook answer is one page of several.
- **"12 bad when drawn against 11" compares two yardsticks.** Iteration 3 marked Astral Cornucopia and Thought Monitor as early and did
  not mark Alibou, Starfall Invocation or Lithoform Engine. With one yardstick both lists have 14: no step back, but the maximum of 12
  is passed in both.

### What can Kilo give to Ezio?
| Card | What it adds here | Best free Spanish replacement | Turn 14 without it (new 32.0, iteration 3 25.1) | Give it? |
|---|---|---|---|---|
| Path to Exile | the fourth instant answer at one or two mana; iteration 3 had three | **Tranquilize** (today's card; Kilo keeps the stun counters up) | 30.9 | **Yes** |
| Relic of Legends | one instant-speed tap at home, one mana, any color | **Chromatic Star** (today's card; color and a card) | 32.0 | **Yes** |
| Both | | Tranquilize and Chromatic Star | 30.4 (29.1 with Brute Suit for the Relic) | **Yes, still above iteration 3** |
| Insight Engine | the best card engine: every proliferate is one more card a use | Planetarium of Wan Shi Tong | 28.0 | **No**, it costs 4 points; nobody needs it more |
| All three | | the same three | 27.1 | No, the margin gets too thin |

- **Relic is not the engine the allocation says.** Station has no limit: Inspirit and Uthros tap Kilo every turn for the whole game, also
  past 8 and 12 counters. What leaves with the Relic is instant speed: no more tapping him at an opponent's end step or in response.
- Repeatable home taps, tutors included, go from five cards to four (Inspirit, Uthros, Trophy Mage, Loyal Inventor): 54 % to 46 % to see
  one by turn 7. If the owner values that more than colors, **Brute Suit** (two free Spanish copies) keeps the count: crew 1 taps Kilo at
  instant speed, and Trophy Mage finds it. The model puts it 1.3 points behind the Star, a tie.
- With both swaps the gate still says PASS (0 failures, the same warning) and the bracket check says PASS. Tested on a scratch copy.
- Whether Ezio gains more with them than with Go for the Throat and Bender's Waterskin is for his reviewer. Kilo does not need them.

## Verdicts whose reason is false though the choice holds
| Card | What is wrong |
|---|---|
| Chromatic Star, Barrels (out) | The model that measured them gives them no color and no card: they are blank artifacts in `sim.py`. With them modelled, Zuko over the Star is a tie (31.6 against 31.0), not `clear`. |
| Titan Forge | Also blank in the model: it never makes a Golem. Its "level" results against other cards say nothing. |
| Relic of Legends (in), and `allocation.md` "his whole engine" | See above: station does the same tap every turn. |
| Etherium Sculptor (in) | True, but silent on its cost: each reducer takes one color off sunburst and converge. With one reducer Etched Oracle enters with three counters at most, so it no longer draws at once, and Pentad Prism with one. Cast those first, or tap Solar Array. |
| Swan Song (out) | It says Negate and Ripples do it better. The ideal draft had Swan Song in, as `clear`. The rival to name is Contentious Plan, and Swan Song wins that comparison; it is out because the copy went to Azula. |
| Torrential Gearhulk (out) | "Twelve instants": the list has 11. The choice holds. |
| Trophy Mage (in) | "Nine targets": ten, with Titan Forge back. |
| Elsewhere Flask (`no`) | "Adds no counter or tap" misses that it is an artifact: it draws again with Jhoira or Uthros and triggers Surge Conductor. It ties Contentious Plan (32.0 each). It should be `serious`. |
| Divination, Meteor Sword (`no`) | The named better card is the wrong one: Tezzeret's Gambit for Divination (Augury nets no card), Chaos Warp for the Sword (Volt Charge cannot destroy a permanent). |
| Sulfur Falls, Glacial Fortress, Rustvale Bridge | They count the basics of the draft: the list has 8 Island, 6 Plains, 4 Mountain. |

## Your ten best swaps
| # | Out | In | Turn 14 (new 32.0) | Would I bet on it? |
|---|---|---|---|---|
| 1 | Relic of Legends | Chromatic Star | 32.0 | Yes, if Ezio takes the Relic |
| 2 | Path to Exile | Tranquilize | 30.9 | Yes, if Ezio takes Path; otherwise no |
| 3 | Relic of Legends | Brute Suit | 30.9 | Only as the alternative to number 1 |
| 4 | Contentious Plan | Chromatic Star | 31.4 | No, tie |
| 5 | Contentious Plan | Elsewhere Flask | 32.0 | No, tie |
| 6 | Commander's Sphere | Chromatic Star | 33.0 | No: one point, and Kilo by turn 4 falls about one |
| 7 | Volt Charge | Chromatic Star | 32.6 | No: it loses an answer the model barely prices |
| 8 | Lithoform Engine | Planetarium of Wan Shi Tong | 31.8 | No, tie |
| 9 | Island | Skycloud Expanse | 31.7 | No, tie |
| 10 | Wake the Past | Resourceful Defense or Angel of the Ruins | 30.3 and about 30 | No, both lose a little |

## The three questioned cards
- **Wake the Past: keep.** Worth 1.3 to 1.8 points by turn 14 and 2.1 to 3.0 by turn 16
  against Resourceful Defense, Angel of the Ruins, Barrels, Chromatic Star or Thrummingbird: small, but on the same side every time. Limits: a
  dead card with fewer than three artifacts in the graveyard, and counters do not return, so Chalice, Prism and Cornucopia come back empty
  and Crawler, Oracle and Hangarback die at once.
- **Depthshaker Titan: keep.** Worth 2.0 to 2.4 points against Barrels, Excavation or Threefold Thunderhulk. Melee gives the full +3/+3
  only if all three opponents are attacked, so the 47 damage is spread: it rarely kills a player at 40 alone.
- **Contentious Plan: keep, as a tie.** Nothing free beats it (Star, Flask, Barrels, Thrummingbird, Resourceful Defense, Patrol,
  Planetarium: all within one point).
- **Not free, whatever the notes suggest:** Pull from Tomorrow and Mind Stone (Azula), Arbaaz Mir (both copies: Ezio and Toph), Aether Gale
  and Narset's Reversal (Azula). Hangarback Walker and Titan Forge are already in the list. Angel of the Ruins is free and loses to Wake.

## The model
The builder's result (40 against 30 by turn 14) reproduces. It has opponents who disrupt, but nobody attacks me. Errors I fixed in my copy:
1. **Finishers were free.** Depthshaker Titan and Cyberdrive Awakener were cast after the turn's mana had been spent, and Wake the Past only
   checked for seven mana and never paid. This favored the new list.
2. **Iteration 3 played two blanks**, Barrels and Chromatic Star. This also favored the new list.
3. Titan Forge made no Golem, station stopped at a threshold, Hangarback never grew, the Patrol never untapped Kilo.
4. My removal had no value. I added threats that attack me and that removal and wipes answer.

Result: the gain falls from about 10 points to 5 or 7. The direction never changes.

## Which costs make Kilo "become tapped"
| Cost | Triggers? |
|---|---|
| Attack; Relic of Legends; station; crew; improvise (he is an artifact); waterbend; convoke | Yes. Summoning sickness does not matter for the costs (and he has haste) |
| Tapping him when he is already tapped; entering tapped | No |
| Station | The proliferate resolves before the station counters arrive (ruling 2025-07-25) |
| Improvise and waterbend | Paid while casting, so the proliferate resolves before the spell |

The seven outlets of the notes are right. Three of them (Surveillance, Extinction, Cannoneer) and Waterbending Lesson work once per card.

## Independent reading (blind: list and Oracle texts only)
- **Commander.** One free proliferate a turn by attacking (haste), or by any cost that taps him. An enabler, not the engine: the counters
  come from the 99, and a proliferate with no counters is blank. As a 3/3 he prefers to tap at home.
- **Plan.** Charge-counter artifacts for mana and cards, grown by proliferate, closing with Darksteel Reactor, Lux Artillery or one wide
  artifact attack (Depthshaker Titan, Cyberdrive Awakener, Alibou).
- **Recount.** Lands 37 (3 always tapped), mana permanents 12, counter carriers about 18, proliferate cards 9 besides Kilo, outlets 7
  besides attacking, net draw 11, spot answers 8 plus Negate, wipes 2, closers 7.
- **How it loses.** An artifact sweeper (Wake the Past is the only full rebuild), a fast table before turn 7, an answer to the first closer.
- **Boards.** Eight chump blockers: Awakener, Cannoneer, Reactor, Artillery, Alibou, Organic Extinction. Two bigger creatures: eight spot
  answers, Lux Cannon, both wipes, flying.

## Differences with the builder
| Point | Builder | Mine |
|---|---|---|
| `counter_doublers` | 12 cards, Contentious Plan missing | 13; Karn's Bastion needs five mana, so it is not early |
| `through_wide_board` | exactly 10, the minimum, with Tekuthal and the tutor | 9 without Tekuthal, a single 3/5 flyer: thin |
| Lux Artillery route | axis "combat" | noncombat damage |
| Bad when drawn | 12 | 14 (Astral Cornucopia, Thought Monitor), and 14 in iteration 3 |
| Average mana value | 3.26 (draft) | 3.19 in the real list |
| Kilo on curve | "today's deck the same" | about 4 points lower by turn 4 |

## Findings
**BLOCKING:** none.

**IMPORTANT**
1. The measured gain is overstated (10 points against 5 to 7). Fix: correct section 8 of the notes and the Kilo rows of `allocation.md`. [measured]
2. Path to Exile and Relic of Legends are held here for reasons that do not stand. Fix: offer both to Ezio, with Tranquilize and Chromatic
   Star back. [measured and J]
3. Kilo arrives later than in iteration 3 (about 4 points by turn 4). Chromatic Star does not recover it when it replaces a rock (79.8 %).
   No land swap fixes it either: Skycloud, Silverbluff, Razortide and one more Island all stay within one point. Accept it. [measured]

**MINOR**
1. The Titan and Lux Artillery have no protection beyond Negate and Ripples; Swan Song would be the third. Accept. [J]
2. `bad_when_drawn` should list Astral Cornucopia and Thought Monitor, with the warning explained. [J]
3. Sections 1, 4, 7, 9 and 11 of the notes describe the draft, not the list. The guide must be written from the list.

**Multiplayer.** The Reactor and Lux Artillery hit the three opponents at once; the attacks end one player, sometimes two. Lone removal
never ends the plan: six closers on three axes (Reactor, burn, combat). An artifact sweeper does, and only Ripples, Negate, Inspirit at 8 or Wake the Past answer it.

## The owner's cards
| Card | Reason true? |
|---|---|
| Commander's Sphere, Alibou, Waterbending Lesson, Loyal Inventor | In. Yes |
| Aether Gale, Evie Frye, Cathartic Reunion, Fall of the First Civilization, Sokrates, Hookblade, Overpowering Attack, Embodiment of Fury | Out. Yes, checked against the Oracle text |
| Arbaaz Mir | Out. Yes; and no Spanish copy is left (Ezio, Toph) |
| Torrential Gearhulk | Out. Yes, apart from the count of instants |

I read all 80 `serious` verdicts and all 38 `no` rows. No `no` card deserves a slot.

## Lessons checklist
| Lesson | Covered |
|---|---|
| L1 one plan | Yes |
| L2 ratios follow the plan | Yes: 12 mana cards, about 18 counter carriers |
| L3 attackers connect | Yes: Awakener, Titan, Cannoneer; Kilo works at home |
| L4 protection follows dependence | Yes, thin: Negate, Ripples, Inspirit, Airbending Lesson |
| L5 judged in this deck | Yes: Chalice is right here |
| L6 proven cards | None of his five proven role-players is in Kilo's Spanish pool |
| L7 dead clauses | Yes: the three-card loop is gone; Loyal Inventor's Assassin clause is dead and is judged that way |
| L8 two boards | Yes; the wide board at the minimum |
| L9 Salt is not the measure | Yes |
| L10 guide says how to use | Pending; include the Sculptor and sunburst warning |

## Rules checklist
| Rule | Result |
|---|---|
| 99 cards and Kilo, each with a Spanish copy in the 2026-12-25 export | PASS (script) |
| Each copy still free after Azula, Ezio and Toph take theirs | PASS (script) |
| Bracket 4: 0 Game Changers, no land denial, no extra turns, no reversible cards | PASS |
| No purchases, no loans | PASS |
| `check_verdicts.py check` and `plan_density.py` | PASS, one warning |
