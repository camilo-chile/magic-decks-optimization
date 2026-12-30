"""The tournament of the four final decks: plays the games, checks them and writes data/model/dashboard/tournament.json.

python run.py            240,000 games and three control runs (about 1 minute at 10 threads); progress with ETA on the console and in work/run.log
Every one of the 24 seat orders is played the same number of times."""
import csv, json, math, os, subprocess, sys, time
from collections import Counter
from pathlib import Path

H = Path(__file__).resolve().parent; R = H.parents[3]
N = ["ezio", "toph", "azula", "kilo"]; TH = os.environ.get("THR", "10")
GAMES, CONTROL = 240000, 48000
LOG = open(H / "work/run.log", "a", encoding="utf-8")


def say(*a):
    line = time.strftime("%H:%M:%S ") + " ".join(map(str, a)); print(line, flush=True); LOG.write(line + "\n"); LOG.flush()


def play(name, n, seed, *opt):
    out = H / "work" / f"{name}.tsv"
    p = subprocess.Popen([str(H / "table.exe"), str(H.parent), str(n), str(seed), TH, str(out), *map(str, opt)], stdout=subprocess.PIPE, text=True)
    for l in p.stdout: say(name, l.strip())
    assert p.wait() == 0, name
    rows = [[float(x) for x in r] for r in list(csv.reader(open(out, encoding="utf-8"), delimiter="\t"))[1:]]
    assert len(rows) == n, (name, len(rows))
    return rows


C = lambda k, j: 4 + 13 * k + j  # columns of a deck: 0 seat, 1 place, 2 out turn, 3 killer, 4 cause, 5-8 damage to each, 9 combat, 10 creatures removed, 11 monarch turns, 12 most bodies
pct = lambda a, b: round(100 * a / b, 1) if b else 0


def wins(rows):
    n = len(rows); c = Counter(int(r[1]) for r in rows)
    return {d: {"pct": pct(c[k], n), "ci": round(258 * math.sqrt(c[k] / n * (1 - c[k] / n) / n), 2)} for k, d in enumerate(N)} | {"none": pct(c[-1], n)}


def report(rows):
    n = len(rows); D = {}
    for k, d in enumerate(N):
        W = [r for r in rows if r[1] == k]; g = lambda j: sum(r[C(k, j)] for r in rows)
        kills = [r for r in rows for v in range(4) if r[C(v, 3)] == k]
        cause = Counter(int(r[C(v, 4)]) for r in rows for v in range(4) if r[C(v, 3)] == k)
        lastc = Counter(max(((r[C(v, 1)], int(r[C(v, 4)])) for v in range(4) if v != k and r[C(v, 1)] == 2), default=(0, 0))[1] for r in W)
        turn = Counter(int(r[2]) for r in W); dt = sum(sum(r[C(k, 5 + v)] for v in range(4)) for r in rows)
        D[d] = dict(win=pct(len(W), n), turn=round(sum(r[2] for r in W) / max(1, len(W)), 1), turns={t: pct(turn[t], n) for t in range(3, 21)},
                    fast=pct(sum(r[2] <= 7 for r in W), len(W)), life=round(sum(r[3] for r in W) / max(1, len(W)), 1),
                    seat=[pct(sum(r[C(k, 0)] == s for r in W), sum(r[C(k, 0)] == s for r in rows)) for s in range(4)],
                    place=[pct(sum(r[C(k, 1)] == p for r in rows), n) for p in (1, 2, 3, 4)],
                    kills=round(len(kills) / n, 2), cause=[pct(cause[c], len(kills)) for c in (1, 2, 3)], finish=[pct(lastc[c], len(W)) for c in (1, 2, 3)],
                    victims={N[v]: pct(sum(r[C(v, 3)] == k for r in rows), n) for v in range(4) if v != k},
                    self_out=pct(sum(r[C(k, 4)] == 4 for r in rows), n), damage=round(dt / n, 1), combat=pct(g(9), dt),
                    target={N[v]: pct(g(5 + v), dt) for v in range(4) if v != k}, removed=round(g(10) / n, 1), monarch=round(g(11) / n, 2), bodies=round(g(12) / n, 1),
                    outlasts={N[v]: pct(sum((r[C(k, 1)] or 9) < (r[C(v, 1)] or 9) for r in rows), sum(r[C(k, 1)] > 0 and r[C(v, 1)] > 0 for r in rows)) for v in range(4) if v != k})
    L = sorted(r[2] for r in rows)
    return dict(games=n, wins=wins(rows), decks=D, length=dict(mean=round(sum(L) / n, 1), p10=int(L[n // 10]), median=int(L[n // 2]), p90=int(L[n * 9 // 10])))


if __name__ == "__main__":
    t = time.time(); main = play("main", GAMES, 2026122801); rep = report(main)
    a, b = wins(main[: GAMES // 2]), wins(main[GAMES // 2:]); say("halves", {d: (a[d]["pct"], b[d]["pct"]) for d in N})
    rep["control"] = {"answers_off": wins(play("answers_off", CONTROL, 2026122802, 0, 1)), "answers_double": wins(play("answers_double", CONTROL, 2026122803, 2, 1)), "no_tax": wins(play("no_tax", CONTROL, 2026122804, 1, 0))}
    rep["date"] = "2026-12-29"
    (R / "data/model/dashboard/tournament.json").write_text(json.dumps(rep, ensure_ascii=False, indent=1) + "\n", encoding="utf-8", newline="\n")
    say("done in", round(time.time() - t), "s"); print(json.dumps(rep, ensure_ascii=False))
