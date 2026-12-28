"""Confirming run of one change against one list: new seeds, 99 % interval, the pods, 12 random pilots, removal and blockers at 0.5 and 1.5."""
import sys, time
from screen import *
CSEED = 9001
def confirm(A, B, seed=CSEED, half=0.10, nmax=300000, step=10000, pilots=True, npil=12000, stop=None, lazy=False):
    """W(B) - W(A), whole deck against whole deck"""
    acc = [[], [], [], []]; n = 0; k = 0
    while True:
        r = run([j for x in (A, B) for j in podjobs(x, seed + k, step)]); k += 1; n += step
        for p in range(4): acc[p].append(wv(r[4 + p]) - wv(r[p]))
        d = [np.concatenate(a) for a in acc]; m, h, _ = comb(d); h *= 2.576
        if h <= half or n >= nmax or (stop and stop(m, h)): break
    o = dict(delta_W=round(m, 3), ci99=[round(m - h, 3), round(m + h, 3)], pods={q: round(float(x.mean()), 2) for q, x in zip(PODS, d)}, games=5 * n)
    if lazy and not (o["ci99"][0] > 0 and o["delta_W"] >= .2 and min(o["pods"].values()) >= -.3): o["passes"] = False; o["pilots"] = "not run (points 1 or 2 fail)"; return o
    if pilots:
        J = [dict(noise=.3, nseed=i) for i in range(1, 13)] + [dict(rem=.5), dict(rem=1.5), dict(blk=.5), dict(blk=1.5)]
        r = run([q for j in J for x in (A, B) for q in podjobs(x, seed + 500, npil // 2, j)]); v = []
        for i in range(len(J)): v.append(comb([wv(r[i * 8 + 4 + p]) - wv(r[i * 8 + p]) for p in range(4)])[0])
        o["pilots"] = "%d/12" % sum(x > 0 for x in v[:12]); o["pilot_deltas"] = [round(x, 2) for x in v[:12]]; o["rates"] = dict(zip(("rem0.5", "rem1.5", "blk0.5", "blk1.5"), [round(x, 2) for x in v[12:]]))
        o["passes"] = bool(o["ci99"][0] > 0 and o["delta_W"] >= .2 and min(o["pods"].values()) >= -.3 and int(o["pilots"].split("/")[0]) >= 9 and min(v[12:]) > 0)
    return o
if __name__ == "__main__":
    A = read(sys.argv[1]) if sys.argv[1] != "cur" else read(CUR); ref = A
    for pr in sys.argv[2:]:
        o, i = pr.split(">"); print(pr, json.dumps(confirm(ref, swap(ref, o.split("+"), i.split("+")))), flush=True)
