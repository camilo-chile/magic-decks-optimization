# Power measurement (v1.1)

Status: v1.1, 2026-12-25 (v1.0: 2026-10-13). Replaces the project's own `X.Y` scale, the Layer B judge panel and
the speed-risk flag (the earlier v0.8.2 text was removed on 2026-10-18; it is in the git history). Rules
snapshot: the [Wizards update of 2026-12-14](https://magic.wizards.com/en/news/announcements/commander-brackets-beta-update-december-14-2026)
(Brackets still "beta"), read on 2026-12-25. Source reports (the first one describes the older 2026-02-09 rules):
[commander-brackets-rules-snapshot](research/commander-brackets-rules-snapshot.md) and
[commandersalt-adoption](proposals/commandersalt-adoption.md).

## What measures a deck
| Question | Measured by | Where |
|---|---|---|
| Does the list break an official condition of its target bracket? | **Layer A** (offline, ours): legality, 100 cards, singleton, color identity, Game Changers, mass land denial, extra turns, two-card infinite combos | `scripts/layer_a.py` |
| How strong is it? | **Commander Salt power**, 1 to 10, and its decimal bracket | commandersalt.com, read by hand |
| How good are its parts? | Commander Salt pillars (consistency, efficiency, interaction, win conditions), synergy, combos, mana base, salt, upgrade suggestions | commandersalt.com |

### Commander Salt power bands (from the site's `/powerlevels`)
| Band | Power |
|---|---|
| Casual | 1 - 4.99 |
| Upgraded casual | 5 - 6.49 |
| Mid power | 6.5 - 7.59 |
| High power | 7.6 - 8.99 |
| Fringe cEDH and cEDH | 9 and above |

Target power: **7.0** (owner decision 2026-10-19). Earlier reference deck: the owner's friend's Krenko, Mob Boss deck, power 6.1, bracket 3*, salt
78.3. Community averages (as of 2026-10-13; the counts grow daily): Alexios 5.4 (1,553 decks), Toph 6.8
(4,001), Azula 7.8 (5,298). Highest power seen on deck pages that pass Layer A at Bracket 3
(2026-10-14): Alexios 7.5, Toph 7.4, Azula 7.4.

## Rules of use
- Commander Salt has no documented API, MCP or terms page. It is used by hand in the browser, one
  deck at a time, with the owner's authorization (2026-10-13). No scripting, no bulk requests.
- A deck enters by a link to a deck hosted on Moxfield, Archidekt, ManaBox, Scryfall or another
  listed site; plain text is not accepted.
- Every score is stamped with the site's scoring version (changelog, latest 2026.4195 of
  2026-09-29) and the date. Scores can move with new releases: compare only inside one version.
- Scores are transcribed to `decks/reports/<commander-slug>-<UTC date>.md` (power, bracket, salt,
  pillars, flagged anti-patterns, suggestions, version).

## Limits
- **Power first (user decision, 2026-10-12).** The decks are for casual games with friends and
  the goal is the strongest, most consistent list the chosen budget buys. The only limits are
  Wizards' official conditions of each deck's **target bracket** and Commander legality. A rule
  that is only this project's own, and that lowers power, is not allowed. All the decks target
  Bracket 4 since 2026-12-25 (`DEFAULT_TARGET` in `scripts/layer_a.py`; `TARGET_BRACKET` supports another target per deck).
- Intent cannot be computed. Layer A only produces a minimum bracket (floor) plus flags. Bracket 5
  is only ever declared by the user.
- Every price is in CLP from the 7 specialist stores in `data/stores.md`; never marketplaces or
  private sellers; no currency conversion. A card's cost is `unknown` before the catalogs are
  read, never an estimate.

## Layer A: deterministic gate (floor and flags)
Rules snapshot (as of 2026-12-14, beta; expectations "unless players agree otherwise"):

| Bracket | Game Changers | Mass land denial | Extra turns | Two-card infinite combos | Tutors |
|---|---|---|---|---|---|
| 1 | 0 | none | no intent to take several (one card at most) | none | no limit |
| 2 Battlecruiser | 0 | none | no intent to take several (one card at most) | none | no limit |
| 3 Clash | up to 3, no permanent fast mana | none | no intent to take several (one card at most) | none, late ones included | no limit |
| 4 High-Power | up to 6, at most 3 permanent fast mana | none | allowed | allowed | no limit |
| 5 Unlimited | unlimited | allowed | allowed | allowed | no limit |

Permanent fast mana: Ancient Tomb, Chrome Mox, Gaea's Cradle, Gemstone Caverns, Grim Monolith, Lion's Eye Diamond, Mana Vault,
Mishra's Workshop, Mox Amber, Mox Diamond, Mox Opal, Serra's Sanctum. The list holds 59 Game Changers. Added on 2026-12-14:
Demonic Consultation, Displacer Kitten, Entomb, Gemstone Caverns, Griselbrand, Mana Drain, Mox Amber, Mox Opal, Sylvan
Primordial, Tainted Pact. Removed: Biorhythm, Coalition Victory, Consecrated Sphinx, Panoptic Mirror.

Tutors lost their restriction on 2025-10-21; Wizards relies on the Game Changers list to catch the
most efficient ones.

**Spellbook data source.** Combos are matched **locally** against Commander Spellbook's published
bulk file (`variants.json.gz`, fetched by `scripts/collect_spellbook_bulk.py`; its API
documentation asks clients not to export the dataset through the API). The bulk file has
`bracketTag`, produced features, `manaNeeded` / `manaValueNeeded` and the card list. Variants with
template requirements ("any creature with persist") cannot be resolved offline and are listed for
review. Spellbook's own tag is a cross-check. Combos Spellbook does not list are covered by the
curated hazard list `data/hazards.json`, built from the Phase 3 reports. A hazard marked `combo`
follows the same rule as a Spellbook combo: floor 4 only for two pieces (the commander counts when
the hazard says so) assembled for 6 mana or less (sum of the pieces' mana values, cheapest member
of each group); 7-8 is floor 3 with a note to check by hand; 9 or more, or three or more pieces,
is floor 3.

Provenance: **official** = Wizards defines it and it is enumerable; **curated** = needs a list
maintained by someone else; **heuristic** = a proxy; **policy** = a choice of this project;
**control** = an integrity check of the pipeline itself.

| Rule | Method | Provenance | Floor / flag |
|---|---|---|---|
| Legality, 100 cards, singleton, color identity | Scryfall data | official | invalid -> reject |
| Game Changers (the commander counts) | Scryfall `game_changer` | official | 0 -> no constraint; 1-3 -> floor 3; 4+ -> floor 4 |
| Mass land denial | Spellbook feature, Wizards' definition ("four or more lands per player"), curated names | curated | any card or combo -> floor 4 |
| Lock, skipped turns, control of opponents | Spellbook features | curated | review note only (Wizards' text names none of them) |
| Extra turns, per card | Scryfall oracle text | curated | 1 card -> floor 2 |
| Extra turns, count | count of flagged cards; a card multiplied by the commander (Azula) counts as 1 with a review note (user decision, 2026-10-12) | curated | Wizards: "low quantities, not chained or looped". Read as at most 3 cards (the 4th -> floor 4; 2 and 3 are a note); any chain or infinite-turn combo -> floor 4 |
| Two-card infinite combos | Spellbook variants of 2 cards or fewer (the commander counts as a card) whose features are infinite or win the game; "early" = mana to assemble, the larger of `manaValueNeeded` and the cards' own mana values (`manaValueNeeded` is the mana beyond the pieces: median ratio 0.0 over 108,039 variants) | heuristic | Early (6 or less) -> floor 4. 7 or 8 -> floor 3 plus a note. 9 or more -> floor 3. Finite combos and combos of 3 or more cards set no floor |
| Commander effects | Spellbook combos that contain the commander; commander text that multiplies a flagged card | policy | follows the rows above; extra-combat cards are a note, not a count |
| Name resolution | canonicalize every card to a Scryfall oracle ID | control | recognized cards must equal 100, or stop |

Descriptive statistics (tutor count, average mana value) are reported and never decide a floor.

## Goal and acceptance
Nothing is bought until the user picks a budget from the **budget curve**.
- For each budget point (100,000 to 300,000 CLP in steps of 50,000) the 3 decks are built together
  to reach the highest Commander Salt power they can: the optimizer maximizes the sum of the three
  powers (owner decision 2026-10-19: the earlier parity rule, within 0.2 power points, is dropped). Every deck reaches 7.0 whenever the budget allows (owner decision 2026-10-19: the yardstick is 7.0, no longer the friend's 6.1).
- The curve plots budget against each deck's power, with the Layer A result and the site's
  suggestions per point.
- A list is eligible only with: Layer A floor at or below its target bracket and no rejection; a
  Commander Salt score of the frozen list (version-stamped); verified stock; and the Phase 11
  freshness check of the rules.
- Candidates (Phase 4): real public lists from the commander's Commander Salt page, each read on
  its own deck page (never from a leaderboard row, which can be stale), gated by Layer A.
- Repeatability (Phase 5): the same list scored again on a later day; done 2026-10-14 for Toph
  (identical).

## Data sources
| Need | Source |
|---|---|
| Card data, Game Changers | Scryfall oracle-cards bulk file (2 requests/s on live search) |
| Combos | Commander Spellbook bulk file, matched locally |
| Power, bracket, salt, synergy, upgrades, community averages | Commander Salt, by hand |
| Prices and stock | The 7 Chilean stores, read in Phases 7 and 9 |

Use JSON APIs and bulk files, not HTML pages, except Commander Salt (no API exists).

## Changelog
- v1.1 (2026-12-25): rules of 2026-12-14; the decks target Bracket 4 (owner); a two-card combo is floor 4 at any speed, mass land
  denial is floor 5.
- v1.0 (2026-10-13): owner decision: Commander Salt's power and bracket replace the `X.Y` scale,
  Layer B and the speed flag. Layer A stays. Old text archived.
- v0.8.x (2026-10-12): power first; official conditions only; target bracket per deck; the "early"
  two-card test counts the cards' own mana values (F-13 closed with data).
- Earlier versions: see the archive.
