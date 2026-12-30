"""The table of the four simulators: every seat shows the real mana value of its creatures and nobody guesses it (run with:
python tests/test_table_seats.py). Found 2026-12-29: it was guessed from power and toughness, so an X wipe killed the wrong ones."""
from pathlib import Path

TABLE = Path(__file__).resolve().parent.parent / "data" / "model" / "simulators" / "table"


def test_every_seat_shows_the_real_mana_value():
    for deck in ("ezio", "toph", "azula", "kilo"):
        text = (TABLE / f"seat_{deck}.cpp").read_text(encoding="utf-8")
        assert "b.mv=b.tok?0:" in text, deck
        assert "(b.p+b.t" not in text, deck


if __name__ == "__main__":
    test_every_seat_shows_the_real_mana_value()
    print("1 tests passed")
