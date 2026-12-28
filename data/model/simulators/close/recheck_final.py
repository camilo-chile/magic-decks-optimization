"""After the copies were shared the lists changed, so every serious card outside is measured again in the FINAL list (owner, 2026-12-26: "la capa de seguridad eres tu, para todas las cartas").
python recheck.py <ezio|toph|azula|kilo>  -> close/fin-<deck>.json, resumable. Stage 0: price of every seat with one reference card. Stage 1: each card in the four weakest seats. Stage 2: its best seat, more games."""
import json, os, sys, time
H = os.path.dirname(os.path.abspath(__file__)); D = sys.argv[1]; TH = sys.argv[2] if len(sys.argv) > 2 else "5"; OUT = f"{H}/fin-{D}.json"
SL = {"ezio": "ezio-auditore-da-firenze", "toph": "toph-the-first-metalbender", "azula": "fire-lord-azula", "kilo": "spanish-deck"}[D]
sys.path.insert(0, H); import names
R = str(names.R); rows = names.out_cards(SL); LIST = f"{R}/decks/phase2/{SL}.txt"
os.chdir(f"{H}/../{D}"); sys.path.insert(0, os.getcwd()); sys.argv = ["x"]
front = lambda c: c.split(" // ")[0]
def listed():
    o = []
    for l in open(LIST, encoding="utf-8"):
        if l[:1].isdigit(): q, c = l.strip().split(" ", 1); o += [c.split(" (")[0]] * int(q)
    return o[1:]
N = listed(); assert len(N) == 99, len(N)
rnd = lambda x: round(float(x), 2)
if D == "toph":
    os.environ["TOPH_KEEP"] = "1"; os.environ["TOPH_THREADS"] = TH
    import conf; from gatecheck import *
    src = open("chain15.py", encoding="utf-8").read(); exec(src[src.index("def many("):src.index("def chunks(")])
    def meas(V, n, seed):  # V: [(out, in)]
        ds = []
        for o, i in V: x = list(N); x[x.index(o)] = i; ds.append(x)
        return [dict(d=rnd(r["delta_W"]), ci=[rnd(v) for v in r["ci99"]], pods=dict(zip(("wide", "mid", "control", "friends"), map(rnd, r["pods"]))), games=r["games"]) for r in many(ds, seed, n)]
elif D == "ezio":
    os.environ["THR"] = TH; os.environ["CON"] = "1"
    from lab import compare, fold
    def meas(V, n, seed):
        B, r = compare([fold(c) for c in N], {str(k): [(N.index(o), fold(i))] for k, (o, i) in enumerate(V)}, n, seed, log=lambda *a: None)
        return [dict(d=rnd(x["d"]), ci=[rnd(x["lo"]), rnd(x["hi"])], pods={p: rnd(v) for p, v in x["pods"].items()}, games=5 * n) for x in (r[str(k)] for k in range(len(V)))]
elif D == "azula":
    os.environ["AZEXE"] = os.getcwd() + "/azsim.exe"
    from lib import *
    N = read(LIST)
    def meas(V, n, seed):
        r = cmp(N, [(f"v{k}", [o], [i]) for k, (o, i) in enumerate(V)], n, seed, (), threads=int(TH))
        return [dict(d=rnd(x["d"]), ci=[rnd(x["lo"]), rnd(x["hi"])], pods={p: rnd(q["d"]) for p, q in x["pods"].items()}, games=5 * n) for x in (r[f"v{k}"] for k in range(len(V)))]
else:
    os.environ["KILO_THREADS"] = TH
    _r, _f, _s = rows, front, SL
    from common import *
    rows, front, SL = _r, _f, _s
    def w(d, f): open(f, "w", encoding="utf8").write("\n".join(["// Commander", "1 Kilo, Apogee Mind"] + ["1 " + c for c in d]) + "\n"); return "@" + f
    w(N, "decks/fin_N.txt"); os.makedirs("decks/fin", exist_ok=True); cnt = [0]
    def meas(V, n, seed):
        J = {}
        for k, (o, i) in enumerate(V): x = list(N); x[x.index(o)] = i; cnt[0] += 1; J[str(k)] = w(x, f"decks/fin/{cnt[0]}.txt")
        t = f"fin_{seed}_{n}"; r = batchw(t, "decks/fin_N.txt", J, n, seed); os.remove(os.path.join("work", t + ".json"))
        return [dict(d=rnd(r[str(k)]["W"][0]), ci=[rnd(r[str(k)]["W"][0] - 2.576 * r[str(k)]["W"][1]), rnd(r[str(k)]["W"][0] + 2.576 * r[str(k)]["W"][1])], pods={p: rnd(r[str(k)][p][0]) for p in ("wide", "mid", "control", "friends")}, games=5 * n) for k in range(len(V))]
if __name__ == "__main__":
    sys.path.insert(0, R + "/scripts"); import layer_a as la
    facts = {}
    want = {front(c) for c in N} | {front(c) for c in rows}
    for x in la.iter_cards(la.latest_bulk()):
        if front(x["name"]) in want and x.get("type_line") and "Token" not in x["type_line"] and x.get("layout") != "art_series": facts.setdefault(front(x["name"]), x)
    land = lambda c: "Land" in facts[front(c)]["type_line"].split(" // ")[0]; BASIC = {"Island", "Swamp", "Mountain", "Forest", "Plains"}
    S = json.load(open(OUT, encoding="utf-8")) if os.path.exists(OUT) else {"seats": {}, "one": {}, "two": {}}
    sv = lambda: json.dump(S, open(OUT, "w", encoding="utf-8"), ensure_ascii=False, indent=1); t0 = time.time()
    say = lambda *a: print(time.strftime("%H:%M:%S"), D, *a, flush=True)
    C = [c for c, r in rows.items() if r.get("evidence") == "measured"]; pr = lambda c: rows[c].get("delta_W", -9)
    sp = sorted((c for c in C if not land(c)), key=pr, reverse=True); ld = sorted((c for c in C if land(c)), key=pr, reverse=True)
    n0, n1, n2 = 2000, 1500, 6000
    def go(key, V, n, seed, part=40):
        V = [v for v in V if "|".join(v) not in S[key]]
        for k in range(0, len(V), part):
            p = V[k:k + part]
            for v, r in zip(p, meas(p, n, seed)): S[key]["|".join(v)] = r
            sv(); d = k + len(p); say(key, f"{d}/{len(V)}", "ETA", round((time.time() - t0) / d * (len(V) - d)), "s")
    seats = [c for c in dict.fromkeys(N) if not land(c)]; ref = sp[0]; say("cards", len(sp), "lands", len(ld), "reference", ref)
    go("seats", [(o, ref) for o in seats], n0, 41000000); weak = sorted(seats, key=lambda o: -S["seats"][f"{o}|{ref}"]["d"])[:4]; say("weakest seats", [(o, S["seats"][f"{o}|{ref}"]["d"]) for o in weak]); S["weak"] = weak
    lseat = [c for c in dict.fromkeys(N) if land(c)]; t0 = time.time()
    if ld: go("seats", [(o, ld[0]) for o in lseat], n0, 41500000)
    wl = sorted(lseat, key=lambda o: -S["seats"][f"{o}|{ld[0]}"]["d"])[:3] if ld else []; S["weak lands"] = wl; say("weakest lands", wl)
    t0 = time.time(); go("one", [(o, c) for c in sp for o in weak] + [(o, c) for c in ld for o in wl], n1, 42000000)
    best = {c: max(((o, S["one"][f"{o}|{c}"]["d"]) for o in (weak if not land(c) else wl)), key=lambda t: t[1])[0] for c in C}
    t0 = time.time(); go("two", [(best[c], c) for c in C], n2, 43000000); S["best"] = best; S["done"] = time.strftime("%H:%M"); sv()
    for v, r in sorted(S["two"].items(), key=lambda t: -t[1]["d"])[:15]: say("TOP", v, r["d"], r["ci"], r["pods"])
    say("END", len(S["two"]), "cards")
