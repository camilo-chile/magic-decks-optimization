"""Wrapper of the engine: paired comparison of whole decks (same seeds), at most 3 threads.
eval_variants(base, {name: [(slot, card), ...]}, games, seed, **opts) -> {name: result}; W in points of a hundred games."""
import subprocess,os,math,time,sys,json,unicodedata,hashlib
H=os.path.dirname(os.path.abspath(__file__)); R=os.path.abspath(os.path.join(H,'../../../..')); PODS=('wide','mid','control','friends'); GEN3=PODS[:3]
# weights of the brief: section 3 (generic pods, plain average) and section 8 (0.6 generic + 0.4 friends)
WT={'wide':.2,'mid':.2,'control':.2,'friends':.4}
fold=lambda n:unicodedata.normalize('NFKD',n.replace('꞉',':')).encode('ascii','ignore').decode()
def load(f): return [l.strip() for l in open(f,encoding='utf-8') if l.strip()][:99]
def save(f,d): open(f,'w',encoding='utf-8',newline='\n').write('\n'.join(d)+'\n')
def run(base,variants,games,seed,start=0,tag='',pods=PODS,**kw):
    k='%d_%d'%(os.getpid(),int(time.time()*1e6)%10**9); b=f'{H}/work/b_{k}.txt'; v=f'{H}/work/v_{k}.txt'; o=f'{H}/work/r_{k}.tsv'
    save(b,base); open(v,'w',encoding='utf-8').write(''.join(f"{i}\t{';'.join(f'{s}:{c}' for s,c in ch)}\n" for i,ch in enumerate(variants.values())))
    a=[H+'/'+os.environ.get('EZEXE','eziosim.exe'),'--deck',b,'--batch',v,'--res',o,'--games',str(games),'--seed',str(seed),'--start',str(start),'--threads',os.environ.get('THR','3'),'--pods',''.join(str(PODS.index(p)) for p in pods)]
    for x,y in kw.items(): a+=['--'+x,str(y)]
    subprocess.run(a,check=True)
    names=list(variants); out={n:{} for n in names}; bs={}
    for l in open(o,encoding='utf-8'):
        f=l.rstrip('\n').split('\t'); p=PODS[int(f[1])]
        if f[0]=='#base': x=list(map(float,f[3:])); bs[p]=dict(W=x[0],w10=100*x[1],w12=100*x[2],w15=100*x[3],dead=100*x[4],combo=100*x[5],v=x[6]-x[0]**2)
        else: out[names[int(f[0])]][p]=(int(f[2]),float(f[3]),float(f[4]))
    # a run cut from outside must never pass for a result: every pod and variant present, with all its games
    assert set(bs)==set(pods) and all(set(out[n])==set(pods) and all(out[n][p][0]==games for p in pods) for n in names),'incomplete run '+o
    for x in(b,v,o): os.remove(x)
    return bs,out
class Acc:
    """accumulates (n, mean, mean square) per pod"""
    def __init__(s): s.d={}
    def add(s,r):
        for p in r: n,m,q=r[p]; a=s.d.setdefault(p,[0,0.,0.]); a[0]+=n;a[1]+=n*m;a[2]+=n*q
    def pod(s,p): n,a,q=s.d[p]; m=a/n; return m,max(q/n-m*m,1e-9)/n
    def res(s,z=2.576):
        P=[p for p in PODS if p in s.d]; x=[s.pod(p) for p in P]; t=sum(WT[p] for p in P); w=[WT[p]/t for p in P]; m=sum(a*k for (a,_),k in zip(x,w)); se=math.sqrt(sum(b*k*k for (_,b),k in zip(x,w)))
        return dict(d=m,se=se,lo=m-z*se,hi=m+z*se,pods={p:x[i][0] for i,p in enumerate(P)},pse={p:math.sqrt(x[i][1]) for i,p in enumerate(P)},games=sum(s.d[p][0] for p in P),n={p:s.d[p][0] for p in P})
def compare(base,variants,games,seed,chunk=20000,log=None,pods=PODS,**kw):
    """games per generic pod; twice as many in the friends' pod (its weight is double)"""
    if os.environ.get("SC") and "friends" in pods and len(pods)>1: games=max(20,int(games*float(os.environ["SC"])))  # dry runs of the scripts only
    if 'friends' in pods and len(pods)>1:
        g=tuple(p for p in pods if p!='friends'); B,r=compare(base,variants,games,seed,chunk,log,g,**kw); B2,r2=compare(base,variants,2*games,seed,chunk,log,('friends',),**kw)
        return {**B,**B2},{n:merge(r[n],r2[n]) for n in variants}
    A={n:Acc() for n in variants}; done=0; B=None; t0=time.time()
    while done<games:
        g=min(chunk,games-done); bs,o=run(base,variants,g,seed,start=done,pods=pods,**kw); done+=g
        for n in variants: A[n].add(o[n])
        if B is None: B={p:dict(bs[p],n=g) for p in pods}
        else:
            for p in pods:
                N=B[p]['n']
                for x in bs[p]: B[p][x]=(B[p][x]*N+bs[p][x]*g)/(N+g)
                B[p]['n']=N+g
        if log: print(f'{time.strftime("%H:%M:%S")} {log} {done}/{games} ETA {(time.time()-t0)/done*(games-done):.0f}s',flush=True)
    return B,{n:A[n].res() for n in A}
def merge(a,b,z=2.576):
    """join the results of different pods of one variant (for example a stored generic result and a new friends' one)"""
    m={**a['pods'],**b['pods']}; e={**a['pse'],**b['pse']}; n={**a.get('n',{p:a['games']//len(a['pods']) for p in a['pods']}),**b.get('n',{p:b['games']//len(b['pods']) for p in b['pods']})}; t=sum(WT[p] for p in m)
    d=sum(m[p]*WT[p] for p in m)/t; se=math.sqrt(sum((e[p]*WT[p]/t)**2 for p in m)); return dict(d=d,se=se,lo=d-z*se,hi=d+z*se,pods=m,pse=e,games=sum(n.values()),n=n)
def avg(B): return {k:sum(B[p][k]*WT[p] for p in B)/sum(WT[p] for p in B) for k in('W','w10','w12','w15','dead','combo')}
def fmt(r): return f"{r['d']:+.2f} [{r['lo']:+.2f},{r['hi']:+.2f}] pods "+' '.join(f"{r['pods'][p]:+.2f}" for p in PODS if p in r['pods'])+f" n={r['games']}"
def rep(base,out_in):
    """variant from a list of (card out, card in): keeps the slot"""
    used=set(); ch=[]
    for o,i in out_in:
        s=next(k for k,c in enumerate(base) if c==fold(o) and k not in used); used.add(s); ch.append((s,fold(i)))
    return ch
