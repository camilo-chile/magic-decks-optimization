"""Shared driver: decks as 99 slots, paired runs, W and its interval."""
import json, os, re, subprocess, tempfile, sys
import numpy as np
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.abspath(os.path.join(HERE, "../../../.."))
SIM = os.path.join(HERE, "tophsim9c_frozen.exe"); THREADS = os.environ.get("TOPH_THREADS", 3)
IDS, NAMES = {}, []
for line in open(os.path.join(HERE, "cards.h"), encoding="utf-8"):
    m = re.search(r'X\((\w+),"((?:[^"\\]|\\.)*)"', line)
    if m:
        IDS[m.group(2).replace('\\"', '"')] = len(NAMES); NAMES.append(m.group(2))
REC = np.dtype([("win", "u1"), ("dead", "u1"), ("why", "u1"), ("how", "u1"), ("tophT", "u1"), ("kills", "u1"), ("ent", "<u2"), ("drain", "<f4"), ("comb", "<f4"), ("draws", "u1"), ("pad", "u1", 3)])
COMMANDER = "Toph, the First Metalbender"
PODS = ("wide", "mid", "control", "friends")
PWT = (.2, .2, .2, .4)   # W = 60 % generic pods, 40 % friends' pod (section 8 of the brief)
PGN = (1, 1, 1, 2)       # games per pod, in units of n
def podjobs(deck, seed, n, o=None): return [(deck, seed, n * PGN[p], p, o or {}) for p in range(4)]
def comb(d):
    """weighted mean, standard error and pod means of four arrays of paired differences"""
    return float(sum(w * x.mean() for w, x in zip(PWT, d))), float(sum(w * w * x.var() / len(x) for w, x in zip(PWT, d)) ** .5), [float(x.mean()) for x in d]
def read(path):
    out = []
    for l in open(path, encoding="utf-8"):
        l = l.strip()
        m = re.match(r"(\d+)\s+(.+)$", l)
        if not m or l.startswith("//"): continue
        n = re.sub(r"\s+\([A-Z0-9]+\)\s+\S+(\s+\*\w\*)?$", "", m.group(2)).strip()
        if n == COMMANDER: continue
        if n not in IDS and " // " in n and n.split(" // ")[0] in IDS: n = n.split(" // ")[0]
        out += [n] * int(m.group(1))
    return out
P = lambda *a: os.path.join(ROOT, *a)
CUR = P("decks/phase2/toph-the-first-metalbender.txt")
HIST = {k: P("decks/history/toph-%s.txt" % k) for k in ("base", "iter1", "iter2", "iter3", "iter35")}
IDEAL = P("decks/phase2/iter35/ideal/toph-the-first-metalbender.txt")
def swap(deck, outs, ins):
    d = list(deck)
    for o, i in zip(outs, ins): d[d.index(o)] = i
    return d
def align(ref, other):
    """same cards in the same slots, the different ones in the free slots"""
    d = [None] * 99; rest = list(other)
    for i, c in enumerate(ref):
        if c in rest: d[i] = c; rest.remove(c)
    for i in range(99):
        if d[i] is None: d[i] = rest.pop(0)
    return d
def auto():
    """TOPH_THREADS=auto: 3 threads while eziosim.exe runs, 7 once it has been gone for 15 seconds"""
    import time
    for _ in range(4):
        if "eziosim.exe" in subprocess.run(["tasklist", "/FI", "IMAGENAME eq eziosim.exe"], capture_output=True, text=True, errors="ignore").stdout: return 3
        time.sleep(5)
    return 7
def run(jobs, threads=None, weights=None):
    """jobs: (deck, seed, games, pod, dict(rem,blk,thr,noise,nseed)) -> list of record arrays"""
    fd, f = tempfile.mkstemp(suffix=".txt", dir=os.path.join(HERE, "tmp")); os.close(fd)
    with open(f, "w") as h:
        for k, v in (weights or {}).items(): h.write("W%d %g\n" % (k, v))
        for deck, seed, n, pod, o in jobs:
            assert len(deck) == 99, len(deck)
            h.write("%d %d %d %g %g %g %g %d %s\n" % (seed, n, pod, o.get("rem", 1), o.get("blk", 1), o.get("thr", 1), o.get("noise", 0), o.get("nseed", 0), ",".join(str(IDS[c]) for c in deck)))
    r = subprocess.run([SIM, f, f + ".bin", str(threads or (auto() if THREADS == "auto" else THREADS))], capture_output=True, text=True)
    if r.returncode: os.replace(f, os.path.join(HERE, "tmp", "crash.txt"))
    if r.returncode: raise RuntimeError("sim %d %s" % (r.returncode, r.stdout[-400:] + r.stderr[-400:]))
    size = os.path.getsize(f + ".bin") if os.path.exists(f + ".bin") else -1
    if size != REC.itemsize * sum(j[2] for j in jobs): raise RuntimeError("incomplete output: %d bytes" % size)
    a = np.fromfile(f + ".bin", REC); os.remove(f); os.remove(f + ".bin")
    out, p = [], 0
    for j in jobs: out.append(a[p:p + j[2]]); p += j[2]
    return out
def wv(r):
    w = r["win"].astype(float)
    return np.where(w > 0, np.clip((16 - np.maximum(w, 8)) / 8, 0, 1), 0) * 100
def stat(r):
    w = r["win"]
    return dict(W=wv(r).mean(), w10=((w > 0) & (w <= 10)).mean() * 100, w12=((w > 0) & (w <= 12)).mean() * 100, w15=((w > 0) & (w <= 15)).mean() * 100, die=(r["dead"] > 0).mean() * 100)
