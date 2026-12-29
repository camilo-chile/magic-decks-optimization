# Ezio Auditore da Firenze: build notes, iteration 3.5 step 3.2 (2026-12-25)

> **Read this first (2026-12-27).** The list that is played is the one of the LAST section, "Final list of the optimality round"; every earlier section is history. The sections before "Final list" describe the ideal draft in `iter35/ideal/`, not the list that is played. The play guide is written from
> the `.txt`, the `.plan.json` and the "Final list" section, never from the older sections.

Files: `.blind.txt` (list saved before today's deck was opened), `.txt` (current draft, 100 cards), `.plan.json`, `.verdicts.json`,
`.verdicts.md`. All owned copies are treated as free; section 8 says what happens when they are not.

## 1. Checks (2026-12-25, on this list)
| Check | Result |
|---|---|
| `check_verdicts.py check` | PASS: 85 cards in, 767 out (177 full verdicts, 590 short) |
| `plan_density.py` | PASS, 0 failures, 3 warnings (section 6) |
| `check_phase2_bracket.py` | PASS: floor 3, target 3, no extra turns, no land denial, no reversible card. It prints 0 Game Changers, the true count is **1** |

**Entomb is a Game Changer now.** The live Scryfall search `is:gamechanger` (read 2026-12-25) returns 59 cards; the local bulk file is
from October and the script reads that file. Entomb is on the live list. The deck stays legal (1 of 3), but the script's count is stale
for every deck; the bulk file needs a refresh before the lists are final. Owned cards on the live list: Entomb, Crop Rotation,
Drannith Magistrate, Narset Parter of Veils. The last three have a full verdict; none beats a card of the list.

## 2. Profile and plan
- Commander: {1}{B}, 3/2 menace. Any hit by an Assassin or commander makes Assassin spells cost {B}{B} that turn. When Ezio connects with a
  player at 10 life or less, {W}{U}{B}{R}{G} removes that player (life is checked after all the combat damage).
- Archetype `combat_attackers` with `alternate_kill` as a second plan; the commander is the attack engine.
- Plan: Ezio on turn 2, connect from turn 3, chain Assassins for {B}{B} after combat, carry the team past the blockers onto one player
  until Ezio's trigger or plain damage removes him; with Ramses on the battlefield that first elimination wins the game.
- Pieces: 22 Assassins + Ezio, 17 ways past a wide board, 17 ways past big creatures, 10 draw, 14 removal, 1 wipe, 8 protection, 6
  defenses for the turn after the attack, 10 pieces against a wipe.

### Three players to 10 life
| Way | Cards | Reach |
|---|---|---|
| All three opponents, no combat | Arbaaz Mir (31 more historic cards in the 63 nonland slots), Shao Jun (1 to each per two artifacts) | 5 to 10 each in a long game |
| One player at once | Magister Sphinx (to 10), Unstoppable Slasher (half) | one player per hit or entry |
| Damage | Arno +2/+0, Ramses +1/+1, Bayek double strike, Overpowering Attack, Siege +1/+0 | 30 damage to one player is two or three attacks of a team of four |
| No need for the other two | Ramses | the first elimination wins |

The honest reading: without Ramses the deck must repeat the work three times, and that is slow. Ramses is drawn or found by Diabolic
Tutor in 28 % of games by 15 cards seen and 36 % by 20 (no draw engines counted); Entomb adds a third way whenever one of seven ways to use a
dead Assassin is there (Restart Sequence, Layla, Jacob, Altair, The Revelations, Kolaghan's Command, Abstergo).

## 3. Win lines
1. Ramses on the battlefield + an Assassin attacks each opponent that may die + one elimination = win. Copies that ENTER attacking
   (Altair, Jacob's tokens) did not attack: declare a real Assassin at the player who will die.
2. Magister Sphinx (or Slasher's hit) + Ezio connects + {W}{U}{B}{R}{G}. The Sphinx comes back for {1}{B} with Restart Sequence. This is the
   one Commander Spellbook combo of the list (late, allowed).
3. Arno or Bayek + Overpowering Attack: two full combats with doubled damage or +2/+0 each.
4. Entomb for Blade of Vengeance or Ramses with Altair or Jacob on the battlefield: a five or four drop for one mana, repeated by Altair.
5. Arbaaz Mir and Shao Jun for the last points through any wall.

## 4. Mana
36 lands, 6 rocks (Sol Ring, Signet, Fellwar, Lantern, Relic, Sphere), Viewpoint Synchronization, Black Market Connections. Two lands always enter
tapped (Path of Ancestry, Jungle Shrine). Average mana value of the 63 nonland cards 2.90 at full price (1: 8, 2: 17, 3: 19, 4: 13, 5: 5, 7: 1);
most Assassins cost {B}{B} after a hit.

| Lands that make | W | U | B | R | G |
|---|---|---|---|---|---|
| New list | 12 | 13 | 24 | 13 | 10 |
| Today | 13 | 14 | 22 | 10 | 9 |

Simulation of lands and rocks only (40,000 games, natural draws, no draw spells, no Treasures; Brotherhood Headquarters never pays the trigger):

| | Ezio on turn 2 | {B}{B} on turn 3 | {W}{U}{B}{R}{G} turn 6 | turn 7 | turn 8 | turn 9 |
|---|---|---|---|---|---|---|
| New list | 90 % | 72 % | 43 % | 54 % | 62 % | 69 % |
| Today | 87 % | 64 % | 44 % | 54 % | 62 % | 69 % |
| New list with every fallback of section 8 | 86 % | 65 % | 41 % | 52 % | 60 % | not run |

(The fallback row was run with Orzhov Signet in the Relic's slot, not Bender's Waterskin.)

So three Signets and a Talisman leave without cost to the kill, and the early turns improve. The payment is a coin flip on turn 7: the kill turn is
normally 7 to 9, and beatdown must do the work before.

## 5. Mulligan and play pattern
Keep: two to five lands with a black source, and a play by turn 2 (Ezio counts, so nearly every such hand has it). Best hands: Hookblade Veteran or
Basim, or Ezio plus one way past a blocker. Send back: no black source; one land without Sol Ring and a cheap rock.
Opening hands: 20 % have none or one land, 79 % have two to five. Twenty seeded hands read by hand: 12 keeps, 1 doubtful (two lands, one
tapped and one that filters), 7 mulligans (5 for lands, 2 for black). The first mulligan is free in most pods.

1. Turns 1-2: Veteran, Basim, Spy or a rock; Ezio on turn 2.
2. Turn 3: attack the player with the fewest blockers; {B}{B} after combat for the best Assassin (Ramses early only if nothing better: he draws removal).
3. Turns 4-6: a draw engine (Piracy, Siege, Blade of Vengeance), one tax, then the attack again. Never leave zero blockers against two armies
   without a tax or Royal Assassin.
4. Kill turn: count five colors first, tap Relic of Legends with Assassins just cast, attack all who may die with a real Assassin.

### Paper games (seeded draws, hands 2, 4, 5, 6, 8; walked by hand, one player, opponents as described)
| Hand | What happened |
|---|---|
| 4 | Ezio turn 2, connects turn 3, Blade of Vengeance for {B}{B} the same turn; two cards a turn from turn 4 and Overpowering Attack on turn 5 |
| 2 | Veteran turn 1, Ezio and Basim by turn 3, but only one black source until turn 4; then Etrata, Jacob or Ramses each turn |
| 5 | Desmond and Ezio, Slasher on turn 3, Eagle Vision turn 4; green and white arrive late, so the kill is damage |
| 8 | Signet turn 2, Ezio turn 3, stuck on three lands to turn 6; Slasher and Basim still go on |
| 6 | The slow one: single black source until turn 5; Cover of Darkness and Spy connect, no freerunning chain before turn 5 |

Disrupted: (a) Ezio dies on turn 3: Veteran, Basim, Spy, Slasher or Ratonhnhaké꞉ton restart freerunning, Ezio costs four; the kill waits a turn cycle. (b) A
wipe on turn 5: Slasher returns by himself, Desmond is bigger, Restart Sequence, Layla and The Revelations rebuild; without any of them (30 % by 15
cards) the deck is close to starting again. (c) An opponent's attack tax or lock piece: Mortify, Utter End and
Assassin's Trophy remove it, Arbaaz and Shao Jun go around it.

### The two boards that beat him
- **Eight or more small blockers.** 17 cards pass (91 % to have one by 12 cards), but only Cover, Gauntlet, Siege, Black Sun and Secret Tunnel carry more
  than one attacker. Cover fails against black or artifact tokens; then Black Sun with X = 0 is the answer.
- **Two big creatures.** Seven instants at one to four mana, Haytham (both, if they belong to different players), Etrata, Royal Assassin after they attack.
  Four of the seven instants are multicolored, for a commander with protection from monocolored.

### Gauntlet, honest view
| Opponent | View |
|---|---|
| Creature midrange, one blocker a turn | Favored: evasion and draw run ahead |
| Go-wide tokens | Better than today (Cover, Black Sun), still the test |
| Heavy removal, control | Even: cheap threats and four answers on the stack, but no card advantage without a hit |
| Fast combo | Behind: two counterspells plus Swat; it must race |
| Lifegain or pillow fort | The Sphinx and Slasher ignore life totals; a tax on my attack hurts most |

## 6. Gate warnings
| Warning | Reason |
|---|---|
| Haste 3 of 4 (Boots, Siege, Queen Marchesa) | Assassins are cast after combat for {B}{B}, so haste matters for Ezio recast and little else; Hidden Footblade or the Cloak would be the fourth and lose to the cards that replace them |
| Team evasion 5 of 6 (Cover, Gauntlet, Siege, Black Sun, Secret Tunnel) | The other owned cards (Bleeding Effect, Garruk's Uprising, Turnabout) are worse than a single-creature way at a third of the mana. Today's deck has 3 of 6 by its own notes |
| Ramp 8 of 10 | The simulation gives the same payment odds as today's ten sources |

## 7. Comparison with today's deck
18 nonbasic cards come in and 15 go out; two Swamps, two Plains and an Island go, two Forests come. Every pair and margin is in `.verdicts.md`. Clear: Day of Black Sun for Mephitic Vapors, Overpowering Attack
for Rally the Peasants, Frostcliff Siege for Haunted Cloak, Deflecting Swat for Imp's Mischief, Viewpoint Synchronization for Golgari Signet, Kolaghan's
Command for Rakdos Signet, Path to Exile for Orzhov Signet, Cover of Darkness for Hidden Footblade. Slight: Swan Song for Get Out, Relic of Legends for
Bender's Waterskin, Haytham Kenway for Talisman of Progress.

What drops: turn 2 rocks (seven rocks of two mana or less became three) and one single-target haste piece. What pays for it: better black on turn 3, three more removal cards, three team
evasion pieces, a wipe that spares my team.

The blind list had seven other cards. On the comparison today's card stayed each time, as a tie or better: Ravenloft Adventurer, Hakoda, Magister Sphinx,
Waterbender Ascension, Mana Leak, Commander's Sphere and Abstergo Entertainment over Adéwalé, Theater of Horrors, Eivor, Enter the Enigma, Assassin Initiate,
Drannith Magistrate and Sunpetal Grove. For the Sphinx a measurement decided (Commander Salt 4.6 with Eivor, 6.5 with the Sphinx, 2026-11-15).
Honesty note: notes on older Ezio versions, read in part A as the brief asks, name some of his past cards, so "blind" means blind to today's list, not to his history.

### Owner's cards
In: The Revelations of Ezio, Royal Assassin, Mortify, Utter End, Commander's Sphere, Mana Leak, Evie and Jacob Frye, Coastal Piracy, Propaganda, Ghostly Prison,
Eagle Vision, Chromatic Lantern, Arbaaz Mir, Ratonhnhaké꞉ton, Frostcliff Siege, Kolaghan's Command, Overpowering Attack, Cover of Darkness. Out, each with a full
verdict: Lydia Frye, Tome of Legends, Torrential Gearhulk, Aether Gale, Mystical Teachings, Adéwalé, Deadeye Navigator, Horizon Stone, Seismic Tutelage, The Earth King and the rest.

**Cover of Darkness against the other team evasion.** It is the only one that is permanent, cheap and works for the whole team without a condition. Limits:
black creatures and artifact creatures still block, and it does nothing for Haytham, Hakoda, the Sphinx and Thopteryx (the last two fly). Against a black
token deck it is weak. It earns the slot over any other use of two mana in this list.

### Second pass: the ten weakest in against the ten strongest out
| In, argued against | Best rival, argued for | Result |
|---|---|---|
| Haytham Kenway | Adéwalé: always a second body, {B}{B} | Stays: up to three blockers leave; if he dies they return, which is his real weakness |
| Kolaghan's Command | Adéwalé | Stays, nearly even: it is instant, answers an artifact and uses Entomb |
| Waterbender Ascension | Theater of Horrors: a card a turn sooner | Stays: it creates the hit, the Theater needs one |
| Mechanical Glider | Enter the Enigma: one mana and a card | Stays: every turn, not one |
| Enter the Avatar State | Get Out | Stays: one white mana, connects or saves |
| Entomb | Adéwalé | Stays: 70 % to have a use by 15 cards; dead otherwise, and it takes a Game Changer slot nobody else wants |
| Magister Sphinx | Eivor: 7 haste trample | Stays (tie on the table, measured on Salt) |
| Commander's Sphere | Loyal Inventor | Stays: mana now, card later |
| Gold-Forged Thopteryx | Assassin Initiate | Stays: ward for twenty legends |
| Secret Tunnel | Rogue's Passage | Stays: two creatures for the same {4} |

No swap came out of it. Go for the Throat, Lydia Frye and Rooftop Bypass were argued too and lost to Terminate, Ratonhnhaké꞉ton and Aya.

## 8. Scarce copies
"Adds here": high = the deck loses a function without it.

| Card (holder today) | Adds here | Fallback |
|---|---|---|
| Cover of Darkness (free) | high | Hidden Footblade |
| Day of Black Sun (Azula) | high | Mephitic Vapors |
| Frostcliff Siege (Azula) | high | Haunted Cloak |
| Path to Exile (Toph) | medium | Go for the Throat (free) |
| Deflecting Swat (Azula) | medium | Imp's Mischief |
| Kolaghan's Command (Azula) | low to medium | Adéwalé (free), nearly even |
| Swan Song (Azula) | low to medium | Get Out |
| Relic of Legends (Kilo) | low | Bender's Waterskin |
| Underground River, Sulfurous Springs, Sunken Ruins, Choked Estuary, Foreboding Ruins (Azula) | medium as a group: +7 points of {B}{B} on turn 3 | Hinterland Harbor, Sulfur Falls, Woodland Chasm, two Swamps |
| Arbaaz Mir (two copies, Toph and Ezio today) | high | none equal; keep one here |
| Propaganda, Ghostly Prison, Swords, Terminate, Mana Leak, Lantern, Boots, Commander's Sphere | as today | as assigned today |

Free today and in the list: Cover of Darkness, Overpowering Attack, Viewpoint Synchronization, Haytham Kenway, Jungle Shrine, Radiant Summit.

**With every fallback at once** the deck is today's list plus Cover of Darkness, Overpowering Attack, Viewpoint Synchronization, Haytham, Adéwalé, Go for the Throat and two
lands, for Footblade, Rally, three Signets and the Talisman. That list also passes `plan_density.py` (checked on a scratch copy). {B}{B} on turn 3 is level with today; the payment is about two
points lower on turn 7. Judged as a whole: at least as strong as today, because the lost points are small and Cover answers the board that beat him. If only one or two of
Azula's cards can move, the order is Day of Black Sun, Frostcliff Siege, the duals, Deflecting Swat.

## 9. Real power
Not measured. Today's deck was estimated at 7.2 to 7.7 before the Sphinx came in. My judgment: a few tenths above it with all the copies, slightly above or equal with every fallback.
Commander Salt may not move, since the win lines are the same, and fewer Signets could lower its mana reading; measure before deciding. Confidence medium-low.

## 10. Rules points
- Brotherhood Headquarters casts Assassins and freerunning cards, not the {W}{U}{B}{R}{G} trigger (Ezio's trigger is not an activated ability).
- Relic of Legends taps untapped legends without the tap symbol of the creature, so summoning sick ones count.
- Black Market Connections' changeling is an Assassin: its hits turn freerunning on and Coastal Piracy draws.
- Day of Black Sun with X = 0 also destroys my own tokens and Etrata's face down cards.
- Haytham's exile ends when he leaves the battlefield: the creatures come back untapped, so attack on the turn he lands.

## 11. Sources
The blind pool (858 cards, read in full), the triage, Oracle texts of the local bulk; EDHREC pages of Ezio (upgraded, optimized) and Ramses, read 2026-12-25; Commander
Spellbook; live Scryfall Game Changer list; the project's deckbuilding research, owner lessons, gate review and play reviews; for part B today's list, notes and the owner's card review. Triage reasons corrected: 10 short
reasons rewritten because they were false or incomplete, 16 rejected cards raised to a full verdict, Hakoda and Mechanical Glider put in the list.

## After the sharing (2026-12-26)

The list above was the ideal draft (kept in `iter35/ideal/`). The real list, with the copies left after the sharing (`allocation.md`):

- Lost to Azula: Black Market Connections, Kolaghan's Command, Deflecting Swat, Swan Song, Underground River, Sulfurous Springs, Sunken Ruins. Lost to Kilo: Path to Exile, Relic of Legends.
- In their place: Theater of Horrors, Golgari Signet, Imp's Mischief, Get Out, Go for the Throat, Bender's Waterskin, Hinterland Harbor, Woodland Chasm, a Swamp.
- Kept: Cover of Darkness, Day of Black Sun, Frostcliff Siege, Diabolic Tutor, Fellwar Stone, Choked Estuary, Foreboding Ruins.
- Mana, same script: Ezio on turn 2 87 %, {B}{B} on turn 3 67 %, the full payment on turn 7 55 % (iteration 3: 87, 65, 54). The mana of the draft was a little better only for the {B}{B} turn (72 %).
- Godo with Helm of the Host, Moraug and Mindslaver have a full verdict now; all stay out.
- Gate: PASS with three notes: haste 3 (the Siege gives it to the whole team), team evasion 5, ramp 8 (seven rocks and Viewpoint Synchronization; the payment odds hold). Bracket check PASS.
- Judgment: clearly stronger than iteration 3, above all against a wall of blockers. One step down: Theater of Horrors for Black Market Connections.

## Final list (step 5b, 2026-12-26)

- After the review and the whole-game simulation: Theater of Horrors -> Black Market Connections, Imp's Mischief -> Deflecting Swat (both from Azula), Get Out -> Path to Exile, Bender's Waterskin -> Relic of Legends
  (from Kilo's share).
- Lands: those of iteration 3 with two changes, Hinterland Harbor -> Underground River and Woodland Chasm -> Sulfurous Springs. The draft's Jungle Shrine, Radiant Summit, Choked Estuary and Foreboding Ruins measured worse.
- Whole-game simulation, final list against iteration 3 (`ezio-auditore-da-firenze.simulation.md`): wins by turn 10 15.4 against 13.1, by turn 15 50.1 against 46.0, dies first 16.9 against 20.4.
- Three rocks less cost about a quarter of a mana on turns 4 to 6; the Connections and the Relic give part of it back. The five-color payment is level with iteration 3.
- Frostcliff Siege is played for +1/+0, trample and haste; it does not count as draw.
- **Last change (2026-12-26, after the comparison with every older version):** Haytham Kenway -> Adéwalé, Breaker of Chains and Haystack -> Thorn of the Black Rose. Wins by turn 10
  16.5 against 15.4 before the change, by turn 15 53.3 against 50.0, dies first 15.6 against 16.7; ahead in every scenario (`decks/reports/versions-iter35-20261226.md`). It replaces what
  the older sections say about Haytham, Haystack, Adéwalé and Thorn. Etrata, the Silencer stays: against Haystack she is level on wins and safer, and the simulator undervalues removal.
  Lion Vulture was argued for her slot (+1.4 by turn 15) and stays out: always four mana, turn 9 on average, no draw in 22 of a hundred games, and slow when the owner played it.
- Gate PASS with three warnings (haste 3, team evasion 5, ramp 9; each one short of the profile). Bracket check PASS, floor 3.

## Final list of the optimality round (2026-12-27)

Against the list of 2026-12-26 (`decks/phase2/iter35/`):
- In: Eivor, Wolf-Kissed; Raven Eagle; Adrestia; Godo, Bandit Warlord; Helm of the Host; 3 Swamp.
- Out: Mechanical Glider; Gold-Forged Thopteryx; Hakoda, Selfless Commander; Utter End; Mana Leak; Prairie Stream; Sulfur Falls; Glacial Fortress.
- Whole deck, W = wins by turns 8 to 15 per 100 simulated games (it compares lists, it is not a real win rate): +7.85 [7.48, 8.23] against the list of 2026-12-26, +13.29 [12.83, 13.75] against iteration 3.
- Commander Salt, 2026-12-27: 6.1 (6.5 before; the owner's floor is 6.0).
- Day of Black Sun stays although another card measures +0.61 in its seat: it is the only board wipe of the deck.
- Reason of every card, in or out: `decks/phase2/optimal/ezio-auditore-da-firenze.reasons.json` and `.expert.json` (measured before the copies were shared; the swaps decided in the sharing step are in `owner-decisions.md` and `next-purchase.md` section 6).
- Consistency gate PASS, Bracket 4 check PASS, all copies owned.
- 2026-12-28: Origin of the Hidden Ones and Lion Vulture enter for Godo and Helm of the Host, which only pay as a pair (each alone about -0.8 against a normal card). Price against the list with the pair: -2.19 W [-2.45, -1.92]; still about 10 W over iteration 3. Commander Salt 6.5.
