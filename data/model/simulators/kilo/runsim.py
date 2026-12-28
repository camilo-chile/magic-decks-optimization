"""Runs kilosim.exe and refuses incomplete output: exit code 0, every row present, every row with the asked number of games. Retries once, then stops."""
import subprocess,os
D=os.path.dirname(os.path.abspath(__file__))
def runsim(deck,games,seed,jobs=None,weights='weights.txt',threads=int(os.environ.get('KILO_THREADS','3')),exe='kilosim_run.exe',extra=(),pod=None):
    """pod=None: the three generic pods (key ALL = their mean); pod=3: only the friends' pod (key friends)"""
    if pod is not None: extra=(*extra,'--pod',pod)
    per=4 if pod is None else 1
    c=[os.path.join(D,exe),'--deck',deck,'--games',str(games),'--seed',str(seed),'--threads',str(threads),'--weights',weights,*map(str,extra)]
    names=['BASE']
    if jobs:
        names+=[l.split('|')[0] for l in open(os.path.join(D,jobs),encoding='utf8') if l.strip() and l[0]!='#']; c+=['--jobs',jobs]
    for att in range(2):
        r=subprocess.run(c,capture_output=True,text=True,encoding='utf8',cwd=D); rows={}; n=0
        for l in r.stdout.splitlines():
            p=l.split('\t')
            if len(p)==11 and p[0]!='name':
                want=games*3 if p[1]=='ALL' else games
                if int(p[2])==want: rows.setdefault(p[0],{})[p[1]]=dict(W=float(p[3]),w10=float(p[4]),w12=float(p[5]),w15=float(p[6]),dies=float(p[7]),combo=float(p[8]),d=float(p[9]),se=float(p[10])); n+=1
        if r.returncode==0 and n==per*len(names) and set(rows)==set(names): return rows
        print(f'INCOMPLETE RUN (exit {r.returncode}, {n} of {per*len(names)} rows) {r.stderr[:300]}',flush=True)
    raise SystemExit('stopped: incomplete output twice')

import math
POD4=('wide','mid','control','friends')
def weighted(deck,games,seed,jobs=None,**k):
    """W of the amendment: 0.6 x mean of the generic pods + 0.4 x friends' pod, which gets twice the games of one generic pod. Keys: W, GEN and the four pods."""
    a=runsim(deck,games,seed,jobs,**k); b=runsim(deck,2*games,seed,jobs,pod=3,**k); R={}
    for n in a:
        g,f=a[n]['ALL'],b[n]['friends']; w={x:.6*g[x]+.4*f[x] for x in('W','w10','w12','w15','dies','combo','d')}; w['se']=math.hypot(.6*g['se'],.4*f['se']); R[n]=dict(W=w,GEN=g,friends=f,**{p:a[n][p] for p in POD4[:3]})
    return R
