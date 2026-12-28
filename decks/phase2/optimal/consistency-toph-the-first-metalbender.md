# Consistency gate: toph-the-first-metalbender (PASS)

Plan: Landfall with Toph: ramp that puts real lands onto the battlefield, fetch lands and self-sacrificing artifacts that earthbend returns every turn, and cheap artifacts that enter as lands make two or more land entries a turn from turn 4; each entry drains every opponent (Sabotender, Tannuk, Valakut Exploration, Reckless Fireweaver) or makes mana, cards and bodies (Baloths, Omnath), and the table dies to the drain, to a loop, or to extra combats (unlimited with Bumi as a land).
Backup: The same lands and counters attack: Bumi, The Earth King, Baloths, Omnath and Seismic Tutelage turn the entries into big attackers when the drain pieces are gone; after a wipe the earthbent lands come back, and Valakut Exploration and Wrenn refill.
Archetype: landfall_lands

## Failures

- none

## Warnings

- support line land_recursion: 1 pieces, the landfall_lands profile asks 3; write the reason in the profile table or promote the line to a declared function
- support line wipe_insurance: 0 pieces, the landfall_lands profile asks 2; write the reason in the profile table or promote the line to a declared function

## Functions

Pieces count the commander (guaranteed) and the tutors that can fetch for the function; the odds are WITHOUT the commander, and a function the commander guarantees says so.

| Function | Needed by | Required | Pieces | Without commander | P(1+ in 7 cards) | P(1+ in 12 cards) | P(1+ in 16 cards) | P(1+ in 20 cards) |
|---|---|---|---|---|---|---|---|---|
| land_entries | early (judged at 12 cards) | 12 | 19 | 18 (commander guaranteed) | 77% | 92% | 97% | 99% |
| landfall_payoffs | early (judged at 12 cards) | 10 | 13 | 13 | 64% | 83% | 91% | 96% |
| through_wide_board | early (judged at 12 cards) | 10 | 15 | 15 | 70% | 88% | 94% | 97% |
| through_big_creatures | early (judged at 12 cards) | 10 | 10 | 10 | 54% | 74% | 84% | 91% |
| earthbend_and_counters | early (judged at 12 cards) | 10 | 13 | 12 (commander guaranteed) | 61% | 81% | 90% | 94% |
| artifact_lands | early (judged at 12 cards) | 10 | 16 | 16 | 72% | 90% | 95% | 98% |

## Support lines

| Line | Pieces | Profile minimum | Reported |
|---|---|---|---|
| extra_land_drops | 7 | 5 | yes |
| land_recursion | 1 | 3 | yes |
| mana_sinks | 6 | 3 | yes |
| wipe_insurance | 0 | 2 | yes |

## Tags

Plan cards (engine, payoff, backup): 15 of 61 non-land cards (25%). Plan cards in no function and no route: 0.

| Tag | Cards (primary tag) |
|---|---|
| draw | 10 |
| engine | 7 |
| land | 38 |
| payoff | 8 |
| protection | 3 |
| ramp | 21 |
| removal | 8 |
| tutor | 3 |
| wipe | 1 |

Base functions, counting second tags too: ramp 21, draw 15, removal 9, wipe 1, protection 5.

## Win routes

- landfall and artifact drain (noncombat): reckless fireweaver, sabotender, tannuk, memorial ensign, valakut exploration. Against three opponents: every trigger hits each opponent at once, so blockers and the number of players do not matter
- Bumi and the land army (combat): ashaya, soul of the wild, blossoming tortoise, bumi, unleashed, liquimetal coating, moraug, fury of akoum, omnath, locus of rage, rampaging baloths, seismic tutelage, the earth king. Against three opponents: Moraug gives an extra combat for each land that enters in the main phase, Omnath leaves a 5/5 for each entry and 3 damage when one dies; one body per land entry (Baloths) splits the damage over the three; trample and the extra combats of Bumi do the rest; with Toph out, Liquimetal Coating (or Ashaya without her) turns Bumi into a land, so he attacks in his own extra combats without end while he connects; and with Ashaya and Goblin Bombardment on the table he earthbends himself, is sacrificed for one damage and returns without end, which needs no attack and is the best answer to a wall of blockers
- Gruul Turf loop (noncombat): goblin bombardment, gruul turf, mishra's bauble, toph, hardheaded teacher, zuran orb. Against three opponents: with the commander out, each 0-mana artifact cast earthbends Gruul Turf, a free outlet sacrifices it, and the Turf comes back and returns the artifact to hand: unlimited Bombardment damage, or unlimited land entries, artifact entries and life with Zuran Orb
- Springheart Nantuko loop (noncombat): lotus cobra, springheart nantuko, tireless provisioner. Against three opponents: Nantuko on an earthbent basic plus Cobra or Provisioner makes unlimited land entries, which any landfall payoff turns into the whole table

Cards bad when drawn (early and late only): {'late': 4, 'early': 5}
