# Owner decisions on the Phase 2 builds

Decisions the owner took on the builders' questions, plus the lead's resolution of the scarce copies, for the reviewers and
the next build round. Newest first.

## 2026-12-25 (iteration 3.5)

| Deck | Question | Decision |
|---|---|---|
| All | Iteration 3.5 | Full re-optimization of the same four decks (same commanders, Kilo included) from the whole collection, no purchases. The decks are open again; nothing is dismantled before he approves the changes (step 6). Brief: `docs/proposals/iteration-3.5-brief-20261225.md`. |
| All | The verdict rule | Every card left out of a deck needs a written justification, and why the cards that stayed are better, so that he never again corrects by hand what the optimizer should have done. Enforced by `scripts/check_verdicts.py`; the cards that always need a full comparison are in `decks/phase2/mandatory-verdicts.json`. |
| All | Target bracket | **Bracket 4** for the four decks. Wizards' update of 2026-12-14 bars every two-card combo in Bracket 3 (it hit Godo + Helm of the Host in Azula and Bumi + Ashaya in Toph) and gives Bracket 4 up to six Game Changers. |
| Toph | Mindslaver | He played it and did not like it: it turned the whole table against him. No problem if it stays out; it still gets a written verdict. |
| All | Scarce copies | "No me importa qué carta se quede en qué mazo": each one goes where it is used best, as long as the four decks end stronger than in iteration 3. Claude decides them; universal answers in Toph included. |
| All | Priority between decks (2026-12-26) | Ezio is the deck he most wants to rise; Azula is already powerful enough and Kilo is rarely played, so for those two equal to iteration 3 is enough. He also asked for a before and after simulation of Ezio, and for the reviews to run in parallel. |
| All | No deck weaker than today | None of the four decks may end weaker than it is today; if making one stronger weakens another, the change is not worth it. |
| All | Final lists of iteration 3.5 (2026-12-26) | APPROVED: the four lists of `decks/phase2/iter35/` go to Moxfield (public, "Iter 3.5 - <Deck>") and are measured on Commander Salt; the change sheet of 2026-12-26 is the guide to rebuild. |
| Azula | Entomb for Abrade (2026-12-26, after the approval) | Changed by Claude while comparing every version, under his standing order (Claude decides the cards, each deck must end as its best version ever): his second Entomb was free and lifts the wins by turn 8 from 30.6 to 33.0 % in the model (iteration 3: 26.0 %). Reported to him; Abrade is the way back if he prefers it. |
| Ezio | Adéwalé and Thorn of the Black Rose for Haytham Kenway and Haystack (2026-12-26, after the approval) | Changed by Claude while comparing every version, under the same order: 53.3 % of games won by turn 15 against 50.0 (iteration 3: 44.9). Reported to him. |
| All | Who decides the cards (2026-12-27) | "Tú debes tomar todas las decisiones": he gives the goal and questions the result; Claude decides every card, who gets each scarce copy included, as long as the four decks end as their strongest version. |
| All | Final lists of the optimality round (2026-12-27) | Decided by Claude under that order: `decks/phase2/<slug>.txt`, change sheet `decks/reports/change-sheet-2026-12-28.md`. They replace the lists approved on 2026-12-26. |
| Toph | Omnath, Locus of Rage in (2026-12-27) | Reopens his older "No: keep the curve" row below. Reopened by measurement: without Omnath the final deck loses 0.42 [0.23, 0.62] W. Reported to him. |
| All | Salt floors (2026-12-27, replace the earlier ones) | Azula 7.0, Toph 6.5, Ezio 6.0, Kilo 4.0. |
| Ezio | Godo + Helm of the Host leave (2026-12-28) | His rule: a combo piece stays only if it also helps alone. Alone each is about 0.8 W worse than a normal card; the pair is worth about 2.2 W more than the two cards that enter (Origin of the Hidden Ones, Lion Vulture), a price he accepts with the rule. Ezio stays about 10 W over iteration 3 and Salt rises from 6.1 to 6.5. In Azula the pair gives +0.96, two normal cards +1.80. |
| Toph | Dal R'El, Augment Orphan (bought 2026-12-28) enters for Liquimetal Coating | +1.17 W [1.08, 1.26], 12 of 12 pilots and every harder table. The Coating only pays with Bumi and is 0.5 to 0.65 W worse than a normal card without him; his combo rule wins over the 28 % of real decks and the expert who defend it. Salt 7.2, the same. |
| Toph, Azula, Ezio | Lwaxana Troi, Charming Guest (bought 2026-12-28) stays out | Toph -0.4 to -2.0; Ezio +0.05 at best; Azula +0.55 only in the seat of Haunted Cloak, which the expert defends for its haste (+0.49 in Aether Gale, under the mark; 75,000 games each, every combat spell copied twice, not only Unleash Fury). First reserve of Azula. |
| Ezio, Toph, Azula | Godo + Helm of the Host move from Azula to Ezio (2026-12-27) | Reopens the older row below. First they went to Toph (+1.80 W there), but Commander Salt fell from 7.2 to 5.4, under his floor; the trial without the pair gave 7.2 back. In Ezio they add 3.33 W (3.14 against the hardest table) in the seats of Utter End and Mana Leak, and Salt reads 6.1, over his floor of 6.0. |
| Toph | Garruk's Uprising and Commander's Sphere for Make a Stand and Justice Strike (2026-12-27) | A rule of Claude ("never fewer answers than today", with no number behind it) kept two cards that no check defended. The change adds 1.96 W, 1.09 with harder threats and faster opponents together, 12 of 12 pilots; 9 removal cards stay. |
| Azula | Faithless Looting for Imprisoned in the Moon (2026-12-27) | Same cause. +0.97 W; +0.31 without counting the Narset's Reversal loops, +0.96 with harder threats. |
| Ezio, Toph | Deflecting Swat stays in Ezio (2026-12-28) | One copy, two decks. Toph gains 0.62 W in its best nonland seat that nobody defends; Ezio loses 0.44 to 0.50 W to keep its 3 protection cards. The net gain is under the +0.50 mark. Second copy noted in `next-purchase.md` section 6. |
| All | Dashboard (2026-12-27, 22:26) | "No actualices el dashboard hasta que me digas los puntajes finales". Scores given the same night. |
| Ezio | Etrata, the Silencer and Lion Vulture (2026-12-26) | He found it very odd that Etrata would leave and Lion Vulture come in, and asked for the reasons. Tested head to head: Etrata stays, the Vulture stays out (`decks/reports/versions-iter35-20261226.md`). |
| All | Loans from the Standard decks | Stay closed until iteration 4 (the one with purchases): the card budget is spent, iteration 3.5 uses only the scanned collection. |
| All | Parallel runs | For iteration 3.5 he allows Ezio and Toph in parallel, and Kilo after them, so that nothing is cut by the 5 h limit. |
| Ezio, Azula | Cover of Darkness | The only copy goes to Ezio first: Azula does not need to connect, Ezio does. |
| All | Models | Opus 5.6 and Sonnet 5.6; no 5.5 except Haiku, which has no 5.6 yet. Sonnet 5.6 high only classifies the pools. |
| All | Collection | 14 Assassin's Creed cards in Spanish from two gift boosters (export `ManaBox_Collection_2026-12-25_gift.csv`). The foil Arbaaz Mir replaces the copy Toph had borrowed from his Standard deck. |

## 2026-11-14 (purchase received, collection frozen)

| Deck | Question | Decision |
|---|---|---|
| All | Purchase of 2026-11-09 | All 45 cards arrived and were scanned (export `data/collection/ManaBox_Collection_2026-11-13_purchase.csv`, 1,706 rows' copies, 0 removed against 2026-11-01). Two came in another language and are kept, not exchanged. |
| All | Collection | FROZEN as scanned on 2026-11-13: no more purchases, no exchanges. `decks/phase2.json` `collection_frozen`. |
| All | Built decks | Built exactly as the lists of 2026-11-09 (`decks/phase2/<slug>.txt`, the pull list of that day, now in version control, and the purchase order), except Kilo. `decks/phase2.json` `pinned` keeps the physical copies; `scripts/assign_copies.py` writes `decks/reports/pull-list-2026-11-14.md`. |
| Kilo | Talisman of Conviction | Arrived in English; Kilo plays Spanish only, so it was left out and Kilo plays 99 cards until the next optimization. The English copy is free in the collection. |
| Azula | Spell Pierce | Ordered in Spanish, arrived in English (SOA 23); Azula is bilingual and plays it. Swords to Plowshares for Ezio arrived in Spanish (BLC 109), as the owner ordered it. |
| Ezio | Loans | Every loan replacement arrived, so the lent copies went back to the Standard decks; only the proxy Ezio commander remains, and it stays a proxy. Loan candidates are closed (`loan_candidates.closed`). |
| All | Next phase | A new optimization of the four decks from the collection only, without purchases, run when the owner asks: for each deck, which cards leave it and which come in from the collection. Moxfield, Commander Salt and the dashboard Artifact are NOT updated until then. |
| All | Model for deck optimization | Fable 5.2 is allowed ONLY with his explicit OK in chat ("autorizo fable [effort]", recorded for 24 hours by the hooks). First use: Azula's collection-only optimization at Fable 5.2 high, builder, independent reviewer and one fix round, in series. The goal is the strongest deck, never a fair comparison: no handicap on the model. |
| All | Copies from other decks | Free copies first; a copy held by a deck not yet re-optimized may be claimed with a written reason and what that deck loses; copies of decks already optimized in the step are not available. |
| All | Multiple copies | The whole collection: a card with spare copies stays an option for every deck optimized later; strong staples go into every deck that can play them (309 non-basic cards with 2+ copies). |
| All | Card review | `decks/phase2/owner-card-review-20261114.md`: every card he flagged gets a written verdict in each optimization (Torrential Gearhulk and Frostcliff Siege first). Brief: `docs/proposals/collection-optimization-brief-20261114.md`. |
| All | Scarce copies (2026-11-14, later) | A card stays in the deck where it adds the most value; a later deck may contest a copy of an optimized deck with a written comparison; the lead decides and the loser takes its fallback (replaces "copies of optimized decks are not available"). |
| Azula | Return the Favor (2026-11-14) | Keep it unless IRREFUTABLY outside Bracket 3. Spellbook 11-5940 (with Narset's Reversal) only makes infinite magecraft triggers and needs a third card: reviewed, floor 3 (`data/bracket-reviewed.json`). |
| All | Models (2026-11-14, after Azula's build: Fable 41 % of its weekly bar, 21 % of the weekly bar, about one 5 h window) | Fable 5.2 high only BUILDS the decks; the reviews (Opus 5.5 high) and the fix rounds (the main session) run on Opus. |
| All | Iteration names (2026-11-14) | Iteration 1 = the first purchase; iteration 2 = the decks bought on 2026-11-09; iteration 3 = this collection-only optimization (Fable builds). |
| All | Fable authorization (2026-11-15) | No expiry: once recorded, Fable may be used at the authorized effort, but ONLY on the owner's explicit OK for each launch; without it, Claude asks. Never a launch on a guess. |
| All | Opus max (2026-11-21) | Fable is no longer available. Opus 5.5 at max is allowed only with the owner's phrase "autorizo opus max", one launch per phrase (hook-enforced one-shot authorization, 30 minutes). |
| Azula, Toph | Salt floors (2026-11-15) | Lowered from 7.0 to 6.5 for both (`decks/phase2.json` `salt_floors`). Ezio stays 6.5, Kilo 4.5. Salt stays secondary: what is really more powerful decides. |
| Ezio | Magister Sphinx for Eivor (2026-11-15) | Accepted after the Salt diagnosis: Iter 3 read 4.6 without the Ezio + Sphinx line, 6.5 with it, real power near equal. Ezio stays frozen with this one change. |
| Kilo | Exception to the 4.5 floor (2026-11-15) | Accepted as built (Iter 3, Salt 3.7). Salt does not track this deck: the precon with Kilo reads 3.8 against a real-power gap of about 1.5 points; the remaining complaints (no finisher, no tutors) are the Spanish collection's ceiling. |
| Azula | Kolaghan's Command and Chromatic Lantern (2026-11-15) | Accepted: Kolaghan's Command for Failed Fording, Chromatic Lantern for Octopus Form (free English copies left in no deck by the serial order). Azula stays frozen with these two changes. |
| Azula | Iteration 3 fix round (2026-11-21, Opus 5.5 max) | Kolaghan's Command and Chromatic Lantern kept; Octopus Form back for Spell Pierce (not for a land: 36 is the deck's land floor); Bitter Triumph for Go for the Throat; Theater of Horrors (ES) for Abrade. Free copies only; Ezio, Toph and Kilo untouched. |
| Azula, Toph, Ezio | Frozen (2026-11-15) | The owner rebuilt the three decks with the iteration-3 changes; they are FROZEN. Kilo may NOT take any copy from them, even where it adds more in Kilo: Swan Song stays in Azula, Kilo keeps Titan Forge. |

## 2026-11-07

| Deck | Question | Decision |
|---|---|---|
| Kilo, Ezio | Command Tower (no Spanish copy in stock) | Buy an English copy for Ezio (bilingual) and move Ezio's Spanish copy to Kilo. |
| All | Cards "in stock" | Besides the deck purchases, buy cheap copies of cards several decks want (multi-deck staples), to keep in the collection, as he did with Evolving Wilds, Terramorphic Expanse and Path of Ancestry. Claude recommends the list. |
| All | Full-art basic lands | Keep at least 10 FREE full-art basics of each color (not in any deck) after the four decks take theirs; buy the difference. Preference, not a requirement: Edge of Eternities (EOE) full-art basics; otherwise all the bought basics from one same set. |
| All | Reino Eldrazi | Added as store 10 (Shopify, readable by script). |
| All | Stores | Game of Magic Singles + PayToWin + Tienda La Comarca (option A+B of the store panorama). |
| Ezio | Real commander | Wait for the normal printing to be restocked (PayToWin had only the borderless at 28,800 on 2026-11-07). |
| Kilo | Purchases inside the 5,000 cap | Volt Charge 400, Prophetic Prism 400, Talisman of Conviction 1,500 (verify Spanish), Relic of Legends 2,600 (Tienda La Comarca) = 4,900; Command Tower goes to the separate stock section and to Kilo. |
| All | Over-budget buys (standing rule) | For every deck and every budget, always show the price and the expected gain of the strong buys that do NOT fit the cap (Game Changers, tutors such as Eladamri's Call): the owner may extend a cap when the gain is high. |
| All | Salt floors (replace the earlier ones) | Azula 7.0, Toph 6.5, Ezio 6.0, Kilo 4.5. Salt is secondary: it may drop when the fixes remove what keeps a deck from winning. Standard: consistent, robust and as powerful as possible, as the greatest Commander champion of all time would build it with the same budgets and goals. |
| Ezio | Salt floor | 6.5 (like Toph), after the step-6 score of 6.6. |
| Kilo | Cap extended | Up to 7,000 so Kilo buys BOTH Generous Gift (PayToWin 2,100) and Relic of Legends (La Comarca 2,600) with Volt Charge, Prophetic Prism and Talisman of Conviction. |
| All | Searches for over-cap cards | By script only (no model tokens). |
| Kilo | Salt floor | 4.0 (owner, 2026-11-08), after the step-6 score of 3.8. |
| Kilo | Missing combo pieces | Search Meticulous Excavation and Voltaic Construct (Spanish) on scry.cl; a third or fourth store only if it adds much value (prefer at most 3 stores); otherwise wait for a restock and accept Kilo at 3.8 for now. |
| Toph | Over-cap Game Changers | Worldly Tutor 32,400 and Natural Order 20,990: too expensive, dropped. |
| All | Stores (2026-11-08) | Rivendel El Concilio replaces Tienda La Comarca: Game of Magic Singles + PayToWin + Rivendel El Concilio. |
| All | Arcane Denial | Not expensive: extend a cap for it if it adds power. |
| All | Arcane Denial (2026-11-08) | Out: it is in none of the three stores of the iteration, and no 4th store. |
| All | Over-cap buys (2026-11-08) | Pre-approved: every over-cap proposal under about 3,000 CLP in the iteration's stores (Swords to Plowshares for Kilo, Talisman of Creativity, Rogue's Passage and Battlefield Forge named). Do not ask again. |
| Kilo, Ezio | Swords to Plowshares (2026-11-08) | Ezio (bilingual) takes a bought English copy; Ezio's Spanish copy (FRC 37) goes to Kilo. |
| All | Standard decks' replacements (2026-11-08) | Any printing, version or language is fine (they could even be proxies); never ask about them. Bayek and Layla Showcase and a Spanish Achilles are fine. |
| All | Salt floors raised (2026-11-08) | Azula 7.0, Toph 7.0, Ezio 6.5 (7.0 wished, power and consistency first), Kilo 4.5. Floors must be met but stay secondary: a deck below its floor may stay as built if Claude argues it is as powerful as possible and Salt underrates it; the owner grants the exception. |
| All | Final rebuild (2026-11-08) | The LAST iteration before buying: rebuild the four decks from scratch as the greatest Commander champion would, with all the project's knowledge and the internet; priority Ezio, Azula, Toph, then Kilo. Brief: docs/proposals/final-rebuild-brief-20261108.md. |
| All | Card condition (2026-11-08) | Anything better than Damaged is fine (NM, LP, MP, HP). Ramses and Diabolic Tutor: buy the variant under 3,000 in any such condition. |
| All | Budget (2026-11-08, corrected) | UNCHANGED: 10,000 shared by Ezio, Azula and Toph; Kilo 20,000 all-in at most; extensions only when the power is worth it, only cards under 3,000 and only in the three stores. HARD CAP: the whole purchase (4 decks, loan replacements, variants, stock cards, basics, tokens, shipping) at most 100,000 CLP; aim well below. Claude had misread "un gran presupuesto" as no cap; the owner corrected it. |
| Kilo | Budget (2026-11-08) | At most 20,000 CLP all-in (cards, loans, tokens, extras), first said 10,000 and raised to 20,000 the same day so Kilo does not lose what it had. |
| All | Budgets | The 10,000 CLP are ONLY for deck upgrades. Everything else (loan replacements, the real Ezio, full-art basics, stock cards, tokens, Swiftfoot Boots extra) is separate, priced line by line, and the owner evaluates each line. |

## 2026-11-02 (fourth round)

| Deck | Question | Decision |
|---|---|---|
| Ezio | Hidden Footblade from the Standard decks | Loan accepted (to evaluate: no stock at Game of Magic Singles, replacement waits). Azula keeps the free copy. |
| Kilo | Salt floor | At least the Salt power of the Counter Intelligence precon + 0.1, besides consistency. |
| Azula | Salt floor | 7.5 or more is fine for any deck; Azula may drop from 8.4. |
| All | Second store | Look for ONE second store that has Hidden Footblade and Overpowering Attack (out of stock at Game of Magic Singles); if found, also buy there the wanted cards Game of Magic Singles lacks (Freed from the Real, Relic of Legends in Spanish); else move the unused budget to the other decks. |
| All | Usage | The weekly limit is at 86 %: Claude announces every launch, with its cost, before doing it. |

## 2026-11-02 (third round)

| Deck | Question | Decision |
|---|---|---|
| All | Combos | Standing answer: every combo, infinite ones included, that does not break the Bracket 3 rules is accepted, and a loop may be announced as a shortcut. Builders and reviewers do not ask again. |
| Kilo | Swiftfoot Boots over the 5,000 CLP cap | Buy it if the price is reasonable, as an extra outside the cap, rather than Pemmin's Aura. |
| All | Purchase envelope | 5,000 CLP for Kilo, 5,000 CLP for Toph, Azula and Ezio together, plus the replacements of the loans in stock (restock rule) and the Swiftfoot Boots extra; everything at Game of Magic Singles. |

## 2026-11-02 (second round)

| Deck | Question | Decision |
|---|---|---|
| All | Commander Salt | Two objectives, NOT 50-50: consistency and strategy first, Salt power second. Builders keep Salt in mind so that an excellent consistent list does not drop significantly on Salt (that would force a new build round); the builders' replacement lists are the first source of Salt-raising swaps that keep the gate passing. Buying cards should help both. |
| All | Purchases | Every purchase of this iteration, for all four decks, comes from ONE store: Game of Magic Singles. |
| Ezio | Loans to evaluate | All accepted: Cover of Darkness, Unstoppable Slasher, Achilles Davenport. Declared in decks/phase2.json `borrowed` and restock.md. (Correction 2026-11-07: the cards each loan would replace were the builder's proposals, never the owner's; the owner leaves every card choice to the builders, free, within the Bracket 3 rules.) |
| Ezio | Coastal Piracy | It drew "a lot" for him in Ezio games: a proven role-player for Ezio. |
| Ezio | Propaganda + Ghostly Prison | Both stay (he likes attack taxes). |
| Azula | Overpowering Attack | Loan accepted (no store stock: the replacement waits for a restock). |
| Azula | Lion Vulture or Coastal Piracy | He played Lion Vulture with Azula: it draws, but he felt it slow (he met its condition 2 or 3 times). Coastal Piracy was never tried with Azula. Builder decides with this signal. |
| Azula | Chump blocks | One of his three opponents blocks, one always lets the damage through, one is in between; it depends on whether they think he can pump the attack. He usually attacks at a disadvantage "praying" they do not block: sometimes he has the pump and survives, sometimes not. The deck needs ways to make blocks bad for them (combat tricks, protection, evasion), not only more attackers. |
| Toph | Hardened Scales | Out. |
| Toph | Seismic Tutelage target rule | Confirmed (never on an earthbent land that returns). |
| Toph | Earth Kingdom General out, Sandbenders' Storm in | Yes. |
| Toph | Omnath or Titania, Nature's Force at the top | No: keep the curve. |
| Toph | Lands | 38. |
| Kilo | Soul-Guide Lantern | Buy a cheap one so both Kilo and Azula have a graveyard answer. |
| Kilo | Freed from the Real (late three-card line with Kilo and a tap outlet) | Buy it now if the cost is reasonable. |

### Scarce copies, resolved by the lead (rule: the copy goes where it adds most; the other deck replaces it, buys it, or borrows it)

| Card (copies) | Goes to | Why | The other deck |
|---|---|---|---|
| Swan Song (1, Spanish) | Kilo | One of only four commander-protection pieces in a Spanish-only pool; Azula and Ezio have English alternatives | Azula and Ezio replace it (a purchase is possible) |
| Insight Engine (1, Spanish) | Kilo | A counters engine at the core of Kilo's plan | Azula replaces it with other draw |
| Thirst for Knowledge (1, Spanish) | Kilo | An artifact-deck draw spell; Kilo's pool has few draw spells | Azula replaces it |
| Soul-Guide Lantern (2: one in Toph, one Spanish) | Toph and Kilo | Kilo's only graveyard answer | Azula gets the one the owner buys |
| Pull from Tomorrow (1, Spanish) | Azula | Azula needs the most draw; Kilo has enough | Kilo replaces it |
| Swords to Plowshares (1, Spanish) | Ezio | Kilo agreed | Kilo replaces it |
| Battlefield Forge (1, Spanish) | Toph | Toph's only red-white painland; Kilo has 38 other Spanish lands | Kilo replaces it |
| Commander's Sphere, Spire of Industry, Glacial Fortress, Mystic Monastery, Radiant Summit (1 Spanish each) | Kilo | Kilo can only use Spanish copies; Ezio's five-color pool has many English lands and rocks | Ezio replaces them |
| Hidden Footblade (1 free) | Azula | Azula is a 4-mana attack-only engine with few haste sources; Ezio costs 2 and has five other haste sources | Ezio replaces it |
| Command Tower (3, all used by Toph, Azula and Ezio) | Toph, Azula, Ezio | Already assigned | Kilo buys one (about 570 CLP) |

## 2026-11-02 (first round)

| Deck | Question | Decision |
|---|---|---|
| All | Commander Salt | Not only a tie-break: the second objective after consistency. Every list that passes the gate and the review goes to Moxfield (exact printings) and Salt. |
| Toph | Bumi, Unleashed + Ashaya (late infinite combats and mana, classed late by the bracket check) | Accepted: both stay. |
| Azula | Godo + Helm of the Host (late infinite combats) back in, instead of Brainstorm | Accepted, provided the bracket check keeps it late (Godo fetches the Helm, so verify it is not an early two-card line). |
| Ezio | Layla Hassan and Bayek of Siwa as automatic loans | Declared in decks/phase2.json `borrowed` and in restock.md. |
| Kilo (Spanish deck) | Commander and budget | Kilo, Apogee Mind (Claude's recommendation, delegated by the owner); up to 5,000 CLP of the 10,000. |
