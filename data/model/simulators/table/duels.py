"""The six duels of the four final decks: each pair plays alone (the other two sit as already eliminated), half the games
with each deck going first. Writes data/model/dashboard/duels.json. Run after build.py (about 1 minute)."""
import csv, itertools, json, math, os, subprocess, time
from pathlib import Path

H = Path(__file__).resolve().parent
OUT = H.parents[3] / "data/model/dashboard/duels.json"
N = ["ezio", "toph", "azula", "kilo"]
GAMES, TH = 40000, os.environ.get("THR", "10")
LOG = H / "work/duels.log"


def say(text):
    line = time.strftime("%H:%M:%S ") + text
    print(line, flush=True)
    LOG.open("a", encoding="utf-8").write(line + "\n")


def main():
    (H / "work").mkdir(exist_ok=True)
    t0, rows, pairs = time.time(), [], list(itertools.combinations(range(4), 2))
    for i, (a, b) in enumerate(pairs, 1):
        out = H / "work" / f"duel_{N[a]}_{N[b]}.tsv"
        subprocess.run([str(H / "table.exe"), str(H.parent), str(GAMES), str(2026122900 + i), TH, str(out), "1", "1", "25", str(a), str(b)],
                       check=True, stdout=subprocess.DEVNULL)
        r = list(csv.DictReader(out.open(encoding="utf-8"), delimiter="\t"))
        assert len(r) == GAMES
        done = [x for x in r if int(x["win"]) >= 0]
        wa = sum(int(x["win"]) == a for x in done)
        p = wa / len(done)

        def first(k):
            g = [x for x in done if x[f"{N[k]}_seat"] == "0"]
            return round(100 * sum(int(x["win"]) == k for x in g) / len(g), 1)

        rows.append({"id": f"{N[a]}-{N[b]}", "a": N[a], "b": N[b], "games": GAMES, "unfinished": GAMES - len(done), "win_a": round(100 * p, 1),
                     "win_b": round(100 * (1 - p), 1), "ci": round(258 * math.sqrt(p * (1 - p) / len(done)), 2),
                     "first_a": first(a), "first_b": first(b), "turn": round(sum(int(x["turn"]) for x in done) / len(done), 1)})
        say(f"{i}/{len(pairs)} {N[a]} {rows[-1]['win_a']} - {rows[-1]['win_b']} {N[b]}, turn {rows[-1]['turn']}, "
            f"{time.time() - t0:.0f} s, ETA {(time.time() - t0) / i * (len(pairs) - i):.0f} s")
    OUT.write_text(json.dumps({"date": "2026-12-29", "rows": rows}, indent=1) + "\n", encoding="utf-8", newline="\n")


if __name__ == "__main__":
    main()
