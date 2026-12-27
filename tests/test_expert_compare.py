"""Offline test of scripts/expert_compare.py: python tests/test_expert_compare.py"""
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "scripts"))
import expert_compare as ec


def test_compare():
    pool = {c: (c.upper(), "free") for c in "abcdef"}
    r = ec.compare(pool, {"a": "A", "b": "B"}, {"a": "out", "b": "close", "c": "in", "d": "out", "e": "out"}, {"d": (40, 1, "D")})
    assert r["missing"] == ["F"] and [x[0] for x in r["today_out"]] == ["A"] and [x[0] for x in r["today_close"]] == ["B"]
    assert [x[0] for x in r["in_not_today"]] == ["C"] and r["candidates"] == ["C", "D"], r


def test_a_reason_that_leans_on_another_card_is_not_accepted():
    cards = {"Horizon Stone": ("out", "Electro keeps the same red mana for three."), "Electro, Assaulting Battery": ("in", "Horizon Stone is slower."), "Vapor": ("out", "No job here.")}
    assert ec.leaning(cards) == {"Horizon Stone"}
    assert ec.compare({"v": ("V", "free")}, {}, {"v": "out"}, {}, {"v"})["candidates"] == ["V"]


def test_serious_cards_of_the_build_are_candidates():
    assert ec.serious_out({"out": {"Moraug": {"class": "serious"}, "Twig": {"class": "no"}}}) == {ec.ea.front("Moraug")}


if __name__ == "__main__":
    test_serious_cards_of_the_build_are_candidates(); test_compare(); test_a_reason_that_leans_on_another_card_is_not_accepted(); print("ok")
