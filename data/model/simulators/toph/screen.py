"""Screening: every candidate in place of the weakest cards and of the cards with its function; results in screen-<tag>.jsonl (resumable)."""
import sys, time
from pool import *
from gates import VD, TYPES, is_land, BLANK
SD0 = 101
FN = {c: set(v.get("functions", [])) for k in ("in", "out") for c, v in VD[k].items()}
FN.update({"Raucous Audience": {"ramp"}, "Sparring Dummy": {"ramp", "draw"}, "Viewpoint Synchronization": {"ramp"}, "Faithless Looting": {"draw"}, "Wrenn's Resolve": {"draw"}, "Seed of Hope": {"draw"}, "Say Its Name": {"draw"}, "Citanul Hierophants": {"ramp"}, "Trusty Boomerang": {"payoff"}, "Angel of the Ruins": {"removal"}, "Orchard Strider": {"ramp"}, "Curious Farm Animals": {"removal"}, "Eivor, Wolf-Kissed": {"payoff"}, "Kindly Customer": {"draw"}, "Pentad Prism": {"ramp"}, "Water Tribe Rallier": {"draw"}, "Drill Too Deep": {"removal"}, "Lava Coil": {"removal"}, "Lightning Strike": {"removal"}})
class Lab:
    """paired differences against one list; the games of the list itself are kept"""
    def __init__(s, deck, seed=SD0, opts=None): s.deck, s.seed, s.o, s.base = list(deck), seed, opts or {}, {}
    def b(s, n):
        if n not in s.base: s.base[n] = [wv(x) for x in run(podjobs(s.deck, s.seed, n, s.o))]
        return s.base[n]
    def diff(s, decks, n, batch=60):
        out = []; b = s.b(n)
        for i in range(0, len(decks), batch):
            part = decks[i:i + batch]; r = run([j for d in part for j in podjobs(d, s.seed, n, s.o)])
            for k in range(len(part)):
                out.append(comb([wv(r[k * 4 + p]) - b[p] for p in range(4)]))
        return out
def without(lab, n):
    c = [x for x in dict.fromkeys(lab.deck) if not is_land(x)]
    r = lab.diff([swap(lab.deck, [x], [BLANK]) for x in c], n)
    return sorted(zip(c, r), key=lambda t: -t[1][0])
if __name__ == "__main__":
    tag, path = sys.argv[1], sys.argv[2]; n1 = int(sys.argv[3]) if len(sys.argv) > 3 else 2000
    deck = align(read(CUR), read(path)); lab = Lab(deck); f = "screen-%s.jsonl" % tag; t0 = time.time()
    done = {}
    if os.path.exists(f):
        for l in open(f, encoding="utf-8"): x = json.loads(l); done[(x["in"], x["out"])] = x
    w = without(lab, 8000); json.dump([(c, r[0], r[1]) for c, r in w], open("without-%s.json" % tag, "w"))
    print("without each card (loss of W):", [(c, round(r[0], 2)) for c, r in w], flush=True)
    weak = [c for c, _ in w[:12]]; lands = [x for x in dict.fromkeys(deck) if is_land(x)]
    cand = [c for c in dict.fromkeys(ser + RAISED + read(CUR) + read(HIST["iter3"]) + read(IDEAL)) if c not in deck]
    jobs = []
    for c in cand:
        sl = lands if is_land(c) else list(dict.fromkeys(weak + [x for x in deck if not is_land(x) and FN.get(x, set()) & FN.get(c, set())]))
        jobs += [(c, y) for y in sl if (c, y) not in done]
    jobs += [(b, y) for b in ("Forest", "Mountain", "Plains") for y in weak + lands if b != y and (b, y) not in done]
    if os.environ.get("TOPH_KEEP"): # only the pairs that keep every floor and never fewer answers than today's
        from gatecheck import ok
        jobs = [(c, y) for c, y in jobs if not ok(swap(deck, [y], [c]))]
    print("%d candidates, %d pairs" % (len(cand), len(jobs)), flush=True)
    def go(jobs, n, seed, stage):
        lb = Lab(deck, seed)
        for i in range(0, len(jobs), 60):
            part = jobs[i:i + 60]; r = lb.diff([swap(deck, [y], [c]) for c, y in part], n)
            with open(f, "a", encoding="utf-8") as h:
                for (c, y), x in zip(part, r):
                    d, se, pods, m = x[0], x[1], x[2], 5 * n
                    if stage == 2: # joined with the first look (other seeds), weighted by games
                        q = done[(c, y)]; a = q["n"] / (q["n"] + m); d = a * q["d"] + (1 - a) * d; se = ((a * q["se"]) ** 2 + ((1 - a) * se) ** 2) ** .5; pods = [a * u + (1 - a) * v for u, v in zip(q["pods"], pods)]; m += q["n"]
                    z = {"in": c, "out": y, "d": d, "se": se, "pods": pods, "n": m, "stage": stage}; done[(c, y)] = z; h.write(json.dumps(z, ensure_ascii=False) + "\n")
            e = time.time() - t0; print("stage %d %d/%d  %.0fs" % (stage, i + len(part), len(jobs), e), flush=True)
    go(jobs, 400, SD0, 1) # first look: every pair, 2,000 games
    # second look: the pairs whose additive prediction is not clearly negative
    lo = {c: -r[0] for c, r in w}; col = {}; row = {}
    for (c, y), x in done.items(): col.setdefault(c, []).append(x["d"] + lo.get(y, 0))
    val = {c: float(np.mean(v)) for c, v in col.items()}
    for (c, y), x in done.items(): row.setdefault(y, []).append(val[c] - x["d"])
    low = {y: float(np.mean(v)) for y, v in row.items()}
    top = [k for k, x in done.items() if x.get("stage", 1) == 1 and .6 * (val[k[0]] - low[k[1]]) + .4 * x["d"] > -.10]
    print("second look: %d pairs" % len(top), flush=True); go(top, n1, SD0 + 50, 2)
    print("SCREENEND", flush=True)
