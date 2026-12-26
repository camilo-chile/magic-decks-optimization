# Review of Toph, the First Metalbender (iteration 3.5, step 5.3, 2026-12-26)

**Verdict: FIX, two swaps and a clean-up of the papers. The list is stronger than iteration 3, by less than the notes claim.**

Read: the 485 cards of the blind pool (Oracle text), every serious verdict and all 268 `no` rows, the notes, the plan, the allocation, the
Scryfall rulings of 16 cards, the Comprehensive Rules of 2026-09-25 and the local Spellbook file. [J] marks judgment.

**The simulator.** I copied the builder's model and added what it lacked: spot removal on our best permanent each round, creature wipes, answers to
a loop, a lower share of the attack that connects, Bumi hitting 45 % of the time instead of 70 %, and the Ashaya loops. Settings of the "standard" table: 22 %
a round, 9 % a round from turn 5, 25 %, 25 %. The settings are my guess, not data. 30,000 games per list in the main comparison (error of a difference about
0.3 points), 12,500 to 20,000 elsewhere (about 0.5). It does not know colors, does not cast answers and never kills us.

## Verdicts overturned

| # | Out | In | Bet? | Why |
|---|---|---|---|---|
| 1 | Moraug, Fury of Akoum | **Elsewhere Flask** (free, in no list) | Yes | Below, and one six-drop less |
| 2 | Solemn Simulacrum | **Justice Strike** (free, in no list) | Yes, a smaller bet | Gives back the cheap creature answer lost with Path, at no cost in pace |

Both work together. With them on a temporary copy the bracket check and the density gate still say PASS (0 failures, 0 warnings). Mean mana value 2.56 to 2.46;
one six-drop left; ramp 20; no card is taken from another deck.

**1. Moraug to Elsewhere Flask**

| Table | Draft by T10 / T12 | Flask for Moraug | Legion Guildmage for Moraug |
|---|---|---|---|
| Light | 25.8 / 48.2 % | +0.8 / +1.1 | -0.9 / -0.2 |
| Standard | 18.9 / 38.2 % | +1.0 / +2.4 | -0.5 / -0.2 |
| Heavy | 9.4 / 22.1 % | +0.6 / +1.4 | -0.3 / -0.4 |
| Nobody plays (builder's settings) | 42.9 / 69.7 % | +0.5 / -1.0 | not run |

- A blank card in Moraug's slot costs 0.5 points. That is all he adds once the table answers.
- His verdict says "almost three entries a turn, that is three or four attacks". False. The three entries include the end-step cycle and The Earth
  King's lands, which are not in a main phase. Measured: **0.7 main-phase entries on the turn he lands and 1.8 a turn while he lives**. He has no haste,
  and what attacks beside him is utility creatures and 2/2 lands (about 16 power on paper, before blockers).
- He gives no new route: the Nantuko loop already has four other payoffs in the list (Sabotender, Tannuk, Valakut, Baloths).
- The Flask costs two, replaces itself, enters as a land with Toph, pings with Arbaaz and Fireweaver, and is **its own free outlet**: earthbent, it is a card
  and an entry every turn for no mana. The verdict's reason ("measured even") was measured without opponents and in the Talisman's slot.
- Use rule that must go in the guide (CR 305.7): each land that "becomes that type" loses the abilities of its rules text until end of turn. With Toph out that
  includes Sol Ring and the Coffin; with Ashaya out, every nontoken creature (no landfall that turn). Sacrifice it at the end step or in an opponent's turn.

**2. Solemn Simulacrum to Justice Strike**

- A blank card in Solemn's slot costs nothing (18.8 against 18.7 % by T10, 38.0 against 38.2 % by T12): it is the slowest of 21 ramp cards.
- Instant answers to a creature for two mana or less fell from 3 (Swords, Path, Fateful Absence) to 2. Odds of holding one: by turn 4 from 30 to 21 %, by turn 6 from
  35 to 25 %. The swap restores them.
- {R}{W}, instant, from an empty board: it kills every creature whose power is at least its toughness, so nearly every fast big attacker. By turn 4, 89 % of the
  draws have seen both colors.
- Limit: it misses walls and indestructible creatures. The two swaps together are level with the draft in pace (0.0 / +0.8 standard, +0.2 / +0.8 heavy, +0.4 / +0.2 light), so the
  gain is the answer. [J] If the owner prefers his own card there, Inscription of Abundance is the second choice (it needs a creature of ours that wins the fight).

## Verdicts whose reason is false though the choice holds

| Card | What is wrong |
|---|---|
| Hardlight Containment (out) | "The creature returns when that artifact dies, which ours do on purpose". We choose the host: Sol Ring, the Signet, the Talismans and the Coating are never sacrificed. It also omits that Brightglass Gearhulk fetches it (enchantment, value 1). Third choice as a cheap answer |
| Justice Strike (out) | Compared with Path to Exile, which is not in the list any more |
| Crystalline Crawler (out) | "Enters with no counters and dies". It is a 1/1 (Oracle), so it returns alive |
| Toph, the Blind Bandit (out, "clear") | Level, not clear: Bandit for Baloths moves -0.2 / -0.4 standard, -0.3 / -0.4 heavy, 0.0 / -0.9 light. I keep Baloths for the wall it builds [J] |
| Legion Guildmage to Moraug ("clear") | Slight: 0.3 to 0.9 points by T10 |
| Druid Class to Blossoming Tortoise ("clear") | Slight: 0.4 / 0.7 points. The Tortoise stays (owner's card; the model skips its discount and pump) |
| Liquimetal Coating (in) | "Lets Toph earthbend a key creature so it returns if it dies" omits the price: it becomes 0/0 with two counters, so Bumi is a 2/2 |
| Furnace Reins (`no`) | "Without a sacrifice outlet": the list has Goblin Bombardment |
| Heartbeat of Spring (out) | Right that it helps three opponents, but it hides its use: each token Forest taps for {G}{G}, so Nantuko loops without Cobra or Provisioner |
| Rockalanche, Thermo-Alchemist, Tortoise, Gearhulk | Leftovers of the ideal draft: "nine Forests" (ten), "16 artifacts" (15), "the Helm's equip", "more with the Helm" |

## Your ten best swaps

Points by T10 / T12 against the draft, standard table.

| # | Swap | Points | Bet? |
|---|---|---|---|
| 1 | Moraug to Elsewhere Flask | +1.0 / +2.4 | **Yes** |
| 2 | Solemn to Justice Strike (with 1) | 0.0 / +0.8 for the pair | **Yes** |
| 3 | Solemn to Chromatic Star (with 1, instead of 2) | +2.0 / +2.4 for the pair | No: the fastest pair, but it leaves two cheap creature answers |
| 4 | Solemn to Reckless Handling (with 1) | +2.1 / +2.3 for the pair | No: only +0.5 / +1.4 on the heavy table, and it discards at random |
| 5 | Solemn to Roiling Regrowth (with 1) | +1.9 / +2.6 for the pair | No: same reason as 3 |
| 6 | Baloths to Elsewhere Flask | +1.3 / +1.9 | No: loses the only wall that grows without Toph |
| 7 | Baloths to Titania, Protector of Argoth | +0.6 / +0.8, but -1.7 / -1.2 light | No: level |
| 8 | Baloths to Toph, the Blind Bandit | -0.2 / -0.4 | No |
| 9 | Wood Elves to Hardlight Containment | -0.4 / -0.1 as a blank | No: ramp falls to 19 with swap 2 |
| 10 | Stroke of Midnight to Inscription of Abundance | not measurable | No: it would leave two instant answers to any permanent |

## The questions of the lead

1. **The two six-drops.** One, not two. Neither adds pace (a blank costs 0.5 points in Moraug's slot and 0 in Baloths'). Baloths stays for defense: about 2.9 Beasts a
   turn in the model, on any land entry of any turn, with or without Toph. It also agrees better with the owner's choice of keeping the curve low.
   The other cards named: Titania level with Baloths; Regrowth and Handling good only in Solemn's slot; Hangarback and Relic of Legends are in Kilo and Swiftfoot Boots in Ezio
   and Azula, and none is worth weakening them.
2. **Coating for Path.** The Coating holds: a blank there costs 1.3 / 1.7 points, among the highest of the list, and Origin or Collective Resistance then kill any permanent. But the
   deck **is** short of cheap answers to creatures. Best free ones, in order: Justice Strike, Inscription of Abundance, Hardlight Containment.
3. **The case against the new list.** Without opponents it leads by 9.6 points at T10. With them the lead is 3.9 (18.7 against 14.8 %), 2.3 on the heavy table (9.7 against 7.4), 2.6 against walls
   (15.4 against 12.8). Fireweaver and the Coating earn it; the six-drops do not. The price is real: Path, and two drains that needed no other piece (Archers, Guildmage) for a stalled game.
   It still leads on every table I tried, so "stronger" stands and "clearly" is generous. And the deck stays slow: with disruption it wins by T8 in 5 of 100 games.
4. **Rules**, next section. 5. **Owner's cards**, below. 6. **Surviving**, below. 7. Swaps, above.

## Rules checks

| Interaction | Result |
|---|---|
| Earthbent artifact that dies, is exiled, or is sacrificed for its own cost | Works. CR 701.66a "dies or is put into exile"; 701.21a. It returns tapped, once, without counters |
| Bumi + Ashaya, Bumi + Coating + Toph | Works. Bumi must have attacked in the normal combat, and must connect in each one. Activate the Coating before combat; it is a land itself, so it untaps |
| **Not in the notes or the plan:** Ashaya + Bumi + Goblin Bombardment (or Zuran Orb and a drain) | Endless **with no attack**: his entry earthbends himself, he is sacrificed, returns, triggers again. It also starts from Toph's end step when he is already in play |
| Springheart Nantuko loop | Works on a real land only (a token of an artifact is not a land under Toph), cast bestowed. The copy is a plain untapped land, so Cobra or a Treasure plus the new land pays {1}{G}. Killing the enchanted land in response stops it |
| Toph + Teacher + Gruul Turf + Orb or Bombardment | Works, main phase only. Zuran Orb serves as its own 0-mana artifact with Bombardment |
| The Stasis Coffin | Works for {2} each turn: no damage, no targeting of us. **It protects us, not the board**: wipes, life loss and mill go through. It uses Toph's only earthbend of the turn |
| Planar Outburst | Spares lands and artifact creatures with Toph out. It kills our Beasts of Baloths |
| The three review items of the bracket report | Bumi + Ashaya (two-card loop, allowed in Bracket 4), the Coffin (denies nobody's lands or turns), the Turf template. None breaks a rule |

## Findings

**BLOCKING**
1. Moraug holds a slot on a false count of entries (0.7 on landing, not three). Fix: swap 1.
2. Cheap instant answers to creatures fell from 3 to 2 in a deck that wins around turn 10 to 12, with no counterspell. Fix: swap 2.
3. `build.md` describes another deck. The win-line table starts with Godo, the backup uses Titania's 5/3s, the mulligan speaks of Godo and the Helm, the tables show 9/6/7 basics, ramp 20
   and Swat as protection. A guide written from it would be wrong. Fix: rewrite it for the real list.

**IMPORTANT**
4. `wipe_insurance` counts The Stasis Coffin, which saves no permanent. Real count 1 (Make a Stand) against a minimum of 2. The allocation repeats it ("Against wipes: Make a Stand, Coffin").
   Fix: remove it and write that rebuilding rests on earthbent lands that return, Valakut and Wrenn.
5. `landfall_payoffs` is "needed early" and counts two six-drops. Castable by turn 5: 8, against 9 in iteration 3 (Druid Class left). The allocation reports 10 against 9 as a gain. Fix: say so;
   the Arbaaz, Fireweaver and Ragost drains cover it only with Toph.
6. `land_recursion` counts Goblin Bombardment and Zuran Orb, which are outlets. Real count 2 (Toph, Tortoise).
7. `through_big_creatures` counts six drains that stop nothing. Real answers to a big creature: Swords, Fateful Absence, Stroke, Beast Within, Chaos Warp, Annie, Outburst (7, 8 with swap 2) plus the Beasts.
8. The Ashaya and Bombardment loop is missing from the routes. Fix: add it; it is the best answer to a wall.

**MINOR**
9. 12 of 23 creatures have toughness 2 or less, four of the pingers and mana engines among them. Hold Make a Stand once two drains are out.
10. Four stale texts in the verdicts (table above).

## Surviving and winning against three

- **Toph removed twice** (forced on the turn she lands, then the standard table): 6.3 / 21.8 % by T10 / T12 against 4.8 / 17.4 % for iteration 3; 6.6 / 21.7 % with my two swaps. What still works without her:
  Sabotender, Tannuk, Valakut, Baloths, Ragost on artifacts, the Nantuko loop with a land animated by Ascension, Bumi or Ba Sing Se, and Bumi + Ashaya. What stops: the Coffin after one use, the
  Coating with Bumi, Terrasymbiosis most turns.
- **A wide board and two big creatures** (8 % of the attack connects, Bumi hits 20 %): 15.4 / 33.2 % against 12.8 / 30.1 %; 16.3 / 35.0 % with the swaps. Order of play: Baloths and earthbent lands as the wall, the Coffin each round, the
  drains, then Outburst before the Beasts, not after.
- **One removal that ends the plan:** none. The drain, the loops and Bumi use different pieces. The weakest hour is turns 4 to 7, before the second engine.
- **Graveyard hate** barely matters (Tortoise, Teacher). **A tax effect** hurts the 0 to 2 mana artifacts most.

## Lessons checklist

| Lesson | State |
|---|---|
| L1 one plan | Covered: landfall and drain; the combos use its own pieces |
| L2 ratios by strategy | Covered: 21 ramp cards (20 with the swaps), 38 lands |
| L3 attackers | Not the main plan. Tutelage on Secret Tunnel, trample from Bumi and Ascension |
| L4 commander dependence | Covered: enabler |
| L5 value in this curve | Broken by Moraug; fixed by swap 1 |
| L6 proven cards | The Earth King in (a blank costs 1.3 / 2.0 points); Seismic Tutelage in (the model never sees the aura, so its low number there is no argument) |
| L7 no dead halves | The Coating is the only suspect; it earns its slot |
| L8 two boards | Covered, thinner than the plan file says (findings 7 and 8) |
| L9 Salt is not the measure | No verdict uses it |
| L10 how to use each card | Not yet: the notes are for the ideal draft |

**The owner's cards.** In with true reasons: The Earth King, Seismic Tutelage, Hardened Scales, The Stasis Coffin, Blossoming Tortoise, Arbaaz Mir. Out with true reasons: Alibou (five mana, one target, after an attack), Embodiment of
Fury and of Insight (bodies for one turn, at the risk of our lands), Horrid Vigor (Origin does it and more), Commander's Sphere (three mana), Mindslaver (one of three opponents, and he disliked it). Moraug: out with
swap 1. Inscription of Abundance: out, true reason, first in line if swap 2 is refused. Hardened Scales is the owner's choice: a blank in its slot costs nothing in the model.

## Sample of the `no` rows

All 268 read. Checked one by one against the Oracle text (64): Aang Air Nomad, Aang the Last Airbender, Aang's Defense, Aang's Journey, Abstergo Entertainment, Airbender's Reversal, Airbending Lesson, Angel of the Ruins, Angelic
Intervention, Apple of Eden, Avatar Destiny, Bayek, Big Score, Boros Guildmage, Bumi King of Three Trials, Citanul Hierophants, Cloud Key, Command Bridge, Coretapper, Curator Beastie, Cursed Recording, Darksteel Reactor, Depthshaker
Titan, Detained by Legionnaires, Drill Too Deep, Eivor, Electro, Electrodominance, Empowered Autogenerator, Etched Oracle, Faithless Looting, Fertilid's Favor, Fire Nation Palace, Firebender Ascension, Flopsie, Fumigate, Furnace Reins, Glittering
Massif, Golem Foundry, Havi, Hidden Footblade, Justice Strike, Lava Coil, Lightning Strike, Long-Range Sensor, Lux Artillery, Masked Vandal, Mindless Automaton, Mossfire Valley, Moxite Refinery, Oreplate Pangolin, Path of Ancestry, Pentad Prism, Planetarium, Rabaroo Troop, Raucous
Audience, Rebellious Captives, Slag Strider, Solar Array, Threefold Thunderhulk, Uncle Iroh, Viewpoint Synchronization, Volt Charge, What Must Be Done.
Result: one enters (Justice Strike), one false reason (Furnace Reins), two weak ones (Airbender's Reversal ignores that it saves Toph or Bumi from exile; Drill Too Deep names Abrade, which is not in the list). The rest hold.

## Independent reading (written before opening the notes, the plan or the verdicts)

- **Commander:** engine or enabler of four mana. Every nontoken artifact is a land, so each one that enters is a landfall and each one sacrificed is a land that dies. One earthbend 2 each end step. Fuel: land entries and free outlets.
- **Plan:** landfall with artifacts as extra lands; pingers; it closes with a combo turn. Archetype landfall, earthbend counters second.
- **Combos found by reading, then confirmed in Spellbook:** Nantuko with Cobra or Provisioner; Bumi with Ashaya or the Coating; Ashaya with a creature that earthbends on entry and an outlet; the Turf loop; the Coffin.
- **Recount:** 38 lands (G 21, R 17, W 17 sources, fetches included), ramp 21, 15 nontoken artifacts, 23 creatures, spells of mean value 2.56, one wipe, 8 spot answers, 5 of them at two mana or less, but only 2 of those hit a creature.
- **How it loses:** removal on Toph with the pieces in hand; exile of the land that carries Nantuko; a wide board, with one wipe; fast big creatures.

## Differences with the builder

| Point | Builder | Mine |
|---|---|---|
| Main-phase entries for Moraug | almost 3 | 0.7 on landing, 1.8 a turn after |
| Early landfall payoffs | 10 | 8 |
| Wipe insurance | 2 | 1 |
| Land recursion | 3 | 2 |
| Real answers to a big creature | 15 | 7 and the Beasts |
| Routes | 4 | 5 (Ashaya + Bumi + Bombardment) |
| Lead over iteration 3 by T10 | 11 points | 2 to 4 with opponents |

## Rules checklist

- Pool and copies: every card is owned; both swaps are free. No loans, no purchases.
- Bracket 4: PASS, two Game Changers (Crop Rotation, Drannith Magistrate); the pool owns no other. No mass land denial, no reversible card.
- `check_verdicts.py`: PASS. `plan_density.py`: PASS, with the inflated support lines above.
- Scarce copies: Path (Kilo), Swat, Godo and the Helm (Azula) are named in the allocation. None is asked back.

**Final: FIX (findings 1 to 3).**
