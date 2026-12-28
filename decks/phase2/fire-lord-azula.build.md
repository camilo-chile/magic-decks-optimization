# Fire Lord Azula: iteration 3.5 build (2026-12-25)

> **Read this first (2026-12-27).** The list that is played is the one of the LAST section, "Final list of the optimality round"; every earlier section is history. The sections before "Final list" describe the ideal draft in `iter35/ideal/`, not the list that is played. The play guide is written from
> the `.txt`, the `.plan.json` and the "Final list" section, never from the older sections.

Status: verdicts PASS, consistency gate PASS (4 WARN, answered below), bracket PASS (floor 3, 1 Game Changer: Narset, Parter of
Veils). Built blind (`fire-lord-azula.blind.txt`), then compared with today's deck, then every owned card judged
(`fire-lord-azula.verdicts.md`: 82 in, 103 serious out, 331 short verdicts).

## 1. What the commander really does

Fire Lord Azula {1}{U}{B}{R}, 4/4 Human Noble: "Firebending 2" and "Whenever you cast a spell while Fire Lord Azula is attacking, copy
that spell."

- **Copied:** every spell cast from the moment she is declared as an attacker until combat ends or she leaves combat: instants, flash
  permanents, and spells cast while another spell resolves (Electrodominance, Torrential Gearhulk). A permanent copy is a token.
- **Not copied:** sorceries and permanents without flash cast in a main phase, and activated abilities.
- The copy is not cast (Electro and Thermo-Alchemist do not count it, magecraft does), keeps X and the modes, pays no additional cost,
  and resolves first, even if the original is countered. Blocking or untapping her does not stop it; she does not need to connect.
- **Firebending** is a trigger on attacking, not a mana ability: {R}{R} that lasts until end of combat. It pays red and generic mana,
  never blue or black, unless a filter turns it: Cascade Bluffs (blue), Izzet, Dimir and Rakdos Signet, Darkwater Catacombs,
  Shadowblood Ridge. Horizon Stone, Ozai and Electro keep what is not spent.

## 2. Profile and plan

Spellslinger with the combat_attackers modifier, attack engine. One plan: she attacks every turn from turn 4, protected, and each
instant is doubled; constant draw keeps the hand full; the game ends in one protected combat.

| Job | Pieces |
|---|---|
| Constant draw | Archmage Emeritus, Black Market Connections, Insight Engine, Tome of Legends, Frostcliff Siege (Jeskai) |
| Draw doubled in combat | Fact or Fiction, Thirst for Knowledge, Big Score, Frantic Search, Pull from Tomorrow, Thrill of Possibility, Fists of Flame, Expedite, Brainstorm, Consider, Opt |
| Blocking her is a mistake | Cover of Darkness (name Noble: Azula and Ozai), Rogue's Passage, Turnabout, Snap, Fists of Flame, Octopus Form, Champion's Helm, Frostcliff Siege (Temur), instant removal |
| Keeping her alive | Swiftfoot Boots, Champion's Helm, Octopus Form, Deflecting Swat, Redirect Lightning, Return the Favor, Narset's Reversal, Swan Song, Negate, Mana Leak |
| Defense while tapped | Propaganda, Octopus Form (untaps her), Nightscape Familiar, removal |

## 3. Win lines

1. **Loops while Azula attacks** (connecting is not needed; aim her copy at the original spell):
   - Narset's Reversal + Frantic Search (dig), + Turnabout (mana), + Storm-Kiln Artist (Treasures);
   - Return the Favor + Storm-Kiln Artist (Treasures) or Archmage Emeritus (cards; his draws are mandatory, stop before the library ends);
   - Snap + Dualcaster Mage (untapped lands, every opposing creature bounced).
2. **Copied Comet Storm**, kicked twice: 2X to each opponent. Turnabout with six lands leaves about 16 mana for it. Electrodominance is
   the smaller version and also casts a card from hand.
3. **Without Azula:** Godo fetches Helm of the Host: unlimited combats the next turn. Ozai attacks at once for seven.

Access: with 14 cards seen, 45 % of games hold a full line (35 % without Diabolic Tutor); with 18 cards, 56 %.

## 4. Mana

36 lands (Island 7, Swamp 5, Mountain 5, 19 nonbasic), 7 rocks, Nightscape Familiar. Land sources: blue 19, black 18, red 17. Average
mana value of the 63 nonland cards: 2.67. Curve: 1: 8, 2: 26, 3: 16, 4: 8, 5: 2, 6: 3.

| 60,000 simulated games | Keep within the free mulligan | Azula by turn 3 | by turn 4 | by turn 5 |
|---|---|---|---|---|
| Today's deck | 83.5 % | 31.7 % | 79.3 % | 87.2 % |
| This list | 86.2 % | 41.0 % | 82.8 % | 89.5 % |

## 5. Mulligan and play pattern

Keep three or four lands, or two lands with a two-mana rock or Sol Ring. Take the free mulligan on two lands and no rock, and on five
lands with no early play. Of 20 seeded hands I keep 12 (60 %; the simulation says 63 %).

Five hands played forward with their real draws: Azula on turns 3, 2, 3, 3 and 4. The turn-4 one was stuck on two lands until turn 6 and
still cast her, thanks to two Signets, and refilled with a copied Big Score. The usual first attack: firebending pays Thrill of
Possibility, Fists of Flame or Abrade in full, and the lands stay up for a counterspell.

Three disrupted reads:

- **Azula killed on turn 3 (hand 1):** four lands, a Signet and Fellwar Stone pay the six mana on turn 5; Terminate and Chaos Warp hold.
- **Sweeper on turn 5 (hand 4):** Negate answers it with two lands up; without it, five lands and Sol Ring recast her the next turn.
- **Spot removal in the first combat (hand 5):** Deflecting Swat is free and copied, or Redirect Lightning for three mana.

Against boards:

- **Many tokens:** Day of Black Sun with X zero, Propaganda, Turnabout, Aether Gale.
- **Two or more giants:** Terminate or Bitter Triumph copied, Amphibian Downpour, Imprisoned in the Moon.
- **Combo player:** Swan Song, Negate, Mana Leak, Narset's Reversal; Narset stops their draws.
- **Real weakness:** a fast board before turn 5 with no Propaganda, and a table that kills Azula twice.

## 6. Gate WARNs

| WARN | Reason |
|---|---|
| attackers 4 of 12 | One attacker is the engine: she needs to attack, not a team. Godo, Ozai, Electro and Gearhulk are the others |
| haste 3 of 4 | Boots, Siege and Expedite; Ozai has his own. Hidden Footblade as the fourth was worth 0.2 points in the model |
| team_evasion 5 of 6 | She triggers on attacking; evasion only decides whether she survives and connects |
| ramp 9 of 12 | Average mana value 2.67, and firebending, Turnabout, Snap, Frantic Search, Big Score and Storm-Kiln Artist are the mana of the turns that matter |

## 7. Changes against today's deck

| Out | In | Margin |
|---|---|---|
| Everflowing Chalice | Fellwar Stone | clear |
| Bender's Waterskin | Diabolic Tutor | clear |
| Theater of Horrors | Black Market Connections | clear |
| Heartless Act | Abrade | clear |
| Chromatic Lantern | Rakdos Signet | slight |
| Stormcatch Mentor | Consider | slight |
| Goblin Electromancer | Opt | slight |
| Hidden Footblade | Cover of Darkness | slight |
| Thermo-Alchemist | Insight Engine | slight |
| Venser, Shaper Savant | Fists of Flame | slight |

Also one Mountain becomes a Swamp. The reasons are in the verdicts file.

## 8. The owner's questions

- **Unleash Fury: out, a close call.** His count is right: 4, 8, 16, for free with firebending. But 16 is not 21. From a fresh start it
  kills one player on the third connecting hit, it does not trample, and it gives no card back. Fists of Flame costs the same, tramples
  for about nine and draws two. It becomes a one-hit kill (24) with Champion's Helm or a copied Octopus Form. If he wants to try it, the
  cut is Fists of Flame.
- **Does the deck answer artifacts? Yes, better than today.** Abrade is back (two artifacts for free in her combat), beside Kolaghan's
  Command, Chaos Warp and Aether Gale, with Negate and Mana Leak on the stack. Enchantments are thinner: Chaos Warp and Aether Gale, with
  Swan Song, Negate and Mana Leak on the stack.
- **Cards he has proved:** Torrential Gearhulk, Mana Leak, Horizon Stone, Propaganda, Frostcliff Siege, Kolaghan's Command, Octopus Form,
  Mystical Teachings and Tome of Legends all stay. Chromatic Lantern, which he brought back himself, goes by a slight margin.

## 9. Second pass: the opposite side

| Weakest in the list | Strongest case against it | Result |
|---|---|---|
| Goblin Electromancer | Opt adds 0.6 to 2.4 points more by turn 8 in every version of the model | **changed: Opt in** |
| Electro | Blazing Crescendo: 0.9 to 1.4 points against 0.6 to 1.8 once Electro's banked red is modeled | stays, a tie |
| Redirect Lightning | Undying Malice, or a cantrip: only 0.3 to 0.5 points | stays: the model barely sees protection |
| Champion's Helm | Haunted Cloak: haste, trample, vigilance | stays: lasting hexproof, and a 6/6 survives blocks |
| Cover of Darkness | Infernal Grasp | stays: it works every turn; removal already has 13 pieces |
| Imprisoned in the Moon | Infernal Grasp, Go for the Throat | stays: the lasting answer to a commander |
| Aether Gale | Blasphemous Act: often one to three mana | stays: it spares our engines. The Act is better when far behind |
| Rakdos Signet | Chromatic Lantern | stays: 1.4 points, and a turn earlier |
| Horizon Stone | Blazing Crescendo | stays: 0.9 to 1.5 points, and proven by the owner |
| Consider | Thermo-Alchemist: 0.5 to 1.0 points | stays: 1.5 to 2.4 points |

Also argued again and left out: Unleash Fury, Venser, Abandon Attachments.

## 10. Scarce copies

One copy each, and played today by another deck:

| Card | Also in | Worth here | Fallback |
|---|---|---|---|
| Black Market Connections | Ezio | high: constant draw and mana | Theater of Horrors |
| Diabolic Tutor | Ezio | high: 10 points of access to a line | Reckless Handling |
| Fellwar Stone | Ezio | medium | Everflowing Chalice |
| Rakdos Signet | Ezio | medium: also a firebending filter | Chromatic Lantern |
| Insight Engine | Kilo (the Spanish copy) | medium | Blazing Crescendo |

The other five new cards (Abrade, Consider, Opt, Cover of Darkness, Fists of Flame) are in no deck as built today. If all five are lost,
three of the fallbacks are cards of today's deck (Theater, Chalice, Lantern) and the gain over it is roughly halved (my judgment, not measured).

## 11. Honest power estimate

A solitaire model (160,000 games, optimistic, no opponents; only the difference means something) assembles a win line by turn 8 in 59 %
of games against 48 % for today's deck; when two or three mana are held for protection, 33 % against 27 %. The gain comes from earlier
Azulas, one more tutor and more draw. Against real tables I expect a visible but modest step, not a new class of deck. Commander Salt has
not measured this list (today's deck: 6.9, Bracket 3, 2026-11-21); expert estimates have run high before, so I give no figure.

The model ignores colors, blockers and most interaction, so it undervalues protection, removal and combat tricks (Unleash Fury included).

## 12. Sources

- Oracle text of the 520 owned cards in her colors; Scryfall rulings (Azula, Return the Favor, Electro, Horizon Stone, Narset's Reversal,
  Turnabout, Glamdring, Ozai, Electrodominance, Torrential Gearhulk, Shred Memory, Day of Black Sun and others).
- Commander Spellbook API (lines and bracket flags); EDHREC JSON for Azula (upgraded, optimized, cEDH).
- The project's commander study, owner lessons, play review and card review.

## After the sharing (2026-12-26)

The list above was the ideal draft (kept in `iter35/ideal/`). The real list, with the copies left after the sharing (`allocation.md`):

- Lost to Ezio: Diabolic Tutor, Fellwar Stone, Day of Black Sun, Frostcliff Siege, Cover of Darkness, Choked Estuary, Foreboding Ruins. Lost to Kilo: Insight Engine.
- In their place: Everflowing Chalice, Chromatic Lantern, Ritual of Soot, Haunted Cloak, Hidden Footblade, Path of Ancestry, Canyon Slough, Thermo-Alchemist.
- Kept: Godo with Helm of the Host, Black Market Connections, Kolaghan's Command, Deflecting Swat, Swan Song, Torrential Gearhulk, three contested duals.
- Section 9 rests on the draft: Opt and Consider now also win because Ritual of Soot would kill the two cost reducers.
- Same model as before (no opponents): table dead by turn 8 / 10 in 55 / 71 of 100 games; iteration 3 gives 49 / 65, the draft 60 / 77. Azula castable by turn 3 / 4: 39 / 84 % (34 / 83 today).
- A full win line by the 14th card: about 45 %, as today; the 53 % needed the Tutor.
- Gate: PASS with four notes: attackers 4 (she is the plan), team evasion 4, ramp 10, draw 11. Bracket check PASS.
- Judgment: stronger than iteration 3 by speed and card flow, by the smallest margin of the four decks. The price is Venser and Heartless Act.

## Final list (step 5b, 2026-12-26)

- After the review and Ezio's needs: Thermo-Alchemist -> Abandon Attachments, Black Market Connections -> Theater of Horrors, Deflecting Swat -> Redirect, Underground River -> Choked Estuary,
  Sulfurous Springs -> Foreboding Ruins. The last four gave their copies to Ezio.
- After the comparison with every older version: Heartless Act -> Entomb instead of Abrade (Abrade out). His second Entomb was free. One mana puts Mystical Teachings in the graveyard, and its
  flashback is copied in her combat: a tutor for two instants.
- Same model, flashback of the Teachings and sorceries now played as printed; percent of games with the table dead by turn 8 (alone / normal / hard opponents): final 62.1 / 33.0 / 14.6; with Abrade
  57.1 / 30.6 / 13.3; iteration 3 48.4 / 26.0 / 11.0; iteration 2 about level with 3; iteration 1 37.3 / 18.5 / 7.4; base list about 2 / 1 / 0.
- Commander Salt still rates iteration 1 higher (8.2): it scores six combo lines with seven tutors as ideal draws, but that list has no haste beyond Boots and the Siege, and half the draw.
- Azula castable by turn 3 / 4: 38 / 82 % (iteration 3: 34 / 83 %).
- Tokens are answered by Ritual of Soot, Propaganda, Turnabout and Aether Gale. The win without her is Godo with Helm of the Host, and no card of the list can search for Godo.
- If she lacks answers in real games: Heartless Act or Abrade for Hidden Footblade. Answers to an artifact are now Kolaghan's Command, Chaos Warp, Aether Gale and the counterspells, as in iteration 3.
- Gate PASS with three warnings (attackers 4, team evasion 4, ramp 9): she attacks alone and firebending is the rest of the mana. Bracket check PASS.

## Final list of the optimality round (2026-12-27)

Against the list of 2026-12-26 (`decks/phase2/iter35/`):
- In: Solstice Revelations; Blazing Crescendo; Bender's Waterskin; Ponder; Faithless Looting.
- Out: Theater of Horrors; Godo, Bandit Warlord; Helm of the Host; Hidden Footblade; Imprisoned in the Moon.
- Whole deck, W = wins by turns 8 to 15 per 100 simulated games (it compares lists, it is not a real win rate): +3.73 [3.32, 4.14] against the list of 2026-12-26, +11.71 [11.16, 12.26] against iteration 3; without counting any Narset's Reversal win: +0.91 and +7.15.
- Commander Salt, 2026-12-27: 7.1 (7.0 before).
- Reason of every card, in or out: `decks/phase2/optimal/fire-lord-azula.reasons.json` and `.expert.json` (measured before the copies were shared; the swaps decided in the sharing step are in `owner-decisions.md` and `next-purchase.md` section 6).
- Consistency gate PASS, Bracket 4 check PASS, all copies owned.
