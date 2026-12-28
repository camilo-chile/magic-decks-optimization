"""Whole lists on the same confirming seeds, friends' pod and Krenko apart: python compare.py <out.json> <n> name=file ...  (today is always first)"""
import sys
from confirm import *
PN = PODS + ("krenko seated",)
def table(L, n=60000, seed=960000):
    R = {k: run([(d, seed, n * (2 if p == 3 else 1), p, {}) for p in range(5)]) for k, d in L.items()}; o = {"lists": {}, "pairs": {}}
    for k, r in R.items():
        s = [stat(x) for x in r]; o["lists"][k] = {"W": round(sum(w * y["W"] for w, y in zip(PWT, s)), 2), "generic W": round(float(np.mean([y["W"] for y in s[:3]])), 2), **{PN[p]: {a: round(float(v), 2) for a, v in s[p].items()} for p in range(5)}}
    K = list(L)
    for i, a in enumerate(K):
        for b in K[i + 1:]:
            d = [wv(R[b][p]) - wv(R[a][p]) for p in range(5)]; m, se, pods = comb(d[:4]); g = float(np.mean(pods[:3])); hg = 2.576 * float(sum(x.var() / len(x) for x in d[:3]) ** .5) / 3
            o["pairs"][b + " - " + a] = dict(delta_W=round(m, 3), ci99=[round(m - 2.576 * se, 3), round(m + 2.576 * se, 3)], generic=[round(g, 2), round(g - hg, 2), round(g + hg, 2)], pods={PN[p]: [round(float(x.mean()), 2), round(float(2.576 * x.std() / len(x) ** .5), 2)] for p, x in enumerate(d)}, games=int(sum(len(x) for x in d[:4])))
    return o
def pilots(A, B, seed=965000, n=6000):
    J = [dict(noise=.3, nseed=i) for i in range(1, 13)] + [dict(rem=.5), dict(rem=1.5), dict(blk=.5), dict(blk=1.5), dict(rem=1.5, thr=1.5), dict(thr=1.5), dict(thr=2.0), dict(thr=3.0)]; r = run([q for j in J for x in (A, B) for q in podjobs(x, seed, n, j)])
    v = [round(comb([wv(r[i * 8 + 4 + p]) - wv(r[i * 8 + p]) for p in range(4)])[0], 2) for i in range(len(J))]; return dict(pilots="%d/12" % sum(x > 0 for x in v[:12]), deltas=v[:12], rates=dict(zip(("rem0.5", "rem1.5", "blk0.5", "blk1.5", "rem1.5 thr1.5", "thr1.5", "thr2.0", "thr3.0"), v[12:])))
if __name__ == "__main__":
    T = read(CUR); L = {"today": T}
    for a in sys.argv[3:]: k, f = a.split("=", 1); L[k] = align(T, read(HIST.get(f, IDEAL if f == "ideal" else f)))
    o = table(L, int(sys.argv[2])); K = list(L)
    json.dump(o, open(sys.argv[1], "w", encoding="utf-8"), indent=1); print(json.dumps(o["pairs"], indent=0), flush=True)
    o["pilots"] = {}
    for a, b in [(K[0], k) for k in K[1:] if k not in ("iter3", "ideal")] + ([("K", "F")] if "K" in L and "F" in L else []): o["pilots"][b + " - " + a] = pilots(L[a], L[b]); print(b, a, o["pilots"][b + " - " + a], flush=True)
    json.dump(o, open(sys.argv[1], "w", encoding="utf-8"), indent=1)
