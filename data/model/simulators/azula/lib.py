"""Helpers for the drivers: lists, pool, and paired comparisons through sim.exe."""
import subprocess,json,os,re,tempfile,random,sys
H=os.path.dirname(os.path.abspath(__file__)); R=os.path.abspath(H+'/../../../..')
sys.path.insert(0,H)
def norm(n): return re.sub(r' \([A-Za-z0-9]+\) .*$','',n).split(' // ')[0].split(' / ')[0].strip()
def read(f):
    out=[]
    for l in open(f,encoding='utf8'):
        m=re.match(r'(\d+)x? (.+)',l.strip())
        if m: out+= [norm(m[2])]*int(m[1])
    return [c for c in out if c!='Fire Lord Azula']
def write(cards,f):
    from collections import Counter
    with open(f,'w',encoding='utf8') as h:
        h.write('// Commander\n1 Fire Lord Azula\n\n// Main\n')
        for c,n in sorted(Counter(cards).items()): h.write(f'{n} {c}\n')
MODEL={}
for l in subprocess.run([H+'/azsim.exe','names'],capture_output=True,cwd=H).stdout.decode('utf8').splitlines():
    i,n,mv,p,t,ty=l.split('|')
    if n!='-land-' and not n.startswith('token'): MODEL[n]=int(ty)
BASIC={'Island','Swamp','Mountain','Snow-Covered Swamp'}
LAND={n for n,t in MODEL.items() if t&512}|BASIC
def cmp(base,variants,n,seed,opts=(),pods=15,threads=3,tune='auto'):
    """variants: list of (name, outs, ins[, optstring]) or (name,'@file'). returns dict name -> result, plus BASE."""
    tag=f'{os.getpid()}_{random.randrange(10**9)}'; b=f'{H}/tmp/b{tag}.txt'; v=f'{H}/tmp/v{tag}.txt'; o=f'{H}/tmp/o{tag}.txt'
    os.makedirs(H+'/tmp',exist_ok=True)
    if isinstance(base,list): write(base,b)
    else: b=base
    with open(v,'w',encoding='utf8') as h:
        for x in variants:
            if len(x)==2: h.write(f'{x[0]} | {x[1]}\n')
            else: h.write(f"{x[0]} | {'; '.join(x[1])} | {'; '.join(x[2])} | {x[3] if len(x)>3 else ''}\n")
    a=[os.environ.get('AZEXE',H+'/azsim.exe'),'cmp',b,v,'-n',str(n),'-s',str(seed),'-t',str(threads),'-p',str(pods),'-o',o]
    if tune=='auto': tune=H+'/tune.txt' if os.path.exists(H+'/tune.txt') and os.path.getsize(H+'/tune.txt')>0 else None
    if tune: a+=['-T',tune]
    for k in opts: a+=['-k',''.join(x if ord(x)<128 else ''.join(f'%{y:02x}' for y in x.encode('utf8')) for x in k)] # accents cannot pass through the command line
    r=subprocess.run(a,capture_output=True,cwd=H)
    if r.returncode: raise SystemExit(r.stderr.decode('utf8','replace'))
    res={}
    for l in open(o,encoding='utf8'):
        d=json.loads(l); res[d['name']]=d
    for f in (v,o)+((b,) if isinstance(base,list) else ()): os.remove(f)
    return res
def pool():
    P=json.load(open(R+'/data/model/phase2/pool-fire-lord-azula.json',encoding='utf8'))['cards']
    P+=[{**c,'basic':False} for c in json.load(open(H+'/../new-cards-20261226.json',encoding='utf8'))['cards'] if c['name']=='Raven Eagle']
    return {norm(c['name']):c for c in P}
def verdicts(): return json.load(open(R+'/decks/phase2/iter35/fire-lord-azula.verdicts.json',encoding='utf8'))
HIST=lambda k:f'{R}/decks/history/azula-{k}.txt'
