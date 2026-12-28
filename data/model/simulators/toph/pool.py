"""Which cards may be tested, and which copy each one needs. A copy is contested when every copy is in one of the other three decks today."""
import json, glob, re
from lib import *
from cards_text import ser, RAISED
PJ = {c["name"]: c for c in json.load(open(P("data/model/phase2/pool-toph-the-first-metalbender.json"), encoding="utf-8"))["cards"]}
OTHER = {}
for f in glob.glob(P("decks/phase2/*.txt")):
    if "toph" in f: continue
    for l in open(f, encoding="utf-8"):
        m = re.match(r"(\d+)\s+(.+?)(\s+\([A-Z0-9]+\)\s+\S+.*)?$", l.strip())
        if m and not l.startswith("//"): OTHER.setdefault(m.group(2), []).append(os.path.basename(f)[:-4])
def split(n):
    for k in (n, n.split(" // ")[0]):
        if k in OTHER: return OTHER[k]
    return []
def status(n):
    if n in ("Forest", "Mountain", "Plains"): return "free"
    c = PJ.get(n)
    if not c: return "absent"
    return "contested" if c["copies"] - len(split(n)) < 1 else "free"
REV = ("transform", "modal_dfc", "meld", "flip", "reversible_card")
ORA = json.load(open(os.path.join(HERE, "oracle.json"), encoding="utf-8"))
if __name__ == "__main__":
    cur = read(CUR)
    print("files", len(set(sum(OTHER.values(), []))), sorted(set(sum(OTHER.values(), []))))
    print("in list but not free:", [(c, PJ.get(c, {}).get("copies"), split(c)) for c in dict.fromkeys(cur) if status(c) != "free"])
    cand = [c for c in ser + RAISED if c not in cur]
    print("contested:", [(c, split(c)) for c in cand if status(c) == "contested"])
    print("absent:", [c for c in cand if status(c) == "absent"], "reversible:", [c for c in cand if (ORA.get(c) or {}).get("layout") in REV])
    print("serious in list:", [c for c in ser if c in cur], len(cand))
    print("GC:", [c for c in list(dict.fromkeys(cur)) + cand if PJ.get(c, {}).get("game_changer")])
