"""Absolute simulator score (W) of the final list and of every earlier list of a deck. python close/levels.py <deck> <threads>, from data/model/simulators -> close/levels-<deck>.json"""
import json,os,sys
D,TH=sys.argv[1],sys.argv[2]; A=sys.argv[:]; H=os.path.abspath("close"); sys.path.insert(0,H); sys.argv=["x",D,TH]; import recheck_final as F
SL={"ezio":"ezio","toph":"toph","azula":"azula","kilo":"kilo"}[D]; HI=f"{F.R}/decks/history/{SL}-"
def rd(f):
    o=[]
    for l in open(f,encoding="utf-8"):
        if l[:1].isdigit(): q,c=l.strip().split(" ",1); o+=[c.split(" (")[0]]*int(q)
    return o[1:]
S={k:rd(f"{HI}{k}.txt") for k in("base","iter1","iter2","iter3") if os.path.exists(f"{HI}{k}.txt")}; assert all(len(v)==99 for v in S.values()),{k:len(v) for k,v in S.items()}
P=("wide","mid","control","friends"); W4=lambda p:0.6*sum(p[q] for q in P[:3])/3+0.4*p["friends"]; n,seed=(int(A[3]) if len(A)>3 else 10000),(int(A[4]) if len(A)>4 else 61000000); out={}
if D=="toph":
    r=F.run([j for d in [F.N]+list(S.values()) for j in F.podjobs(d,seed,n)]); w=[F.wv(x) for x in r]
    for i,k in enumerate(["iter35",*S]): out[k]={q:round(float(w[4*i+a].mean()),2) for a,q in enumerate(P)}
elif D=="ezio":
    from collections import Counter as C
    N=[F.fold(c) for c in F.N]
    def al(d):
        d=[F.fold(c) for c in d]; o=list((C(N)-C(d)).elements()); i=list((C(d)-C(N)).elements()); M=list(N); ch=[]
        for a,b in zip(o,i): k=M.index(a); M[k]=None; ch.append((k,b))
        return ch
    B,r=F.compare(N,{k:al(d) for k,d in S.items()},n,seed,log=None); out["iter35"]={q:round(B[q]["W"],2) for q in P}
    for k,x in r.items(): out[k]={q:round(B[q]["W"]+x["pods"][q],2) for q in P}
elif D=="azula":
    from collections import Counter as C
    N=F.N; H2={k:F.read(f"{HI}{k}.txt") for k in S}
    r=F.cmp(N,[(k,list((C(N)-C(d)).elements()),list((C(d)-C(N)).elements())) for k,d in H2.items()],n,seed,(),threads=int(TH)); b=r["BASE"]; print(str(b)[:500])
    lv={q:(b["pods"][q].get("W") if isinstance(b.get("pods"),dict) else b[q]["W"]) for q in P}; out["iter35"]={q:round(lv[q],2) for q in P}
    for k in S: out[k]={q:round(lv[q]+r[k]["pods"][q]["d"],2) for q in P}
else:
    J={}
    for k,d in S.items(): J[k]=F.w(d,f"decks/fin/level_{k}.txt")
    r=F.batchw(f"level_{seed}_{n}","decks/fin_N.txt",J,n,seed)
    for k in S: out[k]={q:round(r[k]["lv"][q]["W"],2) for q in P}
    k=next(iter(S)); out["iter35"]={q:round(r[k]["lv"][q]["W"]-r[k][q][0],2) for q in P}
for k in out: out[k]["W"]=round(W4(out[k]),2)
json.dump(out,open(f"{H}/levels-{D}{"-"+A[4] if len(A)>4 else ""}.json","w",encoding="utf-8"),indent=1); print(D,{k:v["W"] for k,v in out.items()},"END",flush=True)
