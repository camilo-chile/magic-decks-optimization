# Consistency gate: ezio-auditore-da-firenze (PASS)

Plan: Assassin tempo that ends the table: Ezio lands on turn 2, Ezio and cheap evasive Assassins connect from turn 3, every Assassin then costs {B}{B} for the rest of the turn and every hit draws or makes a body; Cover of Darkness, Assassin Gauntlet, Frostcliff Siege and the unblockable or flying Assassins carry the team past any wall of blockers onto ONE player until he has 10 or less life, where Ezio's {W}{U}{B}{R}{G} trigger (or plain damage) removes him, and with Ramses on the battlefield that first elimination wins the whole game.
Backup: Without Ezio or Ramses the same Assassins keep connecting (any Assassin's hit turns the printed freerunning cards on) and kill by damage under Arno, Bayek and Overpowering Attack, Arbaaz Mir and Shao Jun lower all three opponents without combat, the taxes and Royal Assassin hold the counterattack, and Restart Sequence, Layla, Jacob, Altaïr and The Revelations of Ezio rebuild after a wipe.
Archetype: combat_attackers + alternate_kill (plan)

## Failures

- none

## Warnings

- support line team_evasion: 5 pieces, the combat_attackers profile asks 6; write the reason in the profile table or promote the line to a declared function
- base: 9 ramp cards, the combat_attackers profile asks for 10 or more
- base: 3 protection cards, the combat_attackers profile asks for 6 or more

## Functions

Pieces count the commander (guaranteed) and the tutors that can fetch for the function; the odds are WITHOUT the commander, and a function the commander guarantees says so.

| Function | Needed by | Required | Pieces | Without commander | P(1+ in 7 cards) | P(1+ in 12 cards) | P(1+ in 16 cards) | P(1+ in 20 cards) |
|---|---|---|---|---|---|---|---|---|
| attackers | early (judged at 12 cards) | 12 | 27 | 26 (commander guaranteed) | 89% | 98% | 100% | 100% |
| through_wide_board | early (judged at 12 cards) | 10 | 17 | 17 | 74% | 91% | 96% | 99% |
| through_big_creatures | early (judged at 12 cards) | 10 | 17 | 17 | 74% | 91% | 96% | 99% |
| condition_enablers | early (judged at 12 cards) | 10 | 22 | 21 (commander guaranteed) | 82% | 95% | 98% | 100% |
| team_finishers | late (judged at 20 cards) | 6 | 9 | 9 | 50% | 70% | 81% | 88% |

## Support lines

| Line | Pieces | Profile minimum | Reported |
|---|---|---|---|
| haste | 4 | 4 | yes |
| team_evasion | 5 | 6 | yes |
| defense_while_tapped | 5 | 4 | yes |
| combat_draw | 9 | 4 | yes |
| wipe_insurance | 6 | 2 | yes |
| payment_enablers | 12 | 6 | yes |

## Tags

Plan cards (engine, payoff, backup): 34 of 63 non-land cards (54%). Plan cards in no function and no route: 0.

| Tag | Cards (primary tag) |
|---|---|
| backup | 2 |
| draw | 7 |
| engine | 21 |
| land | 36 |
| payoff | 11 |
| protection | 3 |
| ramp | 8 |
| removal | 8 |
| tutor | 2 |
| wipe | 1 |

Base functions, counting second tags too: ramp 9, draw 13, removal 10, wipe 1, protection 3.

## Win routes

- One elimination, made a table win by Ramses (combat): magister sphinx, ramses, assassin lord, unstoppable slasher. Against three opponents: With Ramses out, any opponent who loses the game in a turn in which an Assassin of mine attacked him makes me win at once, so ONE elimination beats all three. The elimination: Ezio connects with a player at 10 or less and I pay {W}{U}{B}{R}{G}, or damage does it. Magister Sphinx sets a life total to 10, Unstoppable Slasher halves one. Without Ramses the route repeats once per opponent. Ramses is found by Diabolic Tutor, or by Entomb with Restart Sequence, Layla, Jacob, Altaïr or The Revelations of Ezio.
- Assassin team beatdown (combat): arno dorian, bayek of siwa, overpowering attack. Against three opponents: The whole team hits every combat: Arno gives each other Assassin +2/+0, Bayek gives the historic attackers double strike, Overpowering Attack untaps the attackers for a second combat with every trigger again. The damage can be split over three opponents or put on one after another; each kill by damage also counts for Ramses.
- Noncombat damage to each opponent (noncombat): arbaaz mir, shao jun. Against three opponents: Both hit EACH opponent and no blocker matters: Arbaaz Mir deals 1 to each opponent for every nontoken legend, artifact or Saga that enters, Shao Jun deals 1 to each opponent for every two untapped artifacts I tap. They bring all three opponents toward 10 at the same time.
- Godo and Helm of the Host (combat): godo, bandit warlord, helm of the host. Against three opponents: Godo puts Helm of the Host onto the battlefield; once equipped (five mana) every combat makes a new hasty Godo whose first attack untaps the team and adds another combat: attacks without end against the three players, with every Assassin trigger again. It needs neither Ezio nor Ramses.

Cards bad when drawn (early and late only): {'early': 9, 'late': 3}
