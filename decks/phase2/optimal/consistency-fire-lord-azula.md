# Consistency gate: fire-lord-azula (PASS)

Plan: Fire Lord Azula attacks every turn from turn 4 (haste from Swiftfoot Boots, Haunted Cloak, Hidden Footblade or Expedite; hexproof from Boots, Champion's Helm and Octopus Form; redirects and three cheap counters behind her; Haunted Cloak, Rogue's Passage, copied removal and Fists of Flame make blocking her a bad deal); while she attacks every instant and flash spell is copied and her firebending mana pays for the red ones, so draw, removal and tutors are two-for-ones, while Archmage Emeritus and Tome of Legends draw every turn, and Solstice Revelations, an instant, gives two cards or two spells for three mana when she copies it and comes back once from the graveyard; the win comes in one protected combat: a loop of two cards with her (Narset's Reversal with Frantic Search, Turnabout or Storm-Kiln Artist; Return the Favor with Storm-Kiln Artist or Archmage Emeritus; Snap with Dualcaster Mage) makes unbounded mana, Treasures or cards, and a multikicked, copied Comet Storm is lethal to each opponent at once.
Backup: Without a loop the same cards win fairly: Turnabout, Snap, Frantic Search, Big Score, Storm-Kiln Artist and banked mana (Horizon Stone, Ozai, Electro, Treasures) pay for a copied Comet Storm or Electrodominance; with Azula answered, Godo fetches Helm of the Host for unlimited combats and Ozai attacks with haste.
Archetype: spellslinger + combat_attackers (modifier)

## Failures

- none

## Warnings

- support line attackers: 3 pieces, the spellslinger profile asks 12; write the reason in the profile table or promote the line to a declared function
- support line haste: 3 pieces, the spellslinger profile asks 4; write the reason in the profile table or promote the line to a declared function
- support line team_evasion: 4 pieces, the spellslinger profile asks 6; write the reason in the profile table or promote the line to a declared function
- base: 10 ramp cards, the spellslinger profile asks for 12 or more

## Functions

Pieces count the commander (guaranteed) and the tutors that can fetch for the function; the odds are WITHOUT the commander, and a function the commander guarantees says so.

| Function | Needed by | Required | Pieces | Without commander | P(1+ in 7 cards) | P(1+ in 12 cards) | P(1+ in 16 cards) | P(1+ in 20 cards) |
|---|---|---|---|---|---|---|---|---|
| spell_density | early (judged at 12 cards) | 30 | 38 | 38 | 97% | 100% | 100% | 100% |
| spell_payoffs | late (judged at 20 cards) | 6 | 10 | 9 (commander guaranteed) | 50% | 70% | 81% | 88% |
| through_wide_board | early (judged at 12 cards) | 10 | 13 | 13 | 64% | 83% | 91% | 96% |
| through_big_creatures | early (judged at 12 cards) | 10 | 15 | 15 | 70% | 88% | 94% | 97% |
| window_mana | late (judged at 20 cards) | 6 | 14 | 14 | 67% | 86% | 93% | 97% |

## Support lines

| Line | Pieces | Profile minimum | Reported |
|---|---|---|---|
| cost_reducers | 2 | 2 | yes |
| attackers | 3 | 12 | yes |
| haste | 3 | 4 | yes |
| team_evasion | 4 | 6 | yes |
| defense_while_tapped | 4 | 4 | yes |
| combat_draw | 5 | 4 | yes |
| wipe_insurance | 4 | 2 | yes |

## Tags

Plan cards (engine, payoff, backup): 18 of 63 non-land cards (29%). Plan cards in no function and no route: 0.

| Tag | Cards (primary tag) |
|---|---|
| backup | 1 |
| draw | 15 |
| engine | 9 |
| land | 36 |
| payoff | 8 |
| protection | 9 |
| ramp | 10 |
| removal | 5 |
| tutor | 4 |
| wipe | 2 |

Base functions, counting second tags too: ramp 10, draw 15, removal 11, wipe 2, protection 11.

## Win routes

- Azula three-card loops (noncombat): archmage emeritus, dualcaster mage, frantic search, narset's reversal, return the favor, snap, storm-kiln artist, turnabout. Against three opponents: While Azula attacks (she need not connect). Narset's Reversal: her copy targets the original Reversal, which copies and returns the other spell; with Turnabout it is unbounded mana, with Storm-Kiln Artist unbounded Treasures, with Frantic Search it digs through the library at a small mana profit. Return the Favor: her copy targets the original, and each copy makes the next one, so magecraft triggers without end: Treasures with Storm-Kiln Artist, any number of cards with Archmage Emeritus. Snap with Dualcaster Mage: unbounded untapped lands and every opposing creature bounced. The mana goes into Comet Storm kicked twice, copied: every opponent dies at once. Mystical Teachings copied in the window finds two instants (the whole Reversal line), and Entomb puts it in the graveyard for one mana, where its flashback ({5}{B}, part of it paid by firebending) is copied the same way; Solve the Equation and Shred Memory (mana value 2) find the missing spell. Never pass the library size with Archmage out: his draws are mandatory.
- Copied X burn to each opponent (noncombat): comet storm, electrodominance. Against three opponents: Comet Storm kicked twice names all three opponents and Azula copies it: 2X to each. Turnabout cast in combat untaps every land twice, Glamdring takes Azula's power off the cost, Horizon Stone, Ozai, Electro and Treasures bring mana from earlier turns. Without Azula it is cast once. Electrodominance copied is 2X to one or two players and two free spells, sorceries included.

Cards bad when drawn (early and late only): {'early': 7, 'late': 1}
