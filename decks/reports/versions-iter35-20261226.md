# Every version of the four decks compared, 2026-12-26

Question of the owner: is the iteration 3.5 list the best version of each deck so far? Lists: `decks/history/`. Links and Commander Salt readings:
`decks/history/history.json`.

**Answer: yes for the four decks in our simulations, with two honest limits.** Commander Salt rates iteration 1 of Azula and Ezio higher, and Kilo's
iteration 2 is slightly faster before turn 12.

## Simulated results (percent of games)

| Deck | Measure | Iter 3.5 | Iter 3 | Iter 2 | Iter 1 | Base |
|---|---|---|---|---|---|---|
| Ezio (200,000 games) | game won by turn 10 | **16.5** | 12.8 | 11.9 | 1.7 | - |
| Ezio | game won by turn 15 | **53.3** | 44.9 | 42.1 | 21.5 | - |
| Ezio | he dies first (lower is better) | **15.6** | 20.6 | 24.1 | 19.3 | - |
| Toph | table dead by turn 10 | **19.7** | 14.9 | 13.9 | 12.9 | 2.2 |
| Toph | table dead by turn 12 | **39.6** | 33.8 | 28.8 | 26.9 | 7.4 |
| Azula | win turn by 8, no opposition | **62.1** | 48.4 | about level with iter 3 | 37.3 | 2.1 |
| Azula | win turn by 8, normal table | **33.0** | 26.0 | about level with iter 3 | 18.5 | 0.8 |
| Azula | win turn by 8, hard table | **14.6** | 11.0 | about level with iter 3 | 7.4 | 0.2 |
| Kilo | win by turn 10 | 4.7 | 4.1 | **6.9** | - | 4.0 |
| Kilo | win by turn 12 | 16.8 | 13.8 | 17.0 | - | 16.0 |
| Kilo | win by turn 14 | **31.5** | 25.3 | 28.4 | - | 28.9 |
| Kilo | win by turn 16 | **44.8** | 35.0 | 38.0 | - | 39.2 |

Kilo's iteration 2 used cards he does not own (poison payoffs, Flux Channeler, Tribute Mage, Counterspell); it cannot be built from the collection.

## Ezio under other assumptions (game won by turn 15)

| Table | Iter 3.5 | Draft approved first | Iter 3 | Iter 2 | Iter 1 |
|---|---|---|---|---|---|
| Mixed (main) | **53.3** | 50.0 | 44.9 | 42.1 | 21.5 |
| Wide boards | **68.5** | 65.0 | 58.5 | 59.0 | 26.2 |
| Midrange | **46.4** | 43.5 | 37.4 | 34.4 | 17.5 |
| Control | **33.3** | 31.0 | 28.6 | 25.3 | 14.1 |
| Half the removal / 1.5 times | **79.3 / 27.7** | 76.3 / 25.2 | 70.7 / 22.2 | 69.5 / 19.8 | 45.9 / 9.0 |
| Half the blockers / 1.5 times | **67.3 / 37.3** | 64.1 / 34.5 | 60.5 / 29.5 | 58.0 / 27.2 | 37.0 / 10.9 |

## The last change of Ezio (after the owner approved the draft)

| Out | In | Won by T10 | Won by T15 | Dies first |
|---|---|---|---|---|
| Haytham Kenway and Haystack | Adéwalé, Breaker of Chains and Thorn of the Black Rose | +1.05 | +3.2 | -1.1 |

- Better in the eleven scenarios of the final run (pods, removal, blockers, combo credit). The same pair was also ahead with new cards valued at half and with six pilots whose
  card values were moved at random by up to 30 %.
- Etrata, the Silencer stays. Taking her out in place of Haystack is a tie (+0.2 by turn 15) with 0.35 more first deaths.
- Lion Vulture stays out although it would win 1.4 more games of a hundred by turn 15 in Etrata's slot (ahead in nine of nine runs). Reasons: the
  simulator undervalues removal and Haytham already leaves; it is no Assassin, so it always costs four; it lands on turn 9 on average, draws two cards a game and
  none in 22 of a hundred; the owner played it and found it slow.
- Commander's Sphere, Utter End, Propaganda and Royal Assassin stay (the owner's proven or defended cards), although some swaps for them also tested ahead.

## Commander Salt (power)

| Deck | Base | Iter 1 | Iter 2 | Iter 3 | Iter 3.5 |
|---|---|---|---|---|---|
| Azula | 3.9 | 8.2 | 6.9 | 6.9 | 7.0 |
| Toph | 4.9 | 5.9 | 6.9 | 7.2 | 7.2 |
| Ezio | - | 7.7 | 6.5 | 6.5 | 6.5 |
| Kilo | 3.8 | - | 4.2 | 3.7 | 3.7 |

Salt rates the potential of ideal draws. Iteration 1 of Azula and Ezio was built on tutors into exact combos, which Salt rewards; that Ezio lost two games
badly, and the owner then set consistency first and Salt second.

## Limits
- The simulators are ours (a local copy, not under version control, is in `data/cache/simulators-iter35/`). They play one deck against modelled opponents (removal, wipes, blockers, clocks), not against real players, and they compare
  versions of the SAME deck only. Politics, table talk and pilot skill are not in them.
- A difference under about 0.3 points is a tie. No simulation makes a list unbeatable: a real game that contradicts it is new evidence.
