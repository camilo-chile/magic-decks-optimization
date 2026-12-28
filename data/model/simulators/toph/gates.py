"""Sanity gates of the brief (2.5): the model must punish a list that loses a function."""
import json, sys, random
from lib import *
from cards_text import ser, RAISED
BLANK = "How to Start a Riot"
def gates(cur, n=6000, seed=50, PD=(0, 1, 2)):
    pool = [c for c in ser if c not in cur and not c in NOTPOOL]
    fn = {c: VD["out"][c].get("functions", []) for c in pool}
    rem = [c for c in cur if c in REMOVAL]; prot = [c for c in cur if c in PROT]; draw = [c for c in cur if c in DRAW]
    rnd = random.Random(7)
    lands = [c for c in cur if is_land(c)]; non = [c for c in cur if not is_land(c)]
    def fill(out, bad, k):
        cand = [c for c in pool if not is_land(c) and not (set(fn[c]) & bad)]
        r = random.Random(100 + k); return swap(cur, out, r.sample(cand, len(out)))
    T = {}
    T["no removal, dead cards"] = [swap(cur, rem, [BLANK] * len(rem))]
    T["no removal, random serious cards"] = [fill(rem, {"removal", "wipe"}, k) for k in range(6)]
    T["no protection, dead cards"] = [swap(cur, prot, [BLANK] * len(prot))]
    T["no protection, random serious cards"] = [fill(prot, {"protection"}, k) for k in range(6)]
    T["no draw, dead cards"] = [swap(cur, draw, [BLANK] * len(draw))]
    T["no draw, random serious cards"] = [fill(draw, {"draw"}, k) for k in range(6)]
    basics = ["Forest", "Mountain", "Plains"]
    T["6 lands more"] = [swap(cur, random.Random(k).sample(non, 6), basics * 2) for k in range(6)]
    b = [x for x in lands if x in basics]
    T["6 lands fewer"] = [swap(cur, ["Forest", "Forest", "Mountain", "Plains", "Plains", "Forest"], random.Random(k).sample([c for c in pool if not is_land(c)], 6)) for k in range(6)]
    plan = [c for c in non if c not in rem and c not in prot]
    T["ten random pool cards"] = [swap(cur, random.Random(k).sample(plan, 10), random.Random(k + 50).sample([c for c in ALLPOOL if c not in cur and not is_land(c)], 10)) for k in range(6)]
    T["iteration 3"] = [align(cur, read(HIST["iter3"]))]
    base = run([(cur, seed, n, p, {}) for p in PD]); out = {}
    print("current W %.2f (%s)" % (np.mean([wv(x).mean() for x in base]), " ".join("%.1f" % wv(x).mean() for x in base)))
    for k, ds in T.items():
        r = run([(d, seed, n, p, {}) for d in ds for p in PD]); K = len(PD)
        df = np.array([[(wv(r[i * K + p]) - wv(base[p])) for p in range(K)] for i in range(len(ds))])
        m = df.mean(axis=2); se = df.mean(axis=0).std(axis=1).mean() / (K * n) ** .5
        out[k] = dict(delta_W=round(float(m.mean()), 2), ci99=[round(float(m.mean() - 2.576 * se), 2), round(float(m.mean() + 2.576 * se), 2)], pods=[round(float(x), 2) for x in m.mean(axis=0)], each=[round(float(x), 1) for x in m.mean(axis=1)])
        print("%-38s %+6.2f %s pods %s each %s" % (k, out[k]["delta_W"], out[k]["ci99"], out[k]["pods"], out[k]["each"]), flush=True)
    return out
VD = json.load(open(P("decks/phase2/iter35/toph-the-first-metalbender.verdicts.json"), encoding="utf-8"))
TYPES = {c["name"]: c["type"] for c in json.load(open(P("data/model/phase2/pool-toph-the-first-metalbender.json"), encoding="utf-8"))["cards"]}
is_land = lambda c: "Land" in TYPES[c].split("//")[0]
NOTPOOL = set(); ALLPOOL = [c for c in TYPES if c in IDS and c != COMMANDER]
REMOVAL = {"Swords to Plowshares", "Stroke of Midnight", "Fateful Absence", "Beast Within", "Haywire Mite", "Origin of Metalbending", "Collective Resistance", "Chaos Warp", "Justice Strike", "Planar Outburst", "Path to Exile"}
PROT = {"Make a Stand", "Redirect Lightning", "The Stasis Coffin", "Collective Resistance", "Deflecting Swat", "Swiftfoot Boots"}
DRAW = {"Terrasymbiosis", "Tireless Tracker", "Valakut Exploration", "Tannuk, Memorial Ensign", "Ichor Wellspring", "Mishra's Bauble", "Stocking the Pantry", "Soul-Guide Lantern", "Seismic Sense", "Elsewhere Flask"}
if __name__ == "__main__":
    fr = "friends" in sys.argv
    o = gates(read(CUR), int(sys.argv[1]) if len(sys.argv) > 1 else 3000, PD=(3,) if fr else (0, 1, 2)); json.dump(o, open("gates_friends.json" if fr else "gates.json", "w"), indent=1)
