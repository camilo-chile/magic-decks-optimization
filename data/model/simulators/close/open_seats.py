"""Seats of each final list that nobody defends (owner's proof at the table, real decks, blind expert), cheapest first."""
import json,re,sys
sys.path.insert(0,"scripts"); import check_verdicts as cv
D={"toph":"toph-the-first-metalbender","ezio":"ezio-auditore-da-firenze","azula":"fire-lord-azula","kilo":"spanish-deck"}
weakly=lambda f,o: re.fullmatch(r"(the blind expert says close[^;]*)?",f(o,"") or "") is not None  # only a "close" protects it, not enough against another "close" or "in"
def open_seats(d):
    s=D[d]; pool=cv.read_json(cv.paths(s)["pool"]); f=cv.seat_defence(s,pool)
    X={cv.key(k):v.get("verdict") for k,v in cv.read_json(cv.paths(s)["list"].with_name(s+".expert.json"))["cards"].items()}
    try: j=json.load(open(f"data/model/simulators/close/fin-{d}.json",encoding="utf-8"))
    except FileNotFoundError: return [],{}
    price={k.split("|")[0]:(v["d"],k.split("|")[1]) for k,v in j["seats"].items()}
    return sorted(((p,o,X.get(cv.key(o))) for o,(p,r) in price.items() if weakly(f,o)),reverse=True),j
if __name__=="__main__":
    for d in D:
        o,j=open_seats(d); print("==",d,len(o),"of",len(j.get("seats",{}))); [print("   ",*x) for x in o[:16]]
