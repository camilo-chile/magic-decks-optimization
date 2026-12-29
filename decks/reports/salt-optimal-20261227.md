# Moxfield list replacement and Commander Salt readings, 2026-12-27

Browser task in the owner's signed-in Chrome. Four existing Moxfield decks had their card list replaced by Bulk Edit (name, visibility and commander kept). Each deck was submitted to Commander Salt from its Moxfield link and read on the deck page. Nothing was created, renamed, deleted or signed in.

| Deck | Moxfield link | Salt link | Power | Bracket (WotC / Salt) | SALT | Consistency | Efficiency | Interaction | Win conditions | Card count (Moxfield) | Time read |
|---|---|---|---|---|---|---|---|---|---|---|---|
| Iter 3.5 - Ezio | https://moxfield.com/decks/0H8fbbJiDUq7SO0LLwTYww | https://www.commandersalt.com/details/deck/eee1ba45762bdd79518943ff2e205933 | 6.4 (Focused Casual) | 4 / not read (page shows "High-Power") | 51.0 | 205 /100 | 163 /100 | 213 /140 | 409 /200 | 100 (commander + 99 main) | 2026-12-27 22:15 (GMT-3) |
| Iter 3.5 - Toph | https://moxfield.com/decks/SIq93HhvskCLqGf5aZknog | https://www.commandersalt.com/details/deck/d58b5303b8ba643025dace25a7132404 | 5.4 | 4 / not read (page shows "High-Power") | 104.7 | 316 /100 | 267 /100 | 171 /140 | 1938 /200 | 100 (commander + 99 main) | 2026-12-27 22:16 (GMT-3) |
| Iter 3.5 - Azula | https://moxfield.com/decks/Ff-jufA7IU6G7jUIKw6kTQ | https://www.commandersalt.com/details/deck/ffdcdc6e519beb808e1fef2b1411d532 | 7.1 (Optimized) | 3 / not read (page shows "Clash") | 71.9 | 317 /100 | 376 /100 | 246 /140 | 160 /200 | 100 (commander + 99 main) | 2026-12-27 22:17 (GMT-3) |
| Kilo | https://moxfield.com/decks/T3GaKlqrlEayd8RHd9yTOQ | https://www.commandersalt.com/details/deck/1b92be54ee2f2b845f2e63e35b2e1d86 | 4.0 (Casual) | 2 / not read (page shows "Battlecruiser") | 52.4 | 233 /100 | 144 /100 | 107 /140 | 106 /200 | 100 (commander + 99 main) | 2026-12-27 22:18 (GMT-3) |

## Notes

### Iter 3.5 - Ezio
- Moxfield: 100 cards, commander Ezio Auditore da Firenze x1. Checked by the Moxfield deck endpoint: Adrestia (foil), Basim Ibn Ishaq, Eivor, Raven Eagle present; Hakoda, Gold-Forged Thopteryx, Glacial Fortress, Mechanical Glider, Prairie Stream, Sulfur Falls absent.
- Moxfield merges basic lands of one name under one printing: the file's Swamp (ACR) 106 x2 and Swamp (TLA) 284 x10 show as one row, "12 Swamp (ACR) 106" (84 rows for 85 file lines). Card count and quantity are correct; the TLA printing of the 10 Swamps is not kept by Moxfield.
- Salt: the page shows the new list (Adrestia, Basim, Eivor, Raven Eagle, Thorn present after "Show more"). Salt URL unchanged. Power and SALT differ from the old reading (6.5 / 49.6), so the page was re-scored.
- Salt bracket: the page reads "BRACKET 4 High-Power"; the WotC/Salt split was not read. Pillars are the whole numbers shown on the page.
- Salt "Show more" was clicked once to see the full card list.
- Problems: none blocking.

### Iter 3.5 - Toph
- Moxfield: 100 cards, commander Toph, the First Metalbender x1. Godo, Bandit Warlord and Ashaya present; Arbaaz Mir, Cycle of Renewal, Ragost, Stocking the Pantry and Wood Elves gone (the old-list cards that left).
- Basics merged by Moxfield under one printing per name: Forest (ACR) 109 x4 and 110 x6 show as "10 Forest (ACR) 109"; Plains 101 x3 and 102 x3 as "6 Plains (ACR) 101". Quantities are right; the second printing is not kept by Moxfield.
- Salt: the page shows the new list (Godo present, Arbaaz and Wood Elves absent), after "Show more". Power fell from 7.2 to 5.4 and SALT rose from 93.1 to 104.7: the page is the new analysis.
- Salt bracket label "High-Power" (4); WotC/Salt split not read.

### Iter 3.5 - Azula
- Moxfield: 100 cards, commander Fire Lord Azula x1. Ponder and Kolaghan's Command present; Helm of the Host, Godo, Hidden Footblade and Theater of Horrors gone.
- Basic merge: the Islands (ACR 103 x4, ACR 104 x2, TLA 283 x1) show as one row "7 Island (ACR) 103"; the Swamps (ACR 105 x3, ACR 106 x2) as "5 Swamp (ACR) 105"; Mountain (ACR) 108 x5 is one row. Quantities are right; the other printings are not kept by Moxfield.
- Salt: the page shows the new list (Ponder, Kolaghan's Command present, Helm and Godo absent). Power 6.9 to 7.1, SALT 79.7 to 71.9; new analysis.
- Salt bracket label "Clash" (3); the WotC/Salt split was not read.

### Iter 3.5 - Kilo
- Moxfield: 100 cards, commander Kilo, Apogee Mind x1. Golem Foundry and Glacial Fortress present; Zuko, Lithoform Engine, Strionic Resonator, Commander's Sphere and Contentious Plan gone. The basics (Island 303, Mountain 305, Plains 302) have one printing each, no merge.
- Salt: the page shows the new list (Golem Foundry present, Zuko absent). Power 3.7 to 4.0, SALT 55.9 to 52.4.
- Salt bracket label "Battlecruiser" (2); the WotC/Salt split was not read.

## Cross-deck notes
- Moxfield merges the basic lands of one name under one printing when a deck is saved with Bulk Edit (the cards are right; the printing differs from the file). Not fixed: a per-row "Split Printings" step would be needed on Moxfield; the list file keeps the exact printings.
- Salt "Show more" was clicked on each page to read the card list; the counts above come from the page text and the Moxfield deck endpoint.
- Salt does not show a scoring version on these pages, so the readings are not stamped.
- No deck was created, renamed, deleted, or made private; no sign-in, terms or CAPTCHA appeared.

## Toph trial: Stocking the Pantry for Liquimetal Coating

Browser task, 2026-12-27 (GMT-3). Moxfield Bulk Edit on "Iter 3.5 - Toph" (Main Deck text; commander kept), then Salt REFRESH on the same Salt link. The Moxfield list was checked by its deck endpoint (commander + 99 = 100; Stocking the Pantry and Liquimetal Coating presence). Salt pages read after "Show more" (full list).

| Reading | Trial: Stocking the Pantry in | Restored: Liquimetal Coating in |
|---|---|---|
| Power | 5.4 (Focused Casual) | 5.4 (Focused Casual) |
| Bracket (page) | 4 High-Power | 4 High-Power |
| SALT | 101.4 (Locksmith) | 104.7 (Locksmith) |
| Consistency | 319 /100 | 316 /100 |
| Efficiency | 268 /100 | 267 /100 |
| Interaction | 171 /140 | 171 /140 |
| Win conditions | 1639 /200 | 1938 /200 |
| Cards on Moxfield | 100 | 100 |

- Score drivers, identical on both lists: pushed up "Tournament-grade execution" (under Other boosts); pulled down "Diluted combo pile" (MAJOR) and "Too slow for its pieces" (MAJOR). Suggestions: one board wipe too thin; counterspell coverage light.
- Decision rule: power 5.4 is below 7.0, so the Liquimetal Coating list (decks/phase2/moxfield/toph-the-first-metalbender.txt) was put back with Bulk Edit and submitted to Salt again. The Salt page now shows Liquimetal Coating present and Stocking the Pantry absent; its readings match the 2026-12-27 table above.
- Final state: Moxfield "Iter 3.5 - Toph" holds the Liquimetal Coating list (100 cards). Stocking the Pantry was not kept on Moxfield.
- Moxfield merges basics of one name under one printing (Forest 109 x4 and 110 x6 shown as one row); the quantities are right.
- Salt shows no scoring version, so these readings are not stamped.

## Final readings after the last changes (2026-12-27, about 22:45 to 22:55)

These replace the first table. Same Moxfield and Salt links; each list was checked on Moxfield (100 cards) before the reading. Owner's floors: Azula 7.0, Toph 6.5, Ezio 6.0, Kilo 4.0.

| Deck | Change against the first table | Power | Bracket (page) | SALT | Consistency | Efficiency | Interaction | Win conditions |
|---|---|---|---|---|---|---|---|---|
| Toph | Godo, Helm of the Host, Justice Strike, Make a Stand out; Cycle of Renewal, Stocking the Pantry, Garruk's Uprising, Commander's Sphere in | 7.2 | 4 | 97.0 | 333 | 282 | 165 | 1744 |
| Ezio | Utter End, Mana Leak out; Godo, Helm of the Host in | 6.1 | 4 | 58.1 | 215 | 162 | 184 | 550 |
| Azula | Imprisoned in the Moon out; Faithless Looting in | 7.1 | 3 | 71.2 | 317 | 376 | 234 | 160 |
| Kilo | None | 4.0 | 2 | 52.4 | 233 | 144 | 107 | 106 |

Trials: Toph without the pair and with no other change, 7.2 (SALT 96.9, 316 / 282 / 171 / 1704): the pair was the cause of the 5.4. Ezio with the pair for Thorn of the Black Rose and Waterbender Ascension, 6.1 (SALT 58.6).

## Update of 2026-12-28 (three cards changed)

Both decks were edited on Moxfield with Bulk Edit (100 cards each, checked on the page) and read again on Commander Salt.

| Deck | Change | Power | Bracket | SALT | Consistency / Efficiency / Interaction / Win conditions |
|---|---|---|---|---|---|
| Iter 3.5 - Ezio | Origin of the Hidden Ones and Lion Vulture for Godo and Helm of the Host | 6.5 (before 6.1) | 4 | 50.5 | 211 / 163 / 190 / 428 |
| Iter 3.5 - Toph | Dal R'El, Augment Orphan for Liquimetal Coating | 7.2 (the same) | 4 | 93.6 | 340 / 285 / 165 / 1456 |
