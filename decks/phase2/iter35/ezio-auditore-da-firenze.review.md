# Review of Ezio Auditore da Firenze (iteration 3.5, step 5.2, 2026-12-26)

**Verdict: FIX.** The plan is right and the list is better than iteration 3 against a wall of blockers, but it is weaker than iteration 3 in mana and in cards that do not need a hit,
because one copy went the wrong way. Two swaps repair it (Black Market Connections, Deflecting Swat); two more help. No rule is broken. The 63 spells and 36 lands were recounted; the lands stay as they are.

How the numbers were made: a mana model of my own (lands, rocks, Treasures, tapped lands, filter lands, one free mulligan, three opponents with two or three random colors, 9,000 to 12,000 games per row; error
about half a point), and exact draw odds. It has no combat, so nothing here is a measured win rate. The boards were walked by hand. A separate agent is simulating whole games; where it disagrees on combat, prefer it.

## 1. Verdicts overturned

### 1.1 Black Market Connections IN, Theater of Horrors OUT (copy: 1 English, from Azula). Clear. I would bet on it.
| | Black Market Connections {2}{B} | Theater of Horrors {1}{B}{R} |
|---|---|---|
| Castable on turn 3 / 4 with mana open | 91 / 96 % | 69 / 83 % |
| On a turn without a hit | a card in hand, a Treasure, a body | the exiled card is locked ({3}{R} opens it) |
| After a wipe | rebuilds alone | dead until somebody connects |
| For the payment | one mana of any color each turn, and it can be saved up | nothing |
| For the team | a 3/2 changeling each turn: it is an Assassin, so Cover, Ramses, Arno and Piracy count it, its hit turns freerunning on, and it blocks while the team is tapped | nothing |
| On opponents' turns | the card is in hand (Swords, Terminate, Mana Leak) | not castable |

- It was in the deck in iteration 3; the draft itself calls the change "the one step down".
- Mana model, only this swap: {W}{U}{B}{R}{G} on turn 6 / 7 / 8 goes from 50 / 60 / 67 to 54 / 63 / 70 %, counting one Treasure at most.
- **Azula can pay for it.** In iteration 3 she played Theater of Horrors, so she returns to her own card. Her own notes price Theater at "about one point by turn 8, Black Market Connections about three": two of
  the six points she gained (55 against 49). She stays above iteration 3 by her own model.
- The written reason ("every mode costs life, up to 6 a turn") is misleading: the card says "choose one or more". Treasure and card cost 3; Treasure alone costs 1.

**Against Diabolic Tutor (the question asked): keep both.** Natural Ramses or the Tutor by 14 cards is 27 %, 33 % with Entomb and one of its six users. Without the Tutor the natural odds halve to 14 %. If only one could
stay I would still keep the Tutor, but the choice is false: Azula loses nothing against iteration 3 by giving the Connections back.

### 1.2 Deflecting Swat IN, Imp's Mischief OUT (copy: 1 English, from Azula). Clear for Ezio. I would bet on it.
- This deck spends its mana after combat on {B}{B} Assassins, so it is tapped out in every opponent's turn. Swat costs nothing with Ezio on the battlefield. Imp's Mischief needs {1}{B} held up, takes life, and
  changes only a spell with a single target; Swat also moves abilities and spells with several targets.
- The written reason is false as a comparison: "it protects only against what aims at a target, and the card that beats this deck is the wipe". Imp's Mischief has exactly the same limit.
- One removal on Ezio stops both the {B}{B} costs and the kill, so this is the slot where free counts most.
- **The cost is real for Azula**: she held Swat in iteration 3 and is also an attack engine. She keeps Swiftfoot Boots, Champion's Helm, Octopus Form, Redirect Lightning, Return the Favor, Swan Song, Negate and
  Mana Leak (eight). Imp's Mischief, Spell Pierce and Heartless Act are free for the slot. If her reviewer shows that she falls below iteration 3 with both cards gone, 1.1 goes first and this one waits.

## 2. The contested copies, ranked for Ezio
| # | Card (holder) | Adds here | Replaces | Bet? |
|---|---|---|---|---|
| 1 | Black Market Connections (Azula) | high | Theater of Horrors | yes |
| 2 | Deflecting Swat (Azula) | medium to high | Imp's Mischief | yes |
| 3 | Path to Exile (Kilo; Toph in iteration 3) | small to medium | Get Out | yes, small margin |
| 4 | Relic of Legends (Kilo) | small to medium | Bender's Waterskin | yes, only if Kilo's reviewer agrees |
| 5 | Swan Song (Azula) | small to medium: {U} is castable 86 % on turn 4, Get Out's {U}{U} 58 %, and it stops the wipe | Get Out, if Path does not come | yes in the abstract; not worth a third copy from Azula |
| 6 | Underground River with Sulfurous Springs (Azula) | +3 points of Ezio on turn 2 and +5 or 6 of {B}{B} on turn 3, about -2 of the payment | Hinterland Harbor and a Forest | no: it trades one end of the plan for the other |
| 7 | Kolaghan's Command (Azula) | low: 2 damage does not reach the big creatures | nothing it beats | no |
| 8 | Sunken Ruins (Azula) | low, colorless alone | a Swamp | no |
| 9 | Second Chromatic Lantern | none, Ezio has his copy | | |

**Relic of Legends, in numbers.** The list has 17 legendary Assassins among its 99, and the Relic taps a legend that has just arrived. So each legend cast after combat gives back one mana: about +0.7 mana on each turn
with a hit with four cards in hand, +1.0 with six. The same untapped legends pay for Terminate or Mana Leak in the other players' turns, while the Waterskin gives one mana and only three cards of the list use a single
mana there (Swords, Entomb, Enter the Avatar State). The verdict brushes this aside ("only those cast after combat give one more"), but casting after combat is the plan of the deck. Against it: Kilo taps his commander with it, he
held it in iteration 3, and his notes do not measure its loss (they do for ten other copies, which cost him nothing or little: 39.7 against 30.4 for iteration 3).

**Path to Exile.** Kilo's notes say he "needs none of the four" copies to beat iteration 3, and Path is one of them. It is not better than Go for the Throat for certain (castable 88 against 98 % on turn 4), so the verdict that keeps Go
for the Throat stands. It is better than Get Out: one mana exiles the only good blocker before combat, while Get Out needs two blue in a deck with about ten blue lands and no mana left.

## 3. Verdicts whose reason is false though the choice holds
| Card | What the text says | What is true |
|---|---|---|
| Hookblade Veteran (in) | "connects on turn 2 and opens {B}{B} for a four or five drop that same turn" | Ezio gives the {B}{B} cost and must be on the battlefield; on turn 2 he is the whole mana. It starts on turn 3 |
| Overpowering Attack (in), Rally the Peasants (out) | "blockers are already used", "creatures that the blockers can no longer stop" | Blocking does not tap. Surviving blockers block again in the second combat |
| Get Out (in) | "always live" | {U}{U}: 58 % on turn 4, 62 % on turn 5 with all mana open |
| Black Market Connections (out) | "every mode costs life, up to 6 a turn" | one or more modes; 1 to 3 life for the useful ones |
| Deflecting Swat (out) | useless against the wipe | so is the card it lost to |
| Godo (out) | "a win that uses nothing else of the list" | Entomb and Restart Sequence ({1}{B} after a hit) put him in play and he still fetches the Helm; Diabolic Tutor finds him; he can fetch the Boots |
| Jungle Shrine (floor) | "the one tapped land besides Path of Ancestry" | Woodland Chasm always enters tapped too: three, the project's limit |
| Three rocks out (changes) | "the payment odds do not fall" | My model: 59.9 against 61.3 % on turn 7, and 0.25 less mana on each of turns 4, 5 and 6 (4.05 / 5.07 / 5.81 against 4.30 / 5.33 / 6.08) |
| Frostcliff Siege (plan) | counted as draw, haste, team evasion and wide-board answer | You choose ONE mode as it enters. Draw is 9 when it gives haste; haste is 2 when it draws |
| Lydia Frye (out) | "only surveils" | Surveil 2 to 4 each turn is real selection in a list with six graveyard users. She still loses: any 1/1 blocks her |
| Strionic Resonator (`no`) | "Ezio's kill does not need doubling" | Doubling Unstoppable Slasher's trigger takes 40 to 9 in one hit. Still a pair of two cards |
| Cat-Gator, Corrupt (`no`) | "few Swamps" | 11 of 36 lands are Swamps. Still seven and six mana |
| Cramped Vents (`no`) | "Ezio's activated kill mana" | It is a trigger |
| Raven Clan War-Axe (`no`) | tagged haste | It gives +2/+0 and trample |

## 4. Ten best swaps
| # | Out | In | Copy | Bet |
|---|---|---|---|---|
| 1 | Theater of Horrors | Black Market Connections | Azula | yes |
| 2 | Imp's Mischief | Deflecting Swat | Azula | yes |
| 3 | Get Out | Path to Exile | Kilo | yes, small |
| 4 | Bender's Waterskin | Relic of Legends | Kilo | yes, small, if Kilo agrees |
| 5 | Get Out | Swan Song | Azula | only if 3 does not happen and Azula's reviewer offers it |
| 6 | Mechanical Glider | Haunted Cloak | free | no: haste returns to 4, but the Glider makes Ezio connect on turn 3 for one mana |
| 7 | Hinterland Harbor, Forest | Underground River, Sulfurous Springs | Azula | no: early mana up, payment down |
| 8 | Forest | Swamp | free | no: +3 points of {B}{B} on turn 3, -1 to -2 of the payment; even |
| 9 | Ravenloft Adventurer | Eivor, Wolf-Kissed | free | no: 7/6 trample for {B}{B} after a hit is the best raw damage left out, but six mana with no hit; the Adventurer gives a card or more from an even board |
| 10 | Go for the Throat | Orzhov Signet | free | no: +1.5 points of payment and 0.1 mana a turn do not beat a removal spell |

### Final set (works together)
Out: Theater of Horrors, Imp's Mischief, Get Out, Bender's Waterskin. In: Black Market Connections, Deflecting Swat, Path to Exile, Relic of Legends. If Azula or Kilo cannot pay, drop from the bottom: Relic, Path, Swat. The
Connections are the one that must come.

| | Iteration 3 | Draft | Final set |
|---|---|---|---|
| Ezio on turn 2 | 88.8 | 87.2 | 88.1 |
| {B}{B} on turn 3 | 73.8 | 74.4 | 74.5 |
| Payment on turn 6 / 7 / 8 | 52 / 61 / 69 | 50 / 60 / 67 | 54 / 64 / 71 |
| Mana on turn 4 / 5 / 6 | 4.30 / 5.33 / 6.08 | 4.05 / 5.07 / 5.81 | 4.12 / 5.16 / 5.94 |
| Cards that draw with no hit (Marchesa, Basim, Ravenloft; Connections) | 4 | 3 | 4 |
| Spot instants / dedicated protection | 6 / 8 | 7 / 8 | 8 / 7 |

(Not counted: the Relic's refunds.) Lands unchanged. Sources among 36 lands, counting only lands that pay for anything: W 10, U 10, B 21, R 10, G 10; Brotherhood Headquarters adds any color for Assassins and Abstergo filters one. The
table in the build notes (12 / 13 / 24 / 13 / 10) belongs to the ideal draft and is out of date. The final set passes `plan_density.py` (0 failures, the same 3 warnings) and the bracket check (floor 4, 1 Game Changer) on a scratch copy.

## 5. Independent reading (written before opening the builder's plan, notes or verdicts)

- **Commander.** {1}{B}, 3/2 menace. An attack engine: nothing happens until an Assassin or Ezio connects; then every Assassin costs {B}{B} for that turn.
  Fuel = attackers that connect. The kill needs three things at once: Ezio himself connects, the player is at 10 or less when the trigger resolves, WUBRG untapped in combat.
  It removes one player per trigger; Ramses turns the first elimination into the win. Menace is not evasion against a wide board.
- **Archetype.** Combat-damage tribal (evasive small attackers) with an alternate kill. Dependence: attack engine, softened by 22 other Assassins (freerunning cards of the sets work with any
  Assassin; only Ezio gives it to the Assassins themselves).
- **Plan.** Ezio turn 2, connect from turn 3, refill for {B}{B}, team evasion, lower one player and eliminate him with Ezio's payment, with Ramses on the table.
- **Recount from the Oracle text (63 nonland, 36 lands).** Creatures 26 (22 Assassins, Haytham, Hakoda, Thopteryx, Sphinx).
  - Team evasion, permanent: Cover of Darkness, Frostcliff Siege (trample on 1 to 3 power bodies: weak). Partial or one-shot: Secret Tunnel (6 mana all in, two creatures), Gauntlet (one player, one turn).
  - Evasion for one other creature: Mechanical Glider, Gauntlet (once), Ascension, Avatar State, Evie (conditional).
  - Self-evasive Assassins: Hookblade Veteran, Basim, Spy, Shao Jun, Ratonhnhake:ton (once), Etrata the Silencer. Menace only: Ezio, Desmond, Aya.
  - Haste: Frostcliff Siege, Swiftfoot Boots, Queen Marchesa (herself) = two that reach Ezio.
  - Protection: Boots, Haystack, Avatar State, Get Out (saves two), Imp's Mischief, Mana Leak, Thopteryx, Hakoda = 8; against a wipe only Hakoda (damage or destroy), Get Out, Leak, Haystack (one body), Layla and Revelations after it.
  - Draw that nets cards: Piracy, Blade of Vengeance, Eagle Vision, Siege in its other mode, Ascension (late), Theater (needs life lost), Basim, Marchesa, Jacob, Layla, Etrata DF = 10 to 11, almost all tied to connecting.
  - Spot removal: Swords, Go for the Throat, Grasp, Terminate, Trophy, Mortify, Utter End, Haytham, Royal Assassin, Etrata S, Revelations = 11; wipe: Day of Black Sun = 1.
  - Defense while tapped: Propaganda, Ghostly Prison; Royal Assassin.
  - Mana: 7 rocks and a ramp spell that needs a hit. {G} is used by one card (Trophy), the payment and Viewpoint, and takes three Forests of a {B}{B} deck.
  - 40 to 10: Magister Sphinx, Unstoppable Slasher, Arno, Bayek, Ramses' +1/+1, Overpowering Attack. Kill: Ezio, or plain damage.
- **How it loses.** A wipe on turn 6 or 7: Ezio comes back for 4, the hand is what the hits drew. A wide board of 1/1: only fliers, unblockables, Cover and Black Sun matter; Ezio himself is the worst attacker.
  Two bigger creatures: removal is ample (11), so that board is the easier one. The slow part is 120 life: without Sphinx, Slasher or Arno the team deals 6 to 10 a turn.
- **First doubts before reading the builder.** (1) Three Forests and a tapped Shrine; (2) only two haste sources for Ezio; (3) Theater of Horrors is another card that asks for a hit; (4) Etrata the Silencer, Evie,
  Mechanical Glider, Altair as the soft slots; (5) from the pool I would look at: Black Market Connections, Turnabout (taps a whole player or untaps the lands for the payment), Roshan, Combustion Man and Eivor
  for {B}{B}, Rooftop Bypass, Bleeding Effect, Haunted Cloak, Rogue's Passage, Spire of Industry, Godo and Helm with Entomb and Restart Sequence, Path to Exile.

## 6. Differences with the builder
| Point | Builder | My recount |
|---|---|---|
| Ways through a wide board | 16 | 12 cheap and real (Cover, Gauntlet, Black Sun, six self-evasive Assassins, Glider, Avatar State, Ascension). Arbaaz is one point at a time, the Sphinx costs seven, Evie needs a creature discarded, Siege's trample on 2 and 3 power gives little. Still above the 10 of the gate |
| Haste | 3 | 2 that reach Ezio (Boots, Siege in Temur). Queen Marchesa has it for herself |
| Draw | 10 | 10 to 11, but only 3 work without a hit |
| Protection | 8 | 8; against a wipe Hakoda, and Mana Leak or Get Out if mana was held |
| Always tapped lands | 2 | 3 |
| Commander reading, plan, archetype | attack engine, combat with an alternate kill | the same |

The tags, tutors and routes hold: Diabolic Tutor reaches all it lists; Entomb is listed only where a user exists; no route has one card; the commander reaches no minimum by himself. The noncombat route (Arbaaz, Shao Jun) is thin: 1 to 3 points a turn.

## 7. The attack points
### 7.1 Is it stronger than iteration 3? The case against
- **Slower.** Three rocks out for one ramp spell that needs a hit: a quarter of a mana less on each of turns 4 to 6.
- **More dependent on the hit.** Theater, Viewpoint Synchronization and Overpowering Attack all ask for one; the Connections and the rocks did not. In the games he lost, the hit was what failed.
- **One haste source fewer**, and Siege cannot be haste and draw at once.
- **The payment eats the turn.** Five of about six mana on turn 6 or 7, so no {B}{B} chain that turn.

The case for: Cover over Footblade, Black Sun over Vapors, Siege over Cloak, Overpowering Attack over Rally, Haytham and Go for the Throat over two rocks. All six hold on the Oracle text and answer the two boards. **Judgment: stronger, not clearly. With the
Connections back, clearly**, because nothing that worked on an empty board has been given up any more.

### 7.2 Bracket 4: what the old limits had closed
Every Commander Spellbook variant was checked against the pool (114,400 read, 45 fully owned).
| Line | Cost in slots | Verdict |
|---|---|---|
| Magister Sphinx + Ezio | in | keep: one player, or the table with Ramses |
| Godo + Helm of the Host | 2 | The only owned line that wins without Ezio and through any wall. Godo or the Tutor by 14 cards: 26 %; six mana, then five the next turn. In the abstract it is worth testing. Not proposed: Azula held it in iteration 3 and falls below it without the pair (35 against 45 by the allocation's own count), the two cannot be split, and a drawn Helm is the kind of card that lost his games |
| Dualcaster Mage + Ember Island Production, or Starfall Invocation | 2 | no: no haste and no enter payoff, eight mana, pieces weak alone (L7) |
| Intruder Alarm with Joo Dee, Xerex Strobe-Knight, Venser or Deadeye | 2 | no: the Alarm also keeps my attackers tapped |
| Etrata, the Silencer + two of Strionic Resonator, Lithoform Engine, Return the Favor | 2 | no: one player for three cards |

Game Changers (live list read today, 59 names; owned: Entomb, Narset, Drannith Magistrate, Crop Rotation). Entomb stays, 1 of 6.
- **Narset** (Azula): {1}{U}{U} on turn 3, 37 of the other 98 cards are hits, and she dies to the first attack. No.
- **Crop Rotation** (Toph): no land here decides a game. No.
- **Drannith Magistrate** (Toph): better than its verdict says. With 7 spot removal spells, a commander that is killed cannot be cast again. But it is a 1/3 that turns nothing on, asks for turn 2 or 3, and turns the table on
  the player who is tapped each turn. No; the first card to test if the pod proves to live on its commanders.

### 7.3 The two boards, walked by hand (sample draws of the final set; the wall grows by two 1/1 a turn from turn 3)
| Draw | Wide wall | First elimination |
|---|---|---|
| Glider, Thopteryx, Siege, Connections, then Arno, Evie | Ezio flies from turn 3; two changelings and Siege in Temur hit for about 10 on turn 5; Arno for {B}{B} | turn 6 or 7 |
| Same draw with Theater | the same flying Ezio, 3 or 4 a turn, no bodies and no Treasures | turn 8 or 9 |
| Cover, Arbaaz, Terminate, Fellwar, Bayek, then Ravenloft, Hakoda | Cover on turn 3: 3, 3, 5, 8, then about 19 with Bayek | turn 7 |
| Veteran, Terminate, Revelations, Ravenloft, then Bayek, Blade of Vengeance, Ramses, Eagle Vision | no team answer: the Veteran hits for 1 or 2 and draws; the wall loses about four tokens a turn to blocks | turn 9 or later |

- Two of six seeded hands had one land and went back (one mulligan is free); one had two lands, Sol Ring and no black until turn 4.
- **Wide board.** Cover, Gauntlet, Black Sun, Siege or the Tutor: 48 % by 12 cards, 54 % by 14. One of the six self-evasive Assassins: 55 %. So the deck nearly always connects with somebody, and in about half the games not with the team. That is the
  remaining weakness; Black Market Connections helps by digging, Path and Swat do not.
- **Two big creatures.** Seven spot instants: 61 % by 12 cards; Haytham takes both if they belong to two players; Royal Assassin holds them after they attack. Solved.
- **Haste.** Two sources for Ezio: 23 % by 12 cards. It matters only when he is recast, because the rest arrive after combat. Acceptable; Haunted Cloak is free if he misses it.
- **Defense while tapped.** Propaganda or Ghostly Prison 23 % by 12 cards, Royal Assassin, Hakoda, Etrata at home. The changeling of the Connections is a new blocker each turn. Thin, as in iteration 3.
- **A wipe on turn 5 or 6.** Hakoda, Mana Leak, Slasher, Layla, Restart Sequence, Revelations. The Connections are the only engine that survives it and draws on its own.

### 7.4 From 40 to 10, three times
- Setters: Magister Sphinx (any total), Unstoppable Slasher (40 to 19 to 8: two hits). Multipliers: Bayek, Arno, Ramses, Siege, Overpowering Attack. Pings to all: Arbaaz, Shao Jun. Plain attack: about 3, 3 to 5, 5 to 8, 8 to 10 damage on turns 3 to 6, then 15 to 20 with
  one multiplier.
- So one player falls on turn 6 or 7 with a good draw and on turn 8 or 9 with a normal one. Each further player takes about two turns: **turn 11 or 12 for the table without Ramses.** With him the first elimination ends the game.
- Ramses, the Tutor, or Entomb with a user: 28 % by 12 cards, 33 % by 14, 38 % by 16, 46 % by 20. Extra draw raises it more than any other change, which is one more reason for the Connections.
- Rules point confirmed on the text: Ramses asks that the player "was attacked this turn by an Assassin". Tokens that enter attacking (Altair) were not declared, so send a real Assassin at the player who will die.

### 7.5 Multiplayer
- **One removal on Ezio** ends the {B}{B} costs and the payment. Eagle Vision, Restart Sequence, Overpowering Attack and Viewpoint Synchronization still work with any Assassin that hits. A second removal on Ramses leaves plain damage.
- **Graveyard hate** touches six cards, none of them the plan. **A tax on my attacks** hurts more: Mortify, Utter End and Assassin's Trophy answer it.
- **A fast Bracket 4 table** (a player dead by turn five or so) beats this deck: two counterspells and no early kill. No owned card changes that.

## 8. The owner's cards
| Card | State | Is the reason true? |
|---|---|---|
| Royal Assassin, Mortify, Utter End, Revelations, Commander's Sphere, Coastal Piracy, Propaganda, Evie, Jacob, Eagle Vision, Mana Leak | in | yes, all checked on the text |
| Cover of Darkness, Overpowering Attack, Arbaaz Mir, Ratonhnhake:ton (gift) | in | yes, except the note on "used" blockers |
| Frostcliff Siege | in | yes; choose Temur against a wall, Jeskai when the team already connects |
| Lydia Frye | out | holds; surveil is undersold |
| Tome of Legends | out | holds, and better against the Connections than against Theater: no mana for each card, and it does not stop when Ezio is held |
| Senu, Adewale, Hookblade, Shay Cormac, Sokrates, Cathartic Reunion, Fall of the First Civilization, Loyal Inventor | out | yes |
| Return the Favor, Aether Gale, Mystical Teachings, Imprisoned in the Moon, Torrential Gearhulk, Deadeye Navigator, Mindslaver, Moraug, Horizon Stone, The Earth King, Seismic Tutelage | out | yes |

Every serious verdict (182) was read, and 302 nonland `no` rows: every one with a job that matters here (evasion, pumps, sweepers, protection, equipment, draw, removal, creatures). None becomes a swap. The best of them: Turnabout (Azula) taps one player's whole team at
instant speed but costs {2}{U}{U}; Bleeding Effect needs the Sphinx or Thopteryx dead first; Rally the Peasants needs a team that already connects.

## 9. Findings
**BLOCKING**
1. Black Market Connections in Azula and Theater of Horrors here: the list goes below iteration 3 in mana and in cards that need no hit, against the owner's first priority. Evidence in 1.1 and 4. Fix: exchange them. Text and model; the weight is [J].

**IMPORTANT**
2. Imp's Mischief where a free Deflecting Swat belongs, with a reason that defeats itself. Fix: 1.2, if Azula's review confirms she stays level. [J]
3. Get Out's {U}{U} is castable on turn 4 in 58 % of the games with all the mana open, and this deck does not leave it open. Fix: Path to Exile. [J]
4. Frostcliff Siege is counted in four functions at once although it has one mode. Fix: keep it in team evasion and haste, take the draw tag out; the gate still passes with the Connections as draw.
5. The claim that three rocks left at no cost is not true: a quarter of a mana a turn. The Connections and the Relic give part of it back; say so in the notes.

**MINOR**
6. False or stale sentences of section 3, and the source table and "two tapped lands" of the build notes. Fix the text.
7. Bender's Waterskin against Relic of Legends: judged without the deck's own play pattern. Fix: ask Kilo's reviewer.
8. After the swaps, new `in`, `out` and `changes` rows are needed, and `allocation.md` must follow.

## 10. Lessons checklist
| | Covered? | With |
|---|---|---|
| L1 one plan | yes | attack, with Ramses as the lever; no package without the plan |
| L2 ratios | yes | low ramp is argued; draw leans on hits |
| L3 connect, protect, haste, defense | mostly | evasion and protection yes; haste 2 for Ezio and defense thin |
| L4 dependence | yes | 8 protection, 7 with the final set, all but one cheap or free |
| L5 context | partly | Waterskin and Theater were not judged by the deck's own turns |
| L6 role-players | yes | Eagle Vision, Cover, Propaganda in; Seismic Tutelage, Horizon Stone, The Earth King out with sound reasons |
| L7 dead pairs | yes | Entomb is the nearest case: six users, 1 mana |
| L8 two boards | yes | big creatures solved, wide board about half the games for the whole team |
| L9 Salt is not the measure | yes | the Sphinx stayed over Eivor partly on Salt; it also holds on the table |
| L10 how to use each card | not reviewed here | guide comes later |

## 11. Rules checklist
| Check | Result |
|---|---|
| `check_verdicts.py check` | PASS, 0 problems |
| `plan_density.py` | PASS, 3 warnings (haste 3 of 4, team evasion 5 of 6, ramp 8 of 10) |
| `check_phase2_bracket.py` | PASS, floor 4, 1 Game Changer (Entomb), no land denial, no extra turns, no reversible card |
| Pool, copies, language | every card is in the pool with enough copies; the deck takes both languages, so the Spanish Path and Relic are legal |
| Loans, purchases | none |
| Scarce copies | every contested card is named in `allocation.md` |
| Cards held back to look weaker | none |

## 12. Verdict
**FIX**, one blocking item: Black Market Connections back, Theater of Horrors to Azula. Then Deflecting Swat, Path to Exile and Relic of Legends in that order, as far as the other reviews allow. With the first alone the deck is clearly stronger than iteration 3; with
all four it is the best list I can find in this collection without breaking Azula. Confidence: high on the first, medium on the second, medium-low on the last two.

Sources: Oracle texts of the blind pool (all 858 cards) and the bulk file of 2026-12-25; Commander Spellbook cache; live Scryfall Game Changer list and live EDHREC pages of Ezio (all decks and Bracket 4), read 2026-12-26: in Bracket 4 Black Market Connections 55 %, Path to
Exile 53 %, Deflecting Swat 38 %, Relic of Legends 9 % (priors only, never the reason); the project's study, primer, lessons and play review.
