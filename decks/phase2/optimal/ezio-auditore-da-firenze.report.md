# Ezio Auditore da Firenze: optimality round, 2026-12-27

**Result: today's list with two changes, Eivor for Mechanical Glider and three Swamps for three lands without black.** W (wins by turns 8 to 15 per 100 simulated games, 60 % generic pods and 40 % friends' pod; it compares lists, it is not a real win rate) goes from 27.5 to **30.8: +3.33 [3.20, 3.45]**. All intervals are 99 %.

| Check | Result |
|---|---|
| Plan check (`plan_density.py`) | PASS, 2 warnings: team evasion 5 (the profile asks 6), ramp 9 (the skill asks 10) |
| Bracket 4 check | PASS; floor found 3, one Game Changer (Entomb) |
| Reasons check | **FAIL, 18 rows**, left visible: 16 attackers (decision 1), Origin of the Hidden Ones (decision 3) and Tome of Legends (contested) |
| Evidence check | **FAIL, 28 rows**, left visible: 9 cards out and 19 cards in where the number alone disagrees with the list |

| Final list minus | Normal tables | Hardest table (threats and blockers x1.5, one turn faster) |
|---|---|---|
| Iteration 3.5 (today) | +3.33 [3.20, 3.45] | +1.69 [1.50, 1.88] |
| Iteration 3 | +8.49 [8.31, 8.66] | +4.06 [3.80, 4.33] |
| Iteration 2 | +9.55 [9.32, 9.78] | +4.47 [4.14, 4.80] |
| Iteration 1 | +24.16 [23.95, 24.36] | +11.24 [10.96, 11.53] |

There is no base list of Ezio in `decks/history/`. Final list: won by turn 10, 12, 15: 24, 36, 45 %; dies first in 48 % (65 % in the friends' pod). W per pod: wide 42.4, mid 33.9, control 27.4, friends 25.2.

`ezio-auditore-da-firenze.txt` is the best list **without Moraug** (he stays in Toph) and without Godo and Helm (Azula). `ezio-auditore-da-firenze.no-arbaaz.txt` is the version for the sharing of copies: Raven Eagle in the seat of Arbaaz Mir.

## The changes
| | Eivor, Wolf-Kissed for Mechanical Glider | 3 Swamps for Prairie Stream, Sulfur Falls, Glacial Fortress |
|---|---|---|
| Returned alone | +2.34 [2.24, 2.44]; hardest table +1.12 | as a block +0.92 [0.81, 1.03]; hardest table +0.46 |
| Pods: wide, mid, control, friends | +2.52, +2.38, +1.73, +2.54 | +0.93, +1.21, +0.78, +0.84 |
| Pilots | 12 of 12 | 12 of 12 (one by one: +0.21, +0.28, +0.26) |
| Job | A 7/6 trample haste Assassin for {B}{B} after a hit; each hit brings a land or a Saga | Pay {1}{B} on turn 2 and {B}{B} from turn 3 |
| Works with | Ezio and any early hit (freerunning), Ramses, Arno Dorian, Overpowering Attack, Cover of Darkness, The Revelations of Ezio (a Saga she can bring) | Every freerunning Assassin, Isolated Chapel, Drowned Catacomb, Dragonskull Summit, Woodland Cemetery (they need a Swamp) |
| What leaves | One piece of evasion of 16; 15 spells and Secret Tunnel stay | White and blue sources, see below |
| Real decks, blind expert | Eivor 20 %, close; Glider not listed, close | The three lands not listed, out |
| Best argument against | Without a hit she costs six mana in colors that are not black | It makes the {W}{U}{B}{R}{G} payment harder |

**Eivor was checked apart** because of her size: without the mill she adds +0.75, without trample +2.07, without haste +2.41, as a 7/6 with no text +0.25; with opponents that block harder +2.61 to +2.68 (as printed +2.80, all in today's list). In other seats she gives +2.80 (Shao Jun), +2.77 (Brotherhood Spy), +2.67 (Arbaaz Mir), +2.32 (Waterbender Ascension), +2.15 (Thorn of the Black Rose). Glider is the best seat of a card that neither the expert ("in") nor real decks defend.

### What the Swamps cost
160,000 games per list, the final list against the same list with the three duals. The +0.92 already includes this.

| | With Swamps | With the duals |
|---|---|---|
| {W}{U}{B}{R}{G} paid at least once, in games where Ezio hits a player at 10 or less | **57.2 %** | 61.4 % |
| Games in which it is paid | 20.7 % | 22.0 % |
| Coastal Piracy (proven by the owner) cast when drawn | **47.8 %** | 51.2 % |
| Gold-Forged Thopteryx | 57.5 % | 60.8 % |
| White, blue, red, green spells (average) | 64.7, 70.4, 68.2, 60.5 % | 64.8, 71.1, 68.0, 59.7 % |
| Black only (average) | 66.9 % | 65.8 % |

So the payment and Coastal Piracy do suffer. The deck still wins more, because the early black turns count in every game and the payment in one of five.

## Decisions for the owner
**1. Two more attackers for Gold-Forged Thopteryx and Hakoda. NEW: it came from the seat test, and it is not in the list.**

| Block | Gain | Hardest table | Pilots |
|---|---|---|---|
| Rakdos, the Muscle + Adrestia | +0.78 [0.67, 0.90] | +0.51 | 12 of 12 |
| Raven Eagle + Origin of the Hidden Ones | +0.70 [0.57, 0.82] | +0.51 | 12 of 12 |
| Raven Eagle + Adrestia | +0.69 [0.58, 0.80] | +0.48 | 12 of 12 |

- For: the sweep asks for 26 attackers and the list has 23. No real deck lists Thopteryx or Hakoda; the expert calls them close and out.
- Against: protection falls from 6 to 4 and the expert asks for 6. The deck lost two real games for lack of consistency, evasion and protection. No single card reaches 0.50 (+0.38 to +0.49).
- If accepted, Raven Eagle + Adrestia is the best supported pair: the expert calls Raven Eagle in, 17 % of the real decks play Adrestia, and both attack as Assassins.

**2. Etrata, the Silencer or Lion Vulture.** The Vulture gains +0.68 [0.59, 0.76], +0.57 against stronger tables. For her: proven by the owner, 43 % of the real decks (Vulture: not listed), an unblockable Assassin that exiles the best creature, and an answer, which the engine pays too little. For the Vulture: a flyer that draws, and the deck is short of draw. The expert calls both close. **Etrata stays.**

**3. Hookblade Veteran or Origin of the Hidden Ones.** Origin gains +0.56 [0.45, 0.66], +0.32 against stronger tables. The Veteran flies on turn 2 for one mana (expert in, 14 %). Origin is four damage and two Assassins for four mana that everybody sees coming (close, 18 %). **The Veteran stays.**

**4. Brotherhood Spy or Raven Eagle.** The Eagle gains +0.52 [0.44, 0.60], +0.41 against stronger tables. The expert calls both in; 24 % of the real decks play the Spy, none list the Eagle. **The Spy stays.**

**5. Golgari Signet and Commander's Sphere into two Swamps (38 lands): +1.18 [1.04, 1.32]**, +0.71 against stronger tables. Only the Signet +0.71 [0.61, 0.82]; only the Sphere +0.51 [0.40, 0.61].
- Against: ramp falls from 9 to 7 (five rocks, Viewpoint Synchronization, Black Market Connections) and the skill asks for 10. The expert calls the Signet in and the Sphere close; 16 % of the real decks play the Sphere. The Signet is also one of the few green sources for the payment that the Swamps already made harder.
- The floor of 9 ramp cards was mine, set at today's count. It is not a rule; the 10 of the skill is a warning, not a failure.

**6. Hakoda, Selfless Commander.** The only card of the list that the expert calls out; no real deck lists him. The best single card in his seat gains +0.42, under the mark, and he is worth +0.53 against an empty seat. **He stays** unless decision 1 is accepted.

**7. Godo, Bandit Warlord with Helm of the Host (contested, Azula plays both): +2.06 [1.90, 2.22]** for Thorn of the Black Rose and Waterbender Ascension, +2.53 against stronger tables, 12 of 12 pilots. With the two rocks as seats +3.29 [3.13, 3.46], but ramp falls to 7. The expert calls both in. Toph's report shows +3.76 there. The final list is the best one without them.

**8. Seismic Sense, the only card the expert calls out that reaches the mark:** +0.50 [0.41, 0.59] in the Spy's seat, +0.32 against stronger tables, +0.39 in an open seat. It needs green, the rarest color here, and replaces itself without adding a card. It stays out.

**9. Two draw cards (Seismic Sense + Lion Vulture) for Thopteryx and Hakoda:** +0.57 [0.46, 0.69], but +0.31 at the hardest table: under the mark there. It wants the same seats as decision 1.

## How many pieces of each job
Sweep on the final list, 40,000 games a row, interval about +/-0.16 to 0.28. The best cards of the job enter together and the least useful cards of other jobs leave. A further piece counts as needed when it adds +0.50. Counts read from the list itself.

| Job | Has | +1, +2, +3 | Needs | Reading |
|---|---|---|---|---|
| Attackers | 23 (26 Assassins with Ezio) | +0.59, +1.25, +1.77 | 26 | **short** |
| Card draw | 11 | +0.54, +1.08, +1.52 | 13 | **short** |
| Spot answers | 12 | +0.73, +0.87, +0.81 | 13 | **one short**, and the engine underpays them |
| Lands | 36 | +0.47, +0.92, +1.33 | 36 | at the mark; 37 or 38 are decision 5 |
| Finishers | 8 | +0.45, +0.65, +0.81 | 8 | enough |
| Tutors | 2 | +0.43, +0.63, +0.68 | 2 | enough |
| Ramp | 9 | +0.34, +0.33, +0.31 | 9 | enough by the sweep, one under the skill |
| Evasion for one creature or the team | 15 | +0.29, +0.66, +0.73 | 15 | enough |
| Team evasion | 5 | +0.25, +0.28, +0.15 | 5 | enough, underpaid by about a quarter |
| Protection | 6 | +0.14, +0.29, +0.38 | 6 | enough |
| Rebuild after a wipe | 8 | +0.11, +0.13 | 8 | enough |
| Drain and enablers of the condition | 18 | +0.09, +0.18, +0.29 | 18 | pieces to spare |
| Defense while tapped | 7 | +0.09, +0.16, +0.01 | 7 | pieces to spare |
| Haste | 4 | +0.07, -0.08, -0.18 | 4 | full |
| Wipes | 1 | -0.15, -0.13, -0.34 | 1 | full |

One card can do several jobs. In iteration 3.5 without Eivor the Assassins levelled off at 28 with Ezio.

## Blocks in the open seats
Open seats are the cards that no real deck lists and the expert does not call in: Thopteryx, Hakoda, Waterbender Ascension, Thorn of the Black Rose. Against an empty seat they are worth 0.34, 0.53, 0.81 and 1.06.

| Job | One | Two | Three | Result |
|---|---|---|---|---|
| Attackers | +0.49 | +0.89 | +0.99 | **over the mark**, decision 1 |
| Draw | +0.39 | +0.62 | | under it at the hardest table, decision 9 |
| Lands | +0.41 | +0.58 | | +0.26 at the hardest table |
| Answers | +0.46 | +0.43 | -0.29 | under the mark |
| Finishers | +0.33 | +0.29 | -0.09 | under the mark |

These are the screening numbers (75,000 games). On fresh seeds the blocks of two give +0.78, +0.57 and +0.61.

## Cards of the list whose rival measured +0.50 or better
The rival is Adrestia, one free attacker, for all of them, so this is not 19 different cards that should enter. One reason per group:

**Answers (12 in the list, the sweep asks for 13).** The deck needs them to clear the one blocker or commander that stops Ezio, and the engine pays them too little: changing all removal for pool creatures gives +0.58 there, which no player would accept. No answer leaves on this number.
- Assassin's Trophy (+0.92): two mana, any permanent; 59 % of the real decks.
- Utter End (+0.90): exile of any nonland permanent, and it covers enchantments when green is missing.
- Etrata, the Silencer (+0.87): decision 2.
- Infernal Grasp (+0.78): two mana, no condition.
- Day of Black Sun (+0.76): the only wipe, and it opens the wide board.
- Go for the Throat (+0.75): two mana, instant; 33 %.
- Mortify (+0.75): also takes a tax or a lock enchantment; 38 %.
- Terminate (+0.72): two mana, no regeneration; 34 %.
- Mana Leak (+0.70): the only counterspell, against a wipe or a combination.
- Swords to Plowshares (+0.69): one mana, exile; 35 %.
- Royal Assassin (+0.59): an Assassin that kills whoever attacked; 62 %.
- Path to Exile (+0.57): one mana, exile; 56 %.

**Taxes.** Ghostly Prison (+0.60) holds the counterattack while the team is tapped. The gain of taking it out falls to +0.05 against stronger tables.

**Cheap evasive Assassins.** The first hit starts every {B}{B} turn, and the expert asks for ten pieces that connect early.
- Brotherhood Spy (+0.58): decision 4.
- Hookblade Veteran (+0.57): decision 3.

**Rocks (9 ramp cards, the skill asks for 10).** They pay the five colors of the trigger.
- Commander's Sphere (+0.55) and Golgari Signet (+0.55): decision 5.

**Protection (6 in the list, the number the expert asks for).**
- Swiftfoot Boots (+0.54): hexproof and haste for Ezio; the expert says in, 24 %.
- Gold-Forged Thopteryx (+0.50): ward 2 for every legend; decision 1.

## Closest calls
Free cards, best measured seat: Origin of the Hidden Ones +0.64, Rakdos +0.59, Adrestia +0.56, Raven Eagle +0.52, Seismic Sense +0.50 (all in the seat of the Spy, 12 of 12 pilots), Combustion Man +0.43, Lion Vulture +0.41 there, Faithless Looting +0.39, Cryogen Relic +0.36, Abundant Growth +0.33.
Also from 0.20 to 0.50: Aveline +0.32, Auditore Ambush +0.31, Wrenn's Resolve +0.27, Loyal Inventor +0.25, Talisman of Progress +0.22, Lydia Frye +0.22; Battlefield Forge into a Swamp +0.26, with Forest too +0.45.

## Packages
- Jacob and Evie Frye: without both the deck loses 0.90 [0.75, 1.06]; without Jacob 0.55, without Evie 0.44. The best pair of attackers in their seats gains +0.97 (Adrestia + Origin). Both are in 60 % of the real decks and the expert calls them in, so they stay even though that pair passes the mark.
- Intruder Alarm + Deadeye Navigator for the two rocks -0.32. Reckless Handling + Helm of the Host -0.14.

## Questions of the task
| Question | Answer |
|---|---|
| Haytham Kenway | Out: -0.18 [-0.39, 0.02], no gain, and the expert says out |
| Haystack | Out: -0.01, level; the expert calls it close and 44 % of the real decks play it. Protection is not short |
| Utter End | Stays, as an answer |
| Fewer rocks | Decision 5 |

## Contested copies
| Card | Plays in | Gain here |
|---|---|---|
| Godo with Helm of the Host | Azula | +2.06, decision 7 |
| Moraug, Fury of Akoum | Toph | +1.04 for Golgari Signet, +0.94 for the Spy, +0.77 for Thopteryx, +0.38 for Waterbender Ascension |
| Ozai, the Phoenix King | Azula | +0.68 for the Spy, +0.54 for Thopteryx |
| Tome of Legends | Azula | +0.62 for the Spy, +0.55 for Thopteryx |
| Mishra's Bauble | Toph | +0.56 for the Spy, +0.47 for Thopteryx |
| Wrenn and Realmbreaker | Toph | +0.41 for Golgari Signet |
| **Arbaaz Mir (Kilo wants him)** | here | **Losing him costs nothing in W:** Rakdos in his seat +0.46 [0.35, 0.56], Origin +0.42, Raven Eagle +0.39 [0.30, 0.49]. Against an empty seat he is worth 0.38. But 59 % of the real decks play him |

## Model and gates
Engine frozen at patch 9 (`engine.md5`); paired seeds, 60 % generic pods (wide, mid, control) and 40 % friends' pod. All gates pass on it:

| Gate | Change in W |
|---|---|
| No removal | -0.75 [-0.97, -0.52] |
| No protection | -2.40 |
| No draw | -9.65 |
| Six lands more, six fewer (12 random draws) | -2.17 (11 of 12 lose), -4.70 (12 of 12) |
| Ten random pool cards | -8.91 (12 of 12) |
| Iterations 1, 2, 3 against today | -20.77, -5.98, -5.03 |

Faults found and corrected before the freeze are in `data/cache/optimality/ezio/STATUS.md` and the patch files; every number of an older engine is void and none is used here.

## Limits
- **Answers are underpaid.** Removal beats blanks but not good creatures. No answer entered or left because of a number.
- **Evasion is underpaid by about a quarter** when opponents block harder: the five team pieces are worth 3.24, then 4.06 to 4.29.
- "Real decks" means the EDHREC page of this commander. "Not listed" is not proof that nobody plays the card.
- Partly modelled: Assassin Initiate (only flying), Strionic Resonator and Lithoform Engine (only triggers that draw). Blind by declaration: Drannith Magistrate, Narset, Soul-Guide Lantern.
- Nobody bargains, bluffs or attacks the leader out of a grudge. Mindslaver is the owner's choice and does not enter on a number.
- The Eivor check, the team evasion check and the gates were run on today's list; the other tables are from the final list.
- Time: the last runs took 23 minutes (20 allowed) and all the measuring about 5 and a half hours (4 planned).
- Not verified: Commander Salt of the final list, and the search from other starting lists (brief, section 5, point 4), which was not run on this engine.
