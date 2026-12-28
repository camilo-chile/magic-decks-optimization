"""Rows for the check of the project, final list: cards out in seats that keep every rule, cards in against a legal rival, the contested combo. 2 threads, resumable. -> chain15.json"""
import os, json, time
os.environ["TOPH_KEEP"] = "1"; os.environ["TOPH_THREADS"] = "2"
while "CHAINDONE" not in open("chain14.txt").read(): time.sleep(5)
import conf
from gatecheck import *
K = json.load(open("chain11.json", encoding="utf-8")); N = K["final"]; X = json.load(open(P("decks/phase2/optimal/toph-the-first-metalbender.expert.json"), encoding="utf-8"))["cards"]; A = json.load(open("added.json", encoding="utf-8"))
F = "chain15.json"; O = json.load(open(F, encoding="utf-8")) if os.path.exists(F) else {}; dump = lambda: json.dump(O, open(F, "w", encoding="utf-8"), ensure_ascii=False)
PROVEN = {"Hardened Scales", "Annie Joins Up", "Terrasymbiosis", "The Earth King", "Seismic Tutelage", "Horizon Stone", "The Stasis Coffin"}; BL = {"Heartbeat of Spring", "Zuko, Exiled Prince", "Senu, Keen-Eyed Protector", "Abstergo Entertainment", "Fire Nation Palace", "Glittering Massif", "Jasmine Dragon Tea Shop", "Avatar Destiny", "Apple of Eden, Isu Relic", "Cursed Recording"}
free = lambda c: (PJ.get(c) or {}).get("held_by", {}).get("free", 0) > 0
prot = lambda d: sum("protection" in tags(c) for c in d); legal = lambda s, c: not ok(swap(N, [s], [c])) and prot(swap(N, [s], [c])) >= prot(N)
opened = [s for s in dict.fromkeys(N) if s not in PROVEN and (X.get(s) or {}).get("verdict") != "in"]
C = {**{c: x for c, x in A.items()}, **K["cands2"]}
def many(ds, seed, n):
    r = run([j for d in [N] + ds for j in podjobs(d, seed, n)]); w = [wv(x) for x in r]; out = []
    for i in range(1, len(ds) + 1):
        m, se, p = comb([w[4 * i + q] - w[q] for q in range(4)]); out.append(dict(delta_W=round(m, 2), ci99=[round(m - 2.576 * se, 2), round(m + 2.576 * se, 2)], pods=[round(q, 2) for q in p], games=5 * n))
    return out
def chunks(ds, seed, n, t):
    o = []
    for i in range(0, len(ds), 12): o += many(ds[i:i + 12], seed, n); print(t, i + 12, len(ds), time.strftime("%H:%M"), flush=True)
    return o
price = {c: x["delta_W"] for c, x in K["ins"].items()}
if "out" not in O:
    J = [(c, s) for c, x in C.items() if x["ci99"][1] >= .4 or x["delta_W"] > 0 for s in sorted((s for s in opened if is_land(s) == is_land(c) and legal(s, c)), key=lambda s: price.get(s, 0))[:4]]; r = chunks([swap(N, [s], [c]) for c, s in J], 7000000, 2000, "screen"); b = {}
    for (c, s), x in zip(J, r):
        if c not in b or x["delta_W"] > b[c][1]: b[c] = (s, x["delta_W"])
    L = [(c, s) for c, (s, _) in b.items()]; r = chunks([swap(N, [s], [c]) for c, s in L], 7100000, 8000, "out"); O["out"] = {c: dict(seat=s, **x) for (c, s), x in zip(L, r)}; O["no legal open seat"] = [c for c, x in C.items() if (x["ci99"][1] >= .4 or x["delta_W"] > 0) and c not in b]; dump()
    for c, x in sorted(O["out"].items(), key=lambda t: -t[1]["delta_W"])[:25]: print("OUT", c, "for", x["seat"], x["delta_W"], x["ci99"], "free" if free(c) else "contested", flush=True)
if "in" not in O:
    rk = sorted((c for c in C if free(c) and c not in BL and c not in N), key=lambda c: -C[c]["delta_W"]); J = []
    for s, x in K["ins"].items():
        if legal(s, x["rival"]): continue
        J += [(s, c) for c in [c for c in rk if is_land(c) == is_land(s) and legal(s, c)][:3]]
    r = chunks([swap(N, [s], [c]) for s, c in J], 7200000, 4000, "in"); O["in"] = {}
    for (s, c), x in zip(J, r):
        if s not in O["in"] or x["delta_W"] > O["in"][s]["delta_W"]: O["in"][s] = dict(rival=c, **x)
    dump()
    for s, x in sorted(O["in"].items(), key=lambda t: -t[1]["delta_W"]): print("IN", s, "rival", x["rival"], x["delta_W"], x["ci99"], flush=True)
def keep(k, a, b):
    if k in O: return
    conf.CACHE.clear(); O[k] = conf.full(a, b, 7300000); dump(); print(k, O[k]["as measured"]["delta_W"], O[k]["as measured"]["ci99"], O[k]["pilots"], O[k]["fails"], flush=True)
for s in ("Reckless Fireweaver", "Liquimetal Coating"): keep("Garruk's Uprising for " + s, swap(N, [s], ["Garruk's Uprising"]), N)
if "godo seats" not in O:
    J = [("Cycle of Renewal", "Stocking the Pantry"), ("Cycle of Renewal", "Glorious Sunrise"), ("Glorious Sunrise", "Omnath, Locus of Rage"), ("Stocking the Pantry", "Glorious Sunrise")]; r = many([swap(N, list(p), ["Godo, Bandit Warlord", "Helm of the Host"]) for p in J], 7400000, 2000); O["godo seats"] = sorted(((x["delta_W"], list(p)) for p, x in zip(J, r)), reverse=True); dump(); print(O["godo seats"], flush=True)
p = O["godo seats"][0][1]; keep("Godo and Helm for " + " and ".join(p), swap(N, p, ["Godo, Bandit Warlord", "Helm of the Host"]), N)
for c, x in O["out"].items():
    if x["delta_W"] >= .45 and c not in BL: keep("%s for %s" % (c, x["seat"]), swap(N, [x["seat"]], [c]), N)
print("CHAIN15DONE", flush=True)
