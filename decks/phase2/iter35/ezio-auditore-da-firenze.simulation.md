# Ezio Auditore da Firenze: whole-game simulation with opponents, iteration 3.5 (2026-12-26)

Question: is the new list (B) stronger than the deck built today (A)? Monte Carlo of whole games against three opponents, the same
model, pilot and random numbers for every list.
- A, today: `decks/phase2/ezio-auditore-da-firenze.txt`. B, new: `decks/phase2/iter35/ezio-auditore-da-firenze.txt`. C, ideal before the
  sharing: `decks/phase2/iter35/ideal/ezio-auditore-da-firenze.txt`.
- Oracle texts: `data/cache/oracle-cards-20261225220206.jsonl.gz`.

## 1. Model and parameters, FIXED at 2026-12-26 01:16 before any comparison
Before this moment only list A was run for totals (to see that games look sane). List B was only read as single game traces to check that
its cards act as printed; no total of B or C was computed.

**Success measures, chosen in advance.** Main: the table beaten by turn 10. Second: first opponent eliminated by turn 8. Third: our player
dies first. A change counts as real when the 95 % interval of the paired difference leaves out zero.

### Game
- 99 cards and the commander, 40 life, random seat, a card drawn on turn 1, 15 turns at most (a game not finished then counts as "neither").
- London mulligan, the first one free. Keep two to five lands with a black source (with two lands, also two cards of cost two or less), or one
  land with Sol Ring and a two mana rock. The fourth hand is always kept.
- Mana is real: every land and rock is a source with its colors; tapped, check, battle, show and fast lands follow their text; Signets, Sunken
  Ruins and Abstergo are filters; Headquarters pays colors only for Assassins and freerunning; Relic taps legends; the Waterskin untaps for each
  opponent; Orchard and Fellwar Stone follow the opponents' colors (two or three random colors each). Payment is an exact matching.
- Freerunning, commander tax, summoning sickness, first and double strike, trample, deathtouch, lifelink, ward, hexproof, the legend rule,
  monarch and the initiative (dungeon) are played.
- Ezio's trigger: after the combat damage (and after Slasher's halving), if the player has 10 or less life and five colors can be paid with what is
  still untapped, that player is out. Ramses wins at once if that player was attacked this turn by a real Assassin.

### Opponents (per opponent turn t; "x" is multiplied in the sensitivity runs)
| | Wide | Midrange | Control |
|---|---|---|---|
| Creatures arriving (x blockers) | 1/1 tokens: 0.6 on t2, 1.2 on t3, 1.6 from t4, up to 10; 5/5: 0.25 on t4, 0.35 later, up to 2 | 0.6 on t2, 0.75 on t3, 0.8 later, up to 7; 2/2 on t2 growing to 3/3 to 6/6 | 0.3 from t3, up to 3; 1/4, 3/3, late 5/5 |
| Spot removal aimed at us (x removal) | 0.08 | 0.14 | 0.22 |
| Sweeper, from t4 (x removal) | 0.02 | 0.04 | 0.10 |
| Removal of our artifact or enchantment (x removal) | 0.03 | 0.05 | 0.06 |
| Counters our first spell of cost 3 or more in a turn (x removal) | 0.02 | 0.04 | 0.15 |
| Chance that each able creature attacks | 0.50 (tokens: a swarm on 30 % of turns with 5 or more) | 0.45 | 0.35 |

- Mixed pod (main case): one of each, in random seats. The other three tables use three opponents of one profile.
- 20 % of nontoken creatures fly; 25 % are black (7 % also artifacts); in 25 % of wide opponents all the tokens are black.
- Removal: 60 % destroy, 25 % exile, 10 % bounce, 5 % we sacrifice. It takes our best creature (80 %) or the second. 40 % of it is cast during
  our attack. Turn 2 has half the rate. Sweepers destroy (80 %) or exile (20 %) when four or more creatures would die.
- Blocks: a block that kills or survives is taken; a fair trade is taken; tokens chump, up to half of them a turn; everything blocks when the
  attack is lethal or Ezio could finish the player. Menace needs two blockers; flying, fear and unblockable follow the rules.
- Attacks: one of the living players is chosen at random; we are chosen 1.5 times as often with a strong board and 1.5 times with no untapped
  creature, 0.4 times under a tax. Each tax lets half of their lands pay {2} per attacker. Attackers stay tapped, so they do not block us.
  Among themselves 45 % of the attacking power gets through. They never win by a combo.

### Pilot (the same rules for every list)
- Before combat it tries every castable card, equip and ability, plays the best attack in its head (which player, which attackers, which blocks)
  and does what raises that attack by more than the mana is worth. If a hit is expected, everything else waits for the second main phase.
- After combat (or with no hit in sight) it buys the best card, or the best pair it can pay, from one table of card values (attack points:
  a card drawn is 3, a damage 1 to 1.5, a player out 40). Protection spells are held when a key creature is on the battlefield.
- Tutors take Ramses first unless a land or another card is worth more; Entomb is cast only with a way to use the dead card.

### Robustness runs, also fixed in advance
Removal x0.5 and x1.5; blockers x0.5 and x1.5; black blockers x2; and 12 pilots whose card values are each moved at random by up to 30 %, to see if the
answer comes from my own table of values.

## 2. What was changed or not run after that moment
- Two rules bugs were found while reading the code after the first totals, and fixed: Overpowering Attack could be cast before combat, where it does
  nothing (hurt B and C), and Unstoppable Slasher came back from Day of Black Sun, which removes his ability (helped B and C). Effect on the mixed
  pod, B minus A, table beaten by turn 10: -0.63 ± 0.09 before, -0.63 ± 0.09 after. No parameter or card value was touched. All tables below use the fixed engine.
- **Not run**, although announced above, because the work was cut short: black blockers x2 and the 12 pilots with other card values. The second is the
  check that matters most, so the answer still depends on one table of card values, mine. The six lands were tested only together.

## 3. Tests of the engine: 41 of 41 pass
- Lands in seven cards against the hypergeometric distribution, 400,000 hands: largest error under 0.3 points (3 lands: 28.57 % and 28.57 %).
- Mana payment against brute force on random boards with Signets and Abstergo: no mismatch in 60,000 draws (boards with Sunken Ruins skipped, tested apart).
- Goldfish by hand: 99 Command Towers and Ezio take out a player on turns 12, 22 and 32; 99 Swamps on turns 16 and 44 with the trigger never paid.
- Etrata the Silencer passes eight blockers; a flyer passes ground tokens; Cover of Darkness passes red tokens and fails against black ones; one
  blocker cannot stop menace, two can. The rest are card effects (Black Sun, Haytham, Ramses, Slasher, Siege, Theater, Connections, Swat...).
- Cost, type, power, keywords and freerunning cost of all 108 card names (lands included) were compared with the Oracle file by script: no mismatch.
- During the work six tests failed first: one was the engine (one filter paying for another, fixed before any comparison), five were wrong set-ups or
  expectations in the tests.

## 4. Results
Percent of games, ± is the 95 % interval; differences are paired. "Out" means eliminated by us. In the averages a game without the event counts as turn 16.

### Mixed pod (main case), 400,000 games
| | A, today | B, new | C, ideal | B minus A | C minus B |
|---|---|---|---|---|---|
| First opponent out by turn 5 | 0.4 ± 0.0 | 0.3 ± 0.0 | 0.4 ± 0.0 | -0.02 ± 0.02 | +0.06 ± 0.01 |
| ... by turn 6 | 4.0 ± 0.1 | 3.6 ± 0.1 | 4.5 ± 0.1 | -0.38 ± 0.05 | +0.88 ± 0.04 |
| ... by turn 8 | 25.9 ± 0.1 | 22.8 ± 0.1 | 26.6 ± 0.1 | -3.15 ± 0.11 | +3.83 ± 0.09 |
| ... by turn 10 | 50.3 ± 0.2 | 45.1 ± 0.2 | 49.8 ± 0.2 | -5.13 ± 0.13 | +4.67 ± 0.12 |
| Table beaten by turn 6 | 0.7 ± 0.0 | 0.6 ± 0.0 | 0.8 ± 0.0 | -0.06 ± 0.02 | +0.16 ± 0.02 |
| ... by turn 8 | 4.9 ± 0.1 | 4.4 ± 0.1 | 5.3 ± 0.1 | -0.48 ± 0.06 | +0.90 ± 0.05 |
| ... by turn 10 (main measure) | 13.1 ± 0.1 | 12.4 ± 0.1 | 15.0 ± 0.1 | -0.63 ± 0.09 | +2.57 ± 0.08 |
| ... by turn 15 | 46.0 ± 0.2 | 46.3 ± 0.2 | 49.3 ± 0.2 | +0.36 ± 0.15 | +2.99 ± 0.13 |
| Our player dies first | 20.4 ± 0.1 | 16.4 ± 0.1 | 18.4 ± 0.1 | -3.93 ± 0.12 | +1.98 ± 0.11 |
| Not finished by turn 15 | 33.7 ± 0.1 | 37.2 ± 0.1 | 32.3 ± 0.1 | +3.58 ± 0.14 | -4.97 ± 0.13 |
| Games won through Ramses | 24.8 ± 0.1 | 24.6 ± 0.1 | 26.2 ± 0.1 | -0.21 ± 0.13 | +1.61 ± 0.12 |
| Average turn of the first elimination | 11.04 ± 0.01 | 11.39 ± 0.01 | 11.06 ± 0.01 | +0.35 ± 0.01 | -0.33 ± 0.01 |
| Average turn of the win | 14.05 ± 0.01 | 14.09 ± 0.01 | 13.86 ± 0.01 | +0.04 ± 0.01 | -0.23 ± 0.01 |
| Ezio's hits per game | 4.76 ± 0.01 | 4.79 ± 0.01 | 4.84 ± 0.01 | +0.03 ± 0.01 | +0.05 ± 0.01 |
| Five colors ready when Ezio hits a player at 10 or less | 60.8 ± 0.2 | 60.4 ± 0.2 | 61.4 ± 0.2 | | |

### Three wide boards, 200,000 games
| | A, today | B, new | C, ideal | B minus A | C minus B |
|---|---|---|---|---|---|
| First opponent out by turn 5 | 0.3 ± 0.0 | 0.3 ± 0.0 | 0.3 ± 0.0 | -0.01 ± 0.02 | +0.04 ± 0.02 |
| ... by turn 6 | 1.9 ± 0.1 | 2.3 ± 0.1 | 3.0 ± 0.1 | +0.38 ± 0.06 | +0.73 ± 0.06 |
| ... by turn 8 | 21.4 ± 0.2 | 22.3 ± 0.2 | 27.3 ± 0.2 | +0.96 ± 0.17 | +4.96 ± 0.14 |
| ... by turn 10 | 49.9 ± 0.2 | 49.9 ± 0.2 | 55.8 ± 0.2 | +0.06 ± 0.21 | +5.84 ± 0.17 |
| Table beaten by turn 6 | 0.3 ± 0.0 | 0.4 ± 0.0 | 0.5 ± 0.0 | +0.07 ± 0.03 | +0.10 ± 0.02 |
| ... by turn 8 | 5.5 ± 0.1 | 5.7 ± 0.1 | 7.2 ± 0.1 | +0.12 ± 0.09 | +1.52 ± 0.08 |
| ... by turn 10 (main measure) | 17.7 ± 0.2 | 18.0 ± 0.2 | 21.8 ± 0.2 | +0.27 ± 0.16 | +3.84 ± 0.14 |
| ... by turn 15 | 60.0 ± 0.2 | 61.6 ± 0.2 | 64.1 ± 0.2 | +1.64 ± 0.21 | +2.49 ± 0.17 |
| Our player dies first | 19.9 ± 0.2 | 17.0 ± 0.2 | 18.3 ± 0.2 | -2.95 ± 0.17 | +1.31 ± 0.15 |
| Not finished by turn 15 | 20.1 ± 0.2 | 21.4 ± 0.2 | 17.6 ± 0.2 | +1.31 ± 0.18 | -3.80 ± 0.15 |
| Games won through Ramses | 33.3 ± 0.2 | 30.5 ± 0.2 | 31.9 ± 0.2 | -2.81 ± 0.20 | +1.41 ± 0.17 |
| Average turn of the first elimination | 11.15 ± 0.01 | 11.09 ± 0.01 | 10.73 ± 0.01 | -0.06 ± 0.01 | -0.36 ± 0.01 |
| Average turn of the win | 13.41 ± 0.01 | 13.35 ± 0.01 | 13.07 ± 0.01 | -0.05 ± 0.01 | -0.29 ± 0.01 |
| Ezio's hits per game | 3.62 ± 0.01 | 4.20 ± 0.01 | 4.19 ± 0.01 | +0.59 ± 0.01 | -0.01 ± 0.01 |
| Five colors ready when Ezio hits a player at 10 or less | 63.0 ± 0.3 | 59.2 ± 0.3 | 60.6 ± 0.3 | | |

### Three midrange boards, 200,000 games
| | A, today | B, new | C, ideal | B minus A | C minus B |
|---|---|---|---|---|---|
| First opponent out by turn 5 | 0.3 ± 0.0 | 0.3 ± 0.0 | 0.3 ± 0.0 | -0.03 ± 0.02 | +0.06 ± 0.02 |
| ... by turn 6 | 2.9 ± 0.1 | 2.8 ± 0.1 | 3.5 ± 0.1 | -0.13 ± 0.06 | +0.74 ± 0.06 |
| ... by turn 8 | 21.7 ± 0.2 | 19.9 ± 0.2 | 23.8 ± 0.2 | -1.79 ± 0.16 | +3.90 ± 0.14 |
| ... by turn 10 | 45.1 ± 0.2 | 41.7 ± 0.2 | 46.5 ± 0.2 | -3.37 ± 0.20 | +4.81 ± 0.17 |
| Table beaten by turn 6 | 0.5 ± 0.0 | 0.5 ± 0.0 | 0.6 ± 0.0 | -0.00 ± 0.03 | +0.11 ± 0.02 |
| ... by turn 8 | 4.4 ± 0.1 | 4.1 ± 0.1 | 5.0 ± 0.1 | -0.33 ± 0.08 | +0.97 ± 0.07 |
| ... by turn 10 (main measure) | 12.6 ± 0.1 | 12.3 ± 0.1 | 14.8 ± 0.2 | -0.37 ± 0.14 | +2.57 ± 0.12 |
| ... by turn 15 | 38.2 ± 0.2 | 40.1 ± 0.2 | 42.0 ± 0.2 | +1.84 ± 0.21 | +1.90 ± 0.18 |
| Our player dies first | 46.3 ± 0.2 | 40.7 ± 0.2 | 42.1 ± 0.2 | -5.56 ± 0.22 | +1.36 ± 0.19 |
| Not finished by turn 15 | 15.5 ± 0.2 | 19.2 ± 0.2 | 15.9 ± 0.2 | +3.72 ± 0.18 | -3.27 ± 0.16 |
| Games won through Ramses | 20.7 ± 0.2 | 21.2 ± 0.2 | 22.4 ± 0.2 | +0.47 ± 0.18 | +1.19 ± 0.16 |
| Average turn of the first elimination | 11.63 ± 0.01 | 11.83 ± 0.01 | 11.51 ± 0.01 | +0.19 ± 0.01 | -0.32 ± 0.01 |
| Average turn of the win | 14.27 ± 0.01 | 14.25 ± 0.01 | 14.05 ± 0.01 | -0.02 ± 0.01 | -0.20 ± 0.01 |
| Ezio's hits per game | 3.99 ± 0.01 | 4.15 ± 0.01 | 4.19 ± 0.01 | +0.16 ± 0.01 | +0.04 ± 0.01 |
| Five colors ready when Ezio hits a player at 10 or less | 60.3 ± 0.3 | 60.3 ± 0.3 | 60.9 ± 0.3 | | |

### Three control boards, 200,000 games
| | A, today | B, new | C, ideal | B minus A | C minus B |
|---|---|---|---|---|---|
| First opponent out by turn 5 | 0.2 ± 0.0 | 0.2 ± 0.0 | 0.2 ± 0.0 | -0.01 ± 0.02 | +0.03 ± 0.01 |
| ... by turn 6 | 1.6 ± 0.1 | 1.4 ± 0.1 | 1.8 ± 0.1 | -0.23 ± 0.05 | +0.39 ± 0.04 |
| ... by turn 8 | 12.0 ± 0.1 | 10.1 ± 0.1 | 12.4 ± 0.1 | -1.94 ± 0.12 | +2.30 ± 0.10 |
| ... by turn 10 | 27.5 ± 0.2 | 23.5 ± 0.2 | 27.5 ± 0.2 | -4.01 ± 0.17 | +3.94 ± 0.14 |
| Table beaten by turn 6 | 0.2 ± 0.0 | 0.2 ± 0.0 | 0.2 ± 0.0 | -0.02 ± 0.02 | +0.06 ± 0.02 |
| ... by turn 8 | 1.9 ± 0.1 | 1.6 ± 0.1 | 2.1 ± 0.1 | -0.27 ± 0.05 | +0.44 ± 0.05 |
| ... by turn 10 (main measure) | 6.1 ± 0.1 | 5.3 ± 0.1 | 6.7 ± 0.1 | -0.77 ± 0.10 | +1.45 ± 0.09 |
| ... by turn 15 | 29.9 ± 0.2 | 26.9 ± 0.2 | 31.0 ± 0.2 | -2.98 ± 0.19 | +4.08 ± 0.17 |
| Our player dies first | 0.1 ± 0.0 | 0.0 ± 0.0 | 0.1 ± 0.0 | -0.08 ± 0.01 | +0.07 ± 0.01 |
| Not finished by turn 15 | 70.0 ± 0.2 | 73.1 ± 0.2 | 68.9 ± 0.2 | +3.05 ± 0.19 | -4.15 ± 0.17 |
| Games won through Ramses | 15.0 ± 0.2 | 14.0 ± 0.2 | 16.0 ± 0.2 | -1.06 ± 0.16 | +1.97 ± 0.15 |
| Average turn of the first elimination | 12.86 ± 0.01 | 13.22 ± 0.01 | 12.88 ± 0.01 | +0.36 ± 0.01 | -0.34 ± 0.01 |
| Average turn of the win | 14.91 ± 0.01 | 15.03 ± 0.01 | 14.84 ± 0.01 | +0.13 ± 0.01 | -0.19 ± 0.01 |
| Ezio's hits per game | 4.77 ± 0.01 | 4.50 ± 0.01 | 4.65 ± 0.01 | -0.27 ± 0.01 | +0.15 ± 0.01 |
| Five colors ready when Ezio hits a player at 10 or less | 65.9 ± 0.3 | 66.8 ± 0.3 | 67.5 ± 0.3 | | |

**Reading.** B is not clearly stronger than A. In the mixed pod it beats the table by turn 10 slightly less often and takes the first
opponent out later; it dies less often, and by turn 15 the two lists have won the same share within half a point. It is a slower, safer deck. Against
wide boards, the place where he lost, B is ahead but by little; against control it is behind on every measure of speed.

## 5. One change at a time (mixed pod, 400,000 games)
What the NEW card or group adds to B against the old one (the sign is already turned: plus is good for the new card, except in the last column).

| New | Old | Table by turn 10 | Table by turn 15 | First out by turn 10 | We die first | Verdict |
|---|---|---|---|---|---|---|
| Cover of Darkness | Hidden Footblade | +0.55 ± 0.04 | +1.40 ± 0.06 | -0.03 ± 0.05 | -0.60 ± 0.05 | helps |
| Day of Black Sun | Mephitic Vapors | -0.01 ± 0.02 | +0.04 ± 0.05 | -0.22 ± 0.03 | -0.77 ± 0.04 | even on wins, safer |
| Frostcliff Siege | Haunted Cloak | +0.27 ± 0.04 | +0.63 ± 0.06 | -0.26 ± 0.05 | -0.07 ± 0.05 | helps the win, slower first kill |
| Overpowering Attack | Rally the Peasants | +0.41 ± 0.03 | +0.85 ± 0.06 | +0.12 ± 0.04 | -0.31 ± 0.04 | helps |
| Haytham Kenway | Talisman of Progress | -0.33 ± 0.04 | -0.45 ± 0.07 | -0.72 ± 0.06 | -0.63 ± 0.05 | hurts speed, safer |
| Go for the Throat | Rakdos Signet | -0.22 ± 0.03 | -0.33 ± 0.06 | -0.66 ± 0.05 | -0.45 ± 0.05 | hurts speed, safer |
| Viewpoint Synchronization | Orzhov Signet | +0.12 ± 0.04 | +0.35 ± 0.07 | +0.05 ± 0.05 | -0.08 ± 0.05 | helps a little |
| Theater of Horrors | Black Market Connections | -1.12 ± 0.04 | -0.91 ± 0.06 | -2.28 ± 0.06 | -1.32 ± 0.05 | **hurts most** |
| Foreboding Ruins, Radiant Summit, Choked Estuary, Jungle Shrine, 2 Forest | Sulfur Falls, Glacial Fortress, Swamp, Island, 2 Plains | -0.55 ± 0.07 | -1.51 ± 0.11 | -1.30 ± 0.10 | +0.62 ± 0.08 | **hurts** |

- The two causes are Theater of Horrors for Black Market Connections and the six lands. The lands cost blue and white sources (Island, Glacial Fortress,
  Sulfur Falls, Plains) that cast this deck's cards; the earlier mana check measured only {B}{B} and the five colors, not the casting of the hand. That
  explanation is my reading, not a measurement.
- The cards against a wall do what they were chosen for: Cover, Overpowering Attack and Frostcliff Siege all raise the wins.

## 6. The contested copies: what each adds to B (mixed pod, 400,000 games)
Every card to remove was in B, so no pair was replaced.

| In | Out | Table by turn 10 | Table by turn 15 | First out by turn 10 | We die first |
|---|---|---|---|---|---|
| Black Market Connections | Theater of Horrors | +1.12 ± 0.04 | +0.91 ± 0.06 | +2.28 ± 0.06 | +1.32 ± 0.05 |
| Path to Exile | Go for the Throat | +0.06 ± 0.02 | +0.12 ± 0.04 | +0.10 ± 0.03 | -0.01 ± 0.04 |
| Kolaghan's Command | Golgari Signet | -0.06 ± 0.03 | +0.18 ± 0.06 | -0.42 ± 0.05 | +0.03 ± 0.05 |
| Swan Song | Get Out | +0.33 ± 0.03 | +0.65 ± 0.05 | +0.80 ± 0.04 | +0.13 ± 0.04 |
| Deflecting Swat | Imp's Mischief | +0.34 ± 0.03 | +0.40 ± 0.05 | +0.68 ± 0.04 | -0.35 ± 0.04 |
| Relic of Legends | Bender's Waterskin | +0.25 ± 0.02 | +0.39 ± 0.04 | +0.34 ± 0.03 | +0.02 ± 0.03 |
| **All six** | | +2.12 ± 0.07 | +2.69 ± 0.11 | +3.76 ± 0.10 | +1.00 ± 0.09 |

B with all six against A: table by turn 10 14.6 % against 13.1 %, by turn 15 49.0 against 46.0, first out by turn 10 48.9 against 50.3, we die first 17.4 against 20.4.

## 7. Sensitivity (mixed pod, 200,000 games each)
| Opponents | Table by turn 10: A / B / B+six | B minus A | B+six minus A | First out by turn 10: B minus A | We die first: B minus A |
|---|---|---|---|---|---|
| removal x0.5 | 28.7 / 29.0 / 32.3 | +0.28 ± 0.18 | +3.60 ± 0.18 | -3.55 ± 0.17 | -3.37 ± 0.16 |
| removal x1.5 | 5.1 / 4.6 / 5.5 | -0.52 ± 0.09 | +0.44 ± 0.10 | -4.02 ± 0.16 | -3.94 ± 0.16 |
| blockers x0.5 | 17.8 / 16.5 / 19.4 | -1.26 ± 0.15 | +1.58 ± 0.15 | -5.46 ± 0.18 | -0.70 ± 0.06 |
| blockers x1.5 | 10.1 / 9.8 / 11.3 | -0.33 ± 0.12 | +1.20 ± 0.13 | -4.61 ± 0.19 | -4.78 ± 0.21 |
| both x0.5 | 37.9 / 36.9 / 40.9 | -1.02 ± 0.18 | +2.97 ± 0.19 | -3.55 ± 0.15 | -0.43 ± 0.05 |
| both x1.5 | 3.9 / 3.6 / 4.3 | -0.36 ± 0.08 | +0.33 ± 0.09 | -3.41 ± 0.16 | -4.91 ± 0.20 |

On the main measure A stays ahead of B in five of six settings by 0.3 to 1.3 points; with removal at half B leads by 0.3. A is always faster to the first
elimination and always dies more. B with the six copies beats the table more often than A in all six. The absolute percentages move a lot (4 to 38 points for
A), so they are not a forecast of his win rate; only the comparisons are worth reading.

## 8. Simplifications, and which list they favor
| Simplification | Favors |
|---|---|
| Opposing creatures are only bodies: no engines, commanders or combos to answer, so removal, sweepers and counterspells earn too little | A (it has more rocks and fewer answers) |
| Mortify, Utter End and Assassin's Trophy hit only creatures; no opponent plays taxes or lock pieces | neutral (same cards in A and B) |
| The pilot buys by a fixed table of values and looks one attack ahead; it does not plan two turns or hold a land for Theater of Horrors | A slightly (Theater, Overpowering Attack need planning) |
| Hidden Footblade is cast only in the main phase and its first strike is left out | B slightly |
| No opponent wins by a combo, so slow games are not punished | B (it wins later) |
| Hits of Etrata, Deadly Fugitive give a plain 2/2 that is never turned up; disguise (Arno, Bayek), Path of Ancestry's scry and Hakoda's look at the library are left out | neutral |
| Shao Jun's Rope Dart is used once per turn cycle with the artifacts left untapped | neutral |
| Swan Song and Mana Leak stop only removal and sweepers, never a threat; the Mischief and the Swat always find an opposing creature | against Swan Song, for the other two |
| Haystack also taps the creature it saves; Kolaghan's Command destroys no artifact | against those cards |

## 9. How far to trust it
- The intervals cover only chance, not errors of the model. Gaps under about one point, such as B against A by turn 10, can turn with another
  pilot or table; read them as "level".
- More solid, because they hold in every sensitivity run of the mixed pod: B is slower to the first elimination and dies less. The size of the gain from Connections over
  Theater is the largest of all single swaps, but it was measured in the base setting only.
- Least solid: the value of removal and counterspells, and with it Go for the Throat against Rakdos Signet.
- No real game was used to check the model. Code (temporary folder, may be cleaned):
  `C:/Users/Usuario/AppData/Local/Temp/claude/dbd938bef9190e9c/1e7b0ae2-e522-4c09-97d2-40efe09a9152/scratchpad/sim-ezio`.

## Final list (step 5b, 2026-12-26)

Same frozen model, mixed pod. Main table 400,000 games per list, the others 150,000. Of 100 games: final list / iteration 3.

| Table | Ezio wins by turn 10 | Wins by turn 15 | First opponent out by turn 8 | Ezio dies first |
|---|---|---|---|---|
| Main | 15.4 / 13.1 | 50.1 / 46.0 | 27.3 / 25.9 | 16.9 / 20.4 |
| Half the removal | 34.1 / 28.7 | 76.6 / 71.7 | 54.9 / 52.7 | 11.9 / 15.4 |
| Half more removal | 5.9 / 5.1 | 25.1 / 22.9 | 11.5 / 10.8 | 17.4 / 20.4 |
| Half the blockers | 20.4 / 17.8 | 64.1 / 61.9 | 31.5 / 30.2 | 1.3 / 1.7 |
| Half more blockers | 12.1 / 10.2 | 34.5 / 30.5 | 24.7 / 23.3 | 42.6 / 47.5 |
| Half of both | 43.0 / 37.9 | 88.7 / 87.0 | 59.9 / 58.2 | 0.7 / 1.1 |
| Half more of both | 4.5 / 3.9 | 16.5 / 14.8 | 10.2 / 9.6 | 42.3 / 46.2 |

Lands on the final spells, change by turn 10: iteration 3 lands instead of the draft's +0.7; then Underground River for Hinterland Harbor +0.3 and Sulfurous Springs for Woodland Chasm +0.25.
Tested and left out: a Talisman for Haytham Kenway (+0.3 wins by turn 10, +0.7 deaths) and for Go for the Throat (the same); the model undervalues removal, so the answers stay.
