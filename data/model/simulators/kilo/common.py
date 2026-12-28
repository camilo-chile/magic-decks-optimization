"""Shared data of the screens: cards by role, availability, job runner in parts with a resumable result file."""
import json,re,os,time
from runsim import runsim,D
pool=json.load(open(os.path.join(D,'pool.json'),encoding='utf8')); src=open(os.path.join(D,'cards.h'),encoding='utf8').read()
rows=re.findall(r'X\((\w+),"([^"]+)","([^"]*)",([^,]+),',src); TYPE={n:t for _,n,_,t in rows}
def read(p):
    r=[]
    for l in open(os.path.join(D,p),encoding='utf8'):
        l=l.strip()
        if l[:1].isdigit():
            q,n=l.split(' ',1); n=n.split(' (')[0]
            if n!='Kilo, Apogee Mind': r+=[n]*int(q)
    return r
island=lambda n:'LAND' in TYPE.get(n,'')
# removal role, protected by the failed gate: spot removal, wipes and Lux Cannon
removal=lambda n:'REM' in TYPE.get(n,'') or 'WIPE' in TYPE.get(n,'') or n in('Lux Cannon','Fall of the First Civilization')
def cands(deck): return [n for n in TYPE if n in pool and n not in deck and n not in('Kilo, Apogee Mind','(blank)') and not island(n)]
def batch(tag,deck,jobs,games,seed,part=40,weights='weights.txt'):
    """jobs: {name: (outs, ins)}; appends to work/<tag>.json, skips what is already there"""
    f=os.path.join(D,'work',tag+'.json'); R=json.load(open(f,encoding='utf8')) if os.path.exists(f) else {}
    todo=[n for n in jobs if n not in R]; t0=time.time(); print('pid',os.getpid(),'jobs',len(todo),flush=True)
    for i in range(0,len(todo),part):
        p=todo[i:i+part]; jf=f'work/{tag}.txt'; open(os.path.join(D,jf),'w',encoding='utf8').write('\n'.join(f"{n}|{';'.join(jobs[n][0])}|{';'.join(jobs[n][1])}" for n in p)+'\n')
        r=runsim(deck,games,seed,jf,weights=weights)
        for n in p: R[n]={k:[round(r[n][k]['d'],4),round(r[n][k]['se'],4)] for k in('ALL','wide','mid','control')}
        json.dump(R,open(f,'w',encoding='utf8')); k=min(len(todo),i+part); print(f'{k}/{len(todo)} ETA {(time.time()-t0)/k*(len(todo)-k)/60:.0f} min',flush=True)
    return R
# ---- amendment: W = 0.6 generic + 0.4 friends
from runsim import weighted
import math
KEYS=('W','GEN','friends','wide','mid','control')
def _store(f,R): json.dump(R,open(f,'w',encoding='utf8'))
def _write(tag,jobs,p):
    jf=f'work/{tag}.txt'; open(os.path.join(D,jf),'w',encoding='utf8').write('\n'.join(f"{n}|{jobs[n]}" if isinstance(jobs[n],str) else f"{n}|{';'.join(jobs[n][0])}|{';'.join(jobs[n][1])}" for n in p)+'\n'); return jf
def batchw(tag,deck,jobs,games,seed,part=30,weights='weights.txt',extra=(),base=None):
    """like batch(), in the four pods; a job may also be a string '@decks/x.txt'. Resumable. Each value is [delta, standard error]. base: dict that receives the levels of the deck itself"""
    f=os.path.join(D,'work',tag+'.json'); R=json.load(open(f,encoding='utf8')) if os.path.exists(f) else {}; todo=[n for n in jobs if n not in R]; t0=time.time(); print('pid',os.getpid(),tag,'jobs',len(todo),flush=True)
    for i in range(0,len(todo),part):
        p=todo[i:i+part]; r=weighted(deck,games,seed,_write(tag,jobs,p),weights=weights,extra=extra)
        for n in p: R[n]={k:[round(r[n][k]['d'],4),round(r[n][k]['se'],4)] for k in KEYS}; R[n]['lv']={k:{x:round(r[n][k][x],3) for x in('W','w10','w12','w15','dies')} for k in KEYS}
        if base is not None: base.update(r['BASE'])
        _store(f,R); k=min(len(todo),i+part); print(f'{k}/{len(todo)} ETA {(time.time()-t0)/k*(len(todo)-k)/60:.0f} min',flush=True)
    return R
def batchf(tag,deck,jobs,games,seed,part=60):
    """friends' pod only: {job:[delta,se]}"""
    f=os.path.join(D,'work',tag+'.json'); R=json.load(open(f,encoding='utf8')) if os.path.exists(f) else {}; todo=[n for n in jobs if n not in R]; t0=time.time(); print('pid',os.getpid(),tag,'jobs',len(todo),flush=True)
    for i in range(0,len(todo),part):
        p=todo[i:i+part]; r=runsim(deck,games,seed,_write(tag,jobs,p),pod=3)
        for n in p: R[n]=[round(r[n]['friends']['d'],4),round(r[n]['friends']['se'],4)]
        _store(f,R); k=min(len(todo),i+part); print(f'{k}/{len(todo)} ETA {(time.time()-t0)/k*(len(todo)-k)/60:.0f} min',flush=True)
    return R
def comb(g,f): return [round(.6*g[0]+.4*f[0],4),round(math.hypot(.6*g[1],.4*f[1]),4)]
ROLE={}
for r,l in {'rock':"Sol Ring;Arcane Signet;Everflowing Chalice;Pentad Prism;Etherium Sculptor;Enthusiastic Mechanaut;Chromatic Star;Commander's Sphere;Solar Array;Astral Cornucopia;Crystalline Crawler;Empowered Autogenerator;Mind Stone;Relic of Legends;Cloud Key;Barrels of Blasting Jelly;Talisman of Conviction;Burnished Hart",
 'counters':"Inspirit, Flagship Vessel;Uthros Research Craft;Coretapper;Steel Overseer;Surge Conductor;Tekuthal, Inquiry Dominus;Patrolling Peacemaker;Chrome Host Seedshark;Strionic Resonator;Lithoform Engine;Phyrexian Metamorph;Deepglow Skate;Moxite Refinery;Contentious Plan;Thrummingbird;Flux Channeler;Resourceful Defense;Meticulous Excavation;North Pole Patrol;Mindless Automaton;Prologue to Phyresis;Firebender Ascension;Teo, Spirited Glider",
 'draw':"Insight Engine;Jhoira, Weatherlight Captain;Emry, Lurker of the Loch;Thought Monitor;Etched Oracle;Long-Range Sensor;Zuko, Exiled Prince;Tezzeret's Gambit;Experimental Augury;Thirst for Knowledge;Waterbending Lesson;Universal Surveillance;Trophy Mage;Loyal Inventor",
 'finisher':"Darksteel Reactor;Lux Artillery;Titan Forge;Depthshaker Titan;Cyberdrive Awakener;Kappa Cannoneer;Alibou, Ancient Witness;Hangarback Walker;Wake the Past;Threefold Thunderhulk;Golem Foundry;Gavel of the Righteous;Assassin Gauntlet;Hookblade;Embodiment of Fury;Goblin Bombardment;Reckless Fireweaver;Arbaaz Mir;Helm of the Host;Overpowering Attack;Brute Suit;Cobbled Wings;Astral Wingspan;Towering Viewpoint;Escarpment Fortress;Enter the Enigma;Meteor Sword;Evie Frye;Adrestia;Rowdy Snowballers;Cat-Owl;Geyser Leaper;Flexible Waterbender;Katara, Seeking Revenge;Ovalchase Dragster",
 'answer':"Negate;Ripples of Potential;Soul-Guide Lantern;Swan Song;Counterspell;Narset's Reversal;Make a Stand"}.items():
    for c in l.split(';'): ROLE[c]=r
def role(c): return 'removal' if removal(c) else ROLE.get(c,'draw')
