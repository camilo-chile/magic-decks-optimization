"""The seats that nobody defends (open_seats.py) against every credible outside card, and the blocks for the jobs with fewer cards than the sweep asks.
python data/model/simulators/close/contest.py <deck> <threads>   from the project root -> close/contest-<deck>.json"""
import json,os,sys,time,collections
D,TH=sys.argv[1],sys.argv[2]; ROOT=os.getcwd(); H=ROOT+"/data/model/simulators/close"; sys.path.insert(0,H); sys.path.insert(0,ROOT+"/scripts")
import open_seats as O, check_verdicts as cv
slug=O.D[D]; seats,j=O.open_seats(D); p=cv.paths(slug); X={cv.key(k):v.get("verdict") for k,v in cv.read_json(p["list"].with_name(slug+".expert.json"))["cards"].items()}
real={cv.key(c["name"]):(c.get("edhrec") or {}).get("inclusion") or 0 for c in cv.read_json(p["pool"])["cards"]}
reasons=cv.read_json(p["reasons"])["cards"]; deck=cv.read_list(p["list"])
import sync_taken as T; gone=T.taken(slug)
best=collections.defaultdict(lambda:-9.0)
for st in("one","two"):
    seen={}
    for k,v in j[st].items(): c=k.split("|")[1]; seen[c]=max(seen.get(c,-9),v["d"])
    best.update(seen)
sys.argv=["x",D,TH]; import recheck_final as F
low={cv.key(c):c for c in F.N}; full=lambda c: low.get(cv.key(c),c)
facts={cv.key(c["name"]):c for c in cv.read_json(p["pool"])["cards"]}; land=lambda c:"Land" in (facts.get(cv.key(c),{}).get("type_line") or "").split(" // ")[0]
def multi(V,n,seed):  # V: [[(out, in), ...], ...]
    if D=="ezio":
        N=[F.fold(c) for c in F.N]; B,r=F.compare(N,{str(k):[(F.N.index(o),F.fold(i)) for o,i in v] for k,v in enumerate(V)},n,seed,log=lambda *a:None)
        return [dict(d=F.rnd(x["d"]),ci=[F.rnd(x["lo"]),F.rnd(x["hi"])],pods={q:F.rnd(v) for q,v in x["pods"].items()},games=5*n) for x in(r[str(k)] for k in range(len(V)))]
    if D=="azula":
        r=F.cmp(F.N,[(f"v{k}",[o for o,_ in v],[i for _,i in v]) for k,v in enumerate(V)],n,seed,(),threads=int(TH))
        return [dict(d=F.rnd(x["d"]),ci=[F.rnd(x["lo"]),F.rnd(x["hi"])],pods={q:F.rnd(y["d"]) for q,y in x["pods"].items()},games=5*n) for x in(r[f"v{k}"] for k in range(len(V)))]
    L=[]
    for v in V:
        x=list(F.N)
        for o,i in v: x[x.index(o)]=i
        L.append(x)
    if D=="toph": return [dict(d=F.rnd(r["delta_W"]),ci=[F.rnd(v) for v in r["ci99"]],pods=dict(zip(("wide","mid","control","friends"),map(F.rnd,r["pods"]))),games=r["games"]) for r in F.many(L,seed,n)]
    J={}
    for k,x in enumerate(L): F.cnt[0]+=1; J[str(k)]=F.w(x,f"decks/fin/c{F.cnt[0]}.txt")
    t=f"con_{seed}_{n}"; r=F.batchw(t,"decks/fin_N.txt",J,n,seed); os.remove(os.path.join("work",t+".json"))
    return [dict(d=F.rnd(r[str(k)]["W"][0]),ci=[F.rnd(r[str(k)]["W"][0]-2.576*r[str(k)]["W"][1]),F.rnd(r[str(k)]["W"][0]+2.576*r[str(k)]["W"][1])],pods={q:F.rnd(r[str(k)][q][0]) for q in("wide","mid","control","friends")},games=5*n) for k in range(len(L))]
if __name__=="__main__":
    say=lambda *a:print(time.strftime("%H:%M:%S"),D,*a,flush=True); out={"open":[list(s) for s in seats],"one":{},"two":{},"blocks":{}}; f=f"{H}/contest-{D}.json"
    sv=lambda:json.dump(out,open(f,"w",encoding="utf-8"),ensure_ascii=False,indent=1); t0=time.time()
    cred=[c for c in best if (X.get(cv.key(c)) in("in","close") or real.get(cv.key(c),0)>=cv.MIN_REAL)]
    sp=sorted((c for c in cred if not land(c)),key=lambda c:-best[c])[:20]; ld=sorted((c for c in cred if land(c)),key=lambda c:-best[c])[:6]
    cheap=[o for pr,o,_ in seats if pr>-0.8]; V=[(o,c) for o in cheap for c in (ld if land(o) else sp)]
    say("open seats",cheap,"cards",len(sp),len(ld),"swaps",len(V))
    for k in range(0,len(V),40):
        q=V[k:k+40]
        for v,r in zip(q,multi([[v] for v in q],1500,51000000)): out["one"]["|".join(v)]=r
        sv(); d=k+len(q); say("one",f"{d}/{len(V)}","ETA",round((time.time()-t0)/d*(len(V)-d)),"s")
    top=[tuple(k.split("|")) for k,r in sorted(out["one"].items(),key=lambda t:-t[1]["d"]) if r["d"]>=0.25][:20]
    if top:
        for v,r in zip(top,multi([[v] for v in top],8000,52000000)): out["two"]["|".join(v)]=r
        sv()
        for v,r in sorted(out["two"].items(),key=lambda t:-t[1]["d"]): say("TWO","(taken)" if cv.key(v.split("|")[1]) in gone else "(free)",v,r["d"],r["ci"],r["pods"],"expert",X.get(cv.key(v.split("|")[1])),round(real.get(cv.key(v.split("|")[1]),0),2))
    G=collections.defaultdict(list)
    for n,r in reasons.items():
        ds={cv.key(d) for d in r.get("doers") or []}
        if type(r.get("needed")) is int and len(ds)<r["needed"] and not land(n): G[(r["needed"],len(ds),tuple(sorted(ds)))].append(n)
    B=[]; meta=[]
    for (need,has,ds),cs in G.items():
        k=need-has; cs=sorted((c for c in cs if best[c]>-9 and cv.key(c) not in gone),key=lambda c:-best[c])[:k]; so=[o for _,o,_ in seats if cv.key(o) not in ds and not land(o)][:k]
        if len(cs)==k==len(so): B.append(list(zip(so,cs))); meta.append((need,has,sorted(ds)))
    if B:
        for b,m,r in zip(B,meta,multi(B,8000,53000000)): out["blocks"][" + ".join(c for _,c in b)]=dict(r,out=[o for o,_ in b],needed=m[0],has=m[1],doers=m[2]); say("BLOCK",m[0],m[1],b,r["d"],r["ci"],r["pods"])
    out["done"]=time.strftime("%H:%M"); sv(); say("END")
