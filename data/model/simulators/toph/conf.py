"""The one confirmation, on seeds never used before: python conf.py  -> conf.json, list-N.txt
Every swap of list-K returned alone, by the rule written in STATUS.md before the run; the worst that fails goes back and the ones near the line (under 0.70) are measured again with other seeds."""
import sys
from gatecheck import *
from compare import PN
COND = {"as measured": (40000, {}, {}, 5), "threats x1.5": (16000, {"thr": 1.5}, {}, 5), "one turn faster": (16000, {}, {21: 1}, 5), "both": (16000, {"thr": 1.5}, {21: 1}, 5)}
for i in range(1, 13): COND["pilot %d" % i] = (3000, dict(noise=.3, nseed=i), {}, 4)
for k in ("rem", "blk"):
    for v in (.5, 1.5): COND["%s%g" % (k, v)] = (3000, {k: v}, {}, 4)
CACHE = {}
def games(d, name, seed):
    k = (tuple(d), name, seed)
    if k not in CACHE:
        n, o, w, np_ = COND[name]; r = run([(d, seed, n * (2 if p == 3 else 1), p, o) for p in range(np_)], weights=w); CACHE[k] = ([wv(x).astype("f4") for x in r], [round(float((x["dead"] > 0).mean() * 100), 1) for x in r], [stat(x) for x in r])
    return CACHE[k]
def diff(N, R, name, seed):
    """W(N) - W(R)"""
    a, b = games(N, name, seed)[0], games(R, name, seed)[0]; d = [x.astype(float) - y for x, y in zip(a, b)]; m, se, _ = comb(d[:4]); return dict(delta_W=round(m, 2), ci99=[round(m - 2.576 * se, 2), round(m + 2.576 * se, 2)], pods={PN[p]: round(float(x.mean()), 2) for p, x in enumerate(d)}, krenko_ci=[round(float(d[4].mean() + z * 2.576 * d[4].std() / len(d[4]) ** .5), 2) for z in (-1, 1)] if len(d) > 4 else None, games=sum(len(x) for x in d[:4]))
MAIN = ("as measured", "threats x1.5", "one turn faster", "both")
def full(N, R, seed):
    x = {c: diff(N, R, c, seed) for c in MAIN}; v = [diff(N, R, "pilot %d" % i, seed + 50)["delta_W"] for i in range(1, 13)]; x["pilots"] = "%d/12" % sum(q > 0 for q in v); x["pilot_deltas"] = v; x["rates"] = {k: diff(N, R, k, seed + 50)["delta_W"] for k in ("rem0.5", "rem1.5", "blk0.5", "blk1.5")}
    a = x["as measured"]; f = []
    if a["delta_W"] < .5: f.append("under 0.50")
    if a["ci99"][0] <= 0: f.append("interval")
    if min(list(a["pods"].values())[:4]) < -.3: f.append("a pod loses more than 0.30")
    if sum(q > 0 for q in v) < 9: f.append("pilots")
    if min(x["rates"].values()) <= 0: f.append("removal or blockers at 0.5 / 1.5")
    if a["krenko_ci"][0] <= 0: f.append("Krenko")
    f += [c for c in ("threats x1.5", "one turn faster", "both") if x[c]["ci99"][0] <= 0]; x["fails"] = f; return x
def show(t, x): print(t, "|", " ; ".join("%s %.2f [%.2f, %.2f]" % (c, x[c]["delta_W"], *x[c]["ci99"]) for c in MAIN), "| pods", x["as measured"]["pods"], "| pilots", x["pilots"], x["rates"], "| fails", x["fails"], flush=True)
if __name__ == "__main__":
    T = read(CUR); N = list(T)
    for l in open("changes-K.jsonl", encoding="utf-8"): c = json.loads(l); N = swap(N, c["out"], c["in"])
    O = {"rounds": []}; keep = {}; rnd = 0; dump = lambda: json.dump(O, open("conf.json", "w", encoding="utf-8"), ensure_ascii=False, indent=1)
    SC = "Hardened Scales"
    if SC not in N: # strong prior of the owner: it stays unless leaving it out is worth +0.50 or more
        from search import PROT, Lab
        z = T.index(SC); seats = [i for i in range(99) if (N[i] == T[i] and N[i] not in PROT and not is_land(N[i])) or (N[i] != T[i] and is_land(N[i]))]; back = lambda i: [SC if k == z else N[z] if k == i else N[k] for k in range(99)]; seats = [i for i in seats if not ok(back(i))]
        lab = Lab(N, 3900000); r = lab.diff([back(i) for i in seats], 3000); q = sorted(zip(seats, r), key=lambda t: -t[1][0]); print("Scales back, seats:", [(N[i], round(x[0], 2)) for i, x in q[:12]], flush=True)
        best = [T.index("Reckless Fireweaver")]; X = {}
        for i in best: x = full(N, back(i), 3950000); x["seat"] = "%s (where today has %s)" % (N[i], T[i]); X[i] = x; show("the list WITHOUT Scales minus WITH Scales in the seat of %s" % x["seat"], x)
        O["scales"] = list(X.values()); b = min(X, key=lambda i: X[i]["as measured"]["delta_W"]); CACHE.clear()
        if X[b]["as measured"]["delta_W"] < .5: print("SCALES STAYS, out:", N[b], flush=True); N = back(b)
        else: print("SCALES OUT", flush=True)
        dump()
    while True:
        seed = 4000000 + 100000 * rnd; left = [i for i in range(99) if N[i] != T[i]]; us = []
        for i in left:
            ret = lambda u: [T[k] if k in u else N[k] for k in range(99)]
            u = (i,) if not ok(ret((i,))) else next((tuple(sorted((i, q))) for q in left if q != i and not ok(ret((i, q)))), None)
            if u is None: print("cannot go back alone or with one other", N[i], flush=True)
            elif u not in us: us.append(u)
        R = {}
        for u in us:
            if u in keep and keep[u]["as measured"]["delta_W"] >= .7: R[u] = keep[u]; continue
            x = full(N, [T[k] if k in u else N[k] for k in range(99)], seed); x["in"] = [N[k] for k in u]; x["out"] = [T[k] for k in u]; R[u] = x; show("round %d %s for %s" % (rnd, x["in"], x["out"]), x)
        keep = R; O["rounds"].append(list(R.values())); dump(); bad = [u for u in R if R[u]["fails"]]
        if not bad: break
        w = min(bad, key=lambda u: R[u]["as measured"]["delta_W"]); print("GOES BACK", R[w]["in"], "->", R[w]["out"], R[w]["fails"], flush=True); N = [T[k] if k in w else N[k] for k in range(99)]; keep = {u: x for u, x in R.items() if u != w and not set(u) & set(w)}; rnd += 1; CACHE.clear()
    seed = 4000000 + 100000 * rnd + 500; O["whole"] = {}
    for k, d in (("today", T), ("iter3", align(T, read(HIST["iter3"])))): O["whole"][k] = x = full(N, d, seed); show("WHOLE new minus " + k, x); dump()
    O["lists"] = {}
    for k, d in (("new", N), ("today", T), ("iter3", align(T, read(HIST["iter3"])))): O["lists"][k] = {c: dict(zip(PN, [dict(W=round(float(s["W"]), 2), w10=round(float(s["w10"]), 1), w12=round(float(s["w12"]), 1), w15=round(float(s["w15"]), 1), dies=round(float(s["die"]), 1)) for s in games(d, c, seed)[2]])) for c in MAIN}
    O["gate"] = ok(N); O["counts"] = counts(N); O["answers"] = answers(N); dump()
    open("list-N.txt", "w", encoding="utf-8").write("// Commander\n1 %s\n\n" % COMMANDER + "\n".join("%d %s" % (N.count(c), c) for c in dict.fromkeys(N)) + "\n"); print("CONFEND", O["gate"], flush=True)
