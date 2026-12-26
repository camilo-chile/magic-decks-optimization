# Fire Lord Azula: adversarial review of iteration 3.5 (step 5.1, 2026-12-26)

**Verdict: FIX, small.** No blocking item. The list is stronger than iteration 3; one swap improves it (Abandon Attachments for
Thermo-Alchemist, a free copy) and some written reasons are false. If the swap is refused, the list can ship as it is.

## 1. Is it really stronger than iteration 3?

I attacked the solitaire case first, and found four faults in it:

| Fault in the evidence | Proof | Effect |
|---|---|---|
| Removal and Venser are worth zero in the model | Fists for Venser and Fists for a blank card give the same figures (55.2 / 71.1) | "Venser is 1.5 points behind" only says that a cantrip beats a blank. It is not evidence |
| Path of Ancestry and Canyon Slough are not in the model's land table | `az_gold.py` `LANDS`; the final list was run with 34 lands | The published 55 / 71 is about two points too LOW; with 36 lands it is 57 / 73 |
| No blockers, no opposing threats, no answer to the win turn | the code | The gap was never tested where the deck lost cards |
| Colors ignored | the code | Checked apart with the mana simulation |

So I wrote a variant: removal on Azula each turn, a chance that a block kills her, opposing threats (creature, spell, permanent)
that lose the game unless answered, answers and shields with a cost and an effectiveness, and responses to the win turn. 60,000 games per
row, sampling error about 0.2 points. The rates are my own guesses [J], so read only the differences.

| Table dead by turn | 6 | 8 | 10 |
|---|---|---|---|
| No opponents: iteration 3 / new | 24 / 28 | 49 / 57 | 65 / 73 |
| Medium table: iteration 3 / new | 11.7 / 13.8 | 25.5 / 31.0 | 34.8 / 41.6 |
| Hard table: iteration 3 / new | 5.1 / 6.4 | 10.8 / 13.8 | 14.9 / 18.9 |

**The new list wins in all three settings.** The two answers lost do not cancel the gain. Two warnings:

- About half of the margin is "two cantrips instead of two cost reducers". With both reducers back, and also without Connections, Kolaghan's
  Command, Swat and Swan Song, she falls to iteration 3 level (26.2 / 35.1 against 25.5 / 34.8). My model, like the builder's, gives the
  reducers no value as blockers.
- She is not a turn-5 deck. Even alone she wins by turn 6 in 28 of 100 games. Bracket 4 is met with shields and answers, not with speed. The
  cards that would change that (Dark Ritual, Mystical Tutor and others) are not owned.

## 2. Verdicts overturned

| Out | In | Copies | Evidence | Would I bet on it? |
|---|---|---|---|---|
| Thermo-Alchemist | **Abandon Attachments** {1}{U/R}, instant | 3 free, in no list | No opponents +1.5 by turn 8 and +1.3 by turn 10; medium +1.2 / +1.6; hard +0.5 / +0.8. The gate still passes, with one WARN less (draw reaches 12) | **Yes**, a modest gain |

Why the written verdict fails: it compares the card with Thrill of Possibility and Pull from Tomorrow, the best draw spells, and not with the
weakest card of the list, as the brief demands. In her combat firebending pays all of it: four cards seen, net one card, and an instant that
starts a loop and feeds Storm-Kiln Artist, Archmage Emeritus and Gearhulk. Thermo-Alchemist dies to our own Ritual of Soot, the same argument
the notes use against the two reducers, and he closes fewer loops than claimed (section 3). What is lost: a 0/3 blocker and some pings.

## 3. Reasons that are false though the choice holds

| Card or file | What it says | What is true |
|---|---|---|
| Thermo-Alchemist (verdict, plan file, route "three-card loops") | An unbounded cast loop kills the table with him | True only for the Narset's Reversal loops. In Snap + Dualcaster the recast card is a creature, and in the Return the Favor loop nothing is cast again: he does not untap |
| Chromatic Lantern, Fellwar Stone | "Every land and every rock pays any color" | Oracle: "Lands you control have...". Rocks gain nothing. The Lantern stays: without it Azula by turn 4 falls from 83.6 to 82.1 % |
| Venser | "Four mana for one bounce"; the token "is lost to the legend rule" | In her combat both Vensers enter and both triggers happen: two bounces, spells included. Fists stays by a slight margin (31.0 / 41.6 against 30.2 / 40.9), nearly level by turn 12 |
| Heartless Act for Abrade, margin `clear` | Clear | It is a tie: -0.3 to +0.6 points across my runs. Abrade is defensible (firebending pays all of it, fourth answer to artifacts), but it should say `slight` |
| Bender's Waterskin for Rakdos Signet, margin `clear` | Clear | Clear for casting Azula on turn 3 (34 to 39 % with the other mana changes), level in games won. `slight` is honest |
| Entomb | Only Gearhulk uses the graveyard, once | Mystical Teachings has flashback, and Kolaghan's Command returns a creature, so Entomb can also find Storm-Kiln Artist or Archmage. Still too much mana for one card |
| Xerex Strobe-Knight, Intruder Alarm (`no` rows) | "Makes tokens only after two casts"; "helps opponents" | Together they make unbounded 2/2 tokens with no mana and no Azula, for six mana. Never mentioned. Out for the reason in section 6 |
| Solstice Revelations / Goblin Bombardment / Jhoira, Basim, Crystal Skull | 6 Mountain types / eight creatures / 19 historic cards | 7 / 9 / 21: counts older than the final list. Sulfur Falls and Drowned Catacomb say 14 lands, they are 15 |
| Temples, Thriving lands, gain lands | Behind the duals that enter untapped, and the row names Canyon Slough | The Slough always enters tapped too. Its real edge is two basic types and cycling |
| 16 `no` rows, Planetarium of Wan Shi Tong among them | Name no better card | Against the verdict rule. For Planetarium: Horizon Stone and Gearhulk do more on the turn they land |
| Black Market Connections | "No condition" | It costs 3 life a turn for the card and the Treasure, 15 over five turns. In a faster bracket that must be said |
| `allocation.md` section 4 | If she lacks answers: Venser for Fists, or Heartless Act for Opt | Both are the wrong cut (-0.8 and -1.6 by turn 8). The right one is **Heartless Act for Hidden Footblade** (+0.2 / +1.0) |
| `build.md` sections 1 to 9 | Describe the ideal draft (Day of Black Sun with X zero as the answer to tokens, Cover, Insight Engine, Diabolic Tutor) | Those cards are gone. Tokens are now answered by Ritual of Soot, Propaganda, Turnabout and Aether Gale. Rewrite before the play guide is made |

## 4. My ten best swaps

Change in points by turn 8 / 10 at the medium table.

| # | Out | In | Change | Bet? |
|---|---|---|---|---|
| 1 | Thermo-Alchemist | Abandon Attachments | +1.2 / +1.6 | **Yes** |
| 2 | Haunted Cloak | Abandon Attachments (instead of 1) | +1.7 / +2.1 | No: the model hardly sees haste, trample and vigilance |
| 3 | Hidden Footblade | Spell Pierce (after 1) | +0.5 / +0.7 | No: haste falls to 3 of 4 |
| 4 | Hidden Footblade | Heartless Act | +0.2 / +1.0 | No; first change if he lacks answers |
| 5 | Hidden Footblade | Ember Island Production | +0.5 / +0.6 | No: see section 6 |
| 6 | Hidden Footblade | Blazing Crescendo | +0.9 / +1.2 (first version of the model) | No: loses to 1 in the same job |
| 7 | Abrade | Heartless Act | about +0.4 | No: a tie, and an artifact answer is lost |
| 8 | Ritual of Soot | Blasphemous Act | not measured | No: cheaper and stops giants, but kills Azula and both engines |
| 9 | Canyon Slough | Swamp | turn 3 +0.4, turn 4 level | No: a tie |
| 10 | Fists of Flame | Venser, Shaper Savant | -0.8 / -0.7 | No |

## 5. What Azula can give up

Asked by the lead during this review: for her, being at least EQUAL to iteration 3 is now enough. Medium table, by turn 8 / 10; the list has
31.0 / 41.6 and iteration 3 has 25.5 / 34.8. All the replacements are free copies.

| Card | What it really adds to her | Best free replacement | Without it | Give it up alone? |
|---|---|---|---|---|
| Black Market Connections | The most of the seven: a card and a Treasure each turn, without Azula, for 3 life | Abandon Attachments (Blazing Crescendo if swap 1 is made) | 30.1 / 40.1 | Yes, but it costs the most |
| Kolaghan's Command | Flexibility: artifact, small creature, and the only card that returns a creature | Heartless Act | 30.7 / 41.5 | **Yes, the first to go**: no measurable loss. Artifact answers left: Abrade, Chaos Warp, Aether Gale |
| Deflecting Swat | The only free shield, abilities included; the model undervalues it when she is tapped out [J] | Redirect {U}{U}, spells only | 30.6 / 41.2 | Yes |
| Swan Song | One mana, hard counter, on the win turn | Spell Pierce | 30.5 / 41.2 | Yes |
| Underground River | Untapped blue or black | Swamp | Azula by turn 4: 83.6 to 83.1 % | Yes |
| Sulfurous Springs | Untapped black or red | Swamp | 83.0 % | Yes |
| Sunken Ruins | Double blue or double black | Swamp | 83.1 %; double colors not measured | Yes, the last land to give |

Together:

| Package given up | Turn 8 / 10 | Against iteration 3 | My judgment |
|---|---|---|---|
| Command and Swan Song | 30.6 / 41.4 | +5.1 / +6.6 | Safe |
| Command and Swat | 30.6 / 41.4 | +5.1 / +6.6 | Safe |
| Swat and Swan Song | 30.0 / 40.6 | +4.5 / +5.8 | Safe on paper; I dislike losing both cheap shields |
| Connections and Command | 29.7 / 40.0 | +4.2 / +5.2 | Safe |
| **Connections, Command and Swan Song or Swat, with swap 1** | about 30 / 40 | about +4.5 / +5.5 | **The most I would sign** |
| All four spells | 29.3 / 39.3 | +3.8 / +4.5 | Above on paper, but if the cantrip gain is not real she only equals iteration 3 (26.2 / 35.1): no cushion |

| Lands given up for basics | Azula by turn 3 / 4 / 5 | |
|---|---|---|
| Iteration 3 | 34.0 / 83.2 / 90.0 % | |
| None | 39.1 / 83.6 / 90.1 % | |
| Any two | 38.4 / 82.5 / 89.1 % | Level: one point worse on turns 4 and 5, four better on turn 3 |
| All three | 38.1 / 82.1 / 88.6 % | Level at best, and double blue and double black get worse. Not together with all four spells |

**Recommended limit:** Command, Connections, one of the two shields and two lands (keep Sunken Ruins) leave her at least equal to iteration 3.
All seven at once I would not sign. The spell packages were measured without colors and the lands apart, so the sum is judgment, not a
measurement. Whether Ezio gains from each copy is for his own reviewer.

## 6. What Bracket 4 opened

| Line | What it needs | Judgment |
|---|---|---|
| Dualcaster Mage + Ember Island Production | 8 mana in a main phase, no Azula. The 4/4 tokens have no haste, so it wins a turn later (at once with Storm-Kiln or Archmage) | Best of the newly legal lines, one slot. By my count a line is in hand by the 14th card in 41 games instead of 40 (54 instead of 52 by the 18th). The Production alone is a five-mana sorcery she never copies, and the owner already waited for the Mage "all game" with it (lesson L7). **Out, narrowly** |
| Intruder Alarm + Xerex Strobe-Knight | 3 + 3 mana and two spells cast that turn; the Knight must have been there a turn | Works without Azula, but no card in the list finds either half, and the Alarm alone keeps Azula tapped after she attacks. **Out** |
| Intruder Alarm + Venser, Joo Dee or Deadeye Navigator | A creature that makes mana, every loop | The list has none: no loop. **Out** |
| Goblin Bombardment + Dualcaster + Undying Malice | Bombardment out, then 4 mana, instant speed | It does kill the table, but it adds two weak cards. **Out** |
| Snap + Dualcaster; Reversal + Frantic Search, Turnabout or Storm-Kiln; Return the Favor + Storm-Kiln or Archmage | Azula attacking | All in the list; I derived each one again from the Oracle text. Every piece works alone |
| Godo + Helm of the Host | 11 mana, no Azula | Earns its two slots: replaced by blanks she loses 2.8 / 3.4 points, and it is the only win without her or the stack |

**Tutors.** Teachings, Solve and Shred Memory serve the loops well: a line by the 14th card in 40 of 100 games directly, 45 counting Solve for
Teachings, a turn slower (the builder's figure). **Nothing finds Godo**: he must be drawn (14 % by turn 7), so the Azula-free plan is luck.
Diabolic Tutor would fix that (49 against 40), but it is Ezio's and I do not ask for it.

## 7. The points the owner raised

| Card | Reason true? | Judgment |
|---|---|---|
| Unleash Fury | Yes. 4, 8, 16 is right, and 4 + 16 = 20 is one short of 21 | Out holds. Fists draws two and tramples: about 9, and with a copied Brainstorm first exactly 21 commander damage for three mana. Fury needs Champion's Helm (24) and an open road |
| Torrential Gearhulk, Octopus Form | Yes | In |
| Kolaghan's Command | Yes | In, but the most replaceable card of section 5 |
| Chromatic Lantern | The choice yes, the reason no (section 3) | In |
| Propaganda | Yes | In, owner proven. Defense while tapped stays at its minimum of 4 after swap 1 |
| Cathartic Reunion | Yes: a sorcery, three cards spent for three drawn | Out |

**Slight changes.** Fists over Venser: holds. Opt over Goblin Electromancer: holds in the model (+1.7 points by turn 8 at the medium table),
which ignores his body. Cloak for Siege: a real step down, since the Siege needs no equip cost; acceptable. Ritual for Black Sun: a real step
down against tokens (four mana instead of two), partly paid because Azula, Storm-Kiln and Archmage survive.

**Mana.** Azula by turn 3 / 4 / 5: 39 / 84 / 90 %, reproduced. Ramp 10 against 12 is acceptable: eight of them come down by turn 2.
The Chalice is worth 3 points on turn 3 and the Lantern 1.5 on turn 4. Path and Slough cost nothing measurable by turn 4, and two always-tapped
lands are inside the limit of three.

## Independent reading (written before opening the plan file, the notes or the verdicts)

**Commander.** {1}{U}{B}{R}, 4/4, firebending 2; every spell cast while she is attacking is copied (permanent spells too, as
tokens). Fuel: castable-in-combat spells plus the mana to cast two or three of them. Window: my combat only. Dependence: attack
engine. She dies to one spot removal between the cast and the attack, to a wipe, and to blockers with power 4 when she has no trick.
Rules points: (a) firebending is a normal triggered ability that uses the stack, so it can be a target; (b) a copy is not cast,
so copies do not trigger her, Electro or Thermo-Alchemist, but magecraft (Archmage, Storm-Kiln) counts them.

**Archetype.** Spellslinger with an attack engine; the finish is a combo web, not damage.

**Plan.** Azula on turn 3 or 4 with a shield, attack, and make one combat step big enough (copied card flow and mana) to assemble a loop.
**Backup.** Godo + Helm of the Host (11 mana, no Azula).

**Combo web I count in the list (each checked on the Oracle text):**
| Line (Azula attacking) | Mana | What it does |
|---|---|---|
| Return the Favor + Storm-Kiln Artist or Archmage Emeritus | 3 | Cast it on any spell or on her own firebending trigger; her copy targets the ORIGINAL Return the Favor, which stays on the stack, and so does every later copy: endless magecraft, so endless Treasures or the whole library. |
| Narset's Reversal + Frantic Search | 5 | Two untaps of three lands per loop of five mana: +1 mana and two loots per loop |
| Narset's Reversal + Turnabout | 6 | positive from four lands on |
| Dualcaster Mage + Snap | 5 | each recast makes a Mage and a token: four lands untapped for three mana, every creature bounced |
| Narset's Reversal + Storm-Kiln Artist + any cheap instant | about 3 | six Treasures per loop |
| Return the Favor + Narset's Reversal + Archmage or Storm-Kiln | 5 | the same with no Azula |
Sinks: Comet Storm, Electrodominance, Pull from Tomorrow, or the library from Archmage.

**Recount from the Oracle text (82 nonbasic names, 36 lands).**
| Function | Count | Cards |
|---|---|---|
| Castable in combat | 34 | 30 instants; Hidden Footblade, Amphibian Downpour, Dualcaster Mage, Torrential Gearhulk |
| Lasting ramp | 9 (10 with Connections) | Sol Ring, 4 signets, Mind Stone, Familiar, Chalice, Lantern |
| Of it, castable by turn 2 | 8 | all but the Lantern (and Connections) |
| Shield for her | 9 | Boots, Helm, Octopus Form, Swat, Redirect Lightning, Return the Favor, Swan Song, Negate, Mana Leak |
| Spot answers | 8 + burn X | Terminate, Bitter Triumph, Abrade, Kolaghan's Command, Chaos Warp, Imprisoned, Downpour, Snap; Comet Storm, Electrodominance |
| Wipes | 2 | Ritual of Soot, Aether Gale (both sorceries) |
| Haste | 4 | Boots, Cloak, Footblade, Expedite |
| Tutors | 4 | Teachings, Solve, Shred Memory (MV 2 only), Godo (Equipment only) |
| Colored sources | U 19, B 18, R 18 | lands only, filters and Exotic Orchard counted in full |

**How it loses.** To a wipe: loses her and the tax only, rebuild is the hand (fine). To eight chump blockers: one attacker is chumped
every turn; she still triggers, so only the damage plan fails. To two bigger creatures: she attacks into blocks that kill her; the
list needs removal, bounce or a first big turn. The real failure is one removal on turn 4 or 5, then six mana to recast.

## Differences with the builder

| Item | Builder | My recount |
|---|---|---|
| Castable in combat | 33 | 34: Hidden Footblade has flash and is not counted |
| Protection | 12 with second tags | 9 or 10 that protect her. Hidden Footblade and Propaganda carry the tag and do not: haste and a tax |
| Ways to win of Thermo-Alchemist | every loop | the Reversal loops only |
| Bad when drawn | 9 | 11: Comet Storm and Dualcaster Mage are also poor early. Under the limit of 12 |
| Loops, Godo line, burn | same | same |

## Findings, ranked

**BLOCKING:** none.

**IMPORTANT**
1. Abandon Attachments is left out against the best draw spells instead of the weakest slot. Fix: swap 1. [measured with my model; J]
2. The evidence for Venser and Heartless Act is a model that scores them zero. The choices hold in a model that does not, but margins and texts
   must change (section 3). [sourced: the code]
3. The fallback advice in `allocation.md` section 4 names the wrong cuts. Fix: Heartless Act for Hidden Footblade.
4. The win without Azula cannot be searched. No free card fixes it; accept it and say it in the guide.

**MINOR**
5. False or old texts of section 3 (Lantern, Entomb, Strobe-Knight, counts, 16 rows with no better card).
6. `build.md` describes a list that no longer exists.
7. Mis-tags: Hidden Footblade and Propaganda as protection.

**Pod of four.** Against removal: she dies to one spell on turn 4 or 5, with 9 or 10 shields and four cards that give haste for the recast.
Against a sweeper: little is lost except Storm-Kiln or Archmage. Graveyard hate touches only Gearhulk and the Teachings flashback. A tax effect
is the worst case, because every loop pays mana for each cast; the answers are Chaos Warp and Aether Gale. One removal in response to the win
turn stops the loops; the second plan is Godo, if drawn.

## Lessons checklist

| Lesson | Covered? | With |
|---|---|---|
| L1 one plan | Yes | the loops share their pieces with the draw and mana plan |
| L2 ratios by strategy | Yes | 34 spells for her combat; draw 11, 12 with swap 1 |
| L3 connect, survive, haste, defense | Mostly | haste 4, evasion thin (Cloak, Rogue's Passage, Turnabout, Gale); she does not need to connect |
| L4 protection by dependence | Yes | 9 or 10 |
| L5 cards judged by their turn | Yes | Chalice on turn 2 |
| L6 proven cards | Yes | Horizon Stone, Propaganda, Gearhulk, Teachings, Mana Leak, Tome, Gale, Imprisoned in the Moon. Frostcliff Siege left with a written reason |
| L7 no dead halves | Yes | Helm of the Host is the weakest alone; Ember Island stays out |
| L8 two reference boards | Yes, weaker on tokens than iteration 3 | Ritual, Propaganda, Turnabout, Gale / Terminate, Triumph, Downpour, Moon, Warp |
| L9 Salt is not the judge | Yes | no cut by score |
| L10 how to use each card | Pending | the guide must follow the final list |

## Rules checklist

| Rule | Result |
|---|---|
| Owned, enough copies, no loans or purchases | OK (free copies recounted against the four drafts) |
| Bracket 4 | PASS: 1 Game Changer (Narset), no land denial, no extra turns, no reversible card |
| `check_verdicts.py check` / `plan_density.py` | PASS / PASS with 4 WARN; with swap 1, PASS with 3 WARN (tested in a temporary copy) |
| Mandatory cards | all with a full verdict |
| `no` rows | all 330 read, not a sample: none hides a card better than the weakest of the list. I also read the Oracle text of the 520 cards of the pool (the longest ones shortened) |

## Limits of this review

My model is a judgment aid: guessed rates for removal, blocks and threats, no colors, no real opponents, and the builder's own play rules
underneath. Differences under one point mean nothing. The three checks were run on the draft and rewrote their own report files next to it.

## Verdict

**FIX (small).** Make swap 1, correct the texts of section 3, and ship. Stronger than iteration 3: yes, by a modest margin.
