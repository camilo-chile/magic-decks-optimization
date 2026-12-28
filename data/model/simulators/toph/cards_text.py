import json, sys
from lib import *
o=json.load(open(os.path.join(HERE,'oracle.json'),encoding='utf-8'))
v=json.load(open(P("decks/phase2/iter35/toph-the-first-metalbender.verdicts.json"),encoding='utf-8'))
ser=[k for k,x in v["out"].items() if x.get("class")=="serious"]
RAISED=["Raucous Audience","Sparring Dummy","Viewpoint Synchronization","Faithless Looting","Wrenn's Resolve","Seed of Hope","Say Its Name","Citanul Hierophants","Trusty Boomerang","Angel of the Ruins","Orchard Strider","Curious Farm Animals","Eivor, Wolf-Kissed","Kindly Customer","Pentad Prism","Water Tribe Rallier","Drill Too Deep","Lava Coil","Lightning Strike","Path of Ancestry","Thriving Grove","Thriving Heath","Thriving Bluff","Temple of Triumph","Mossfire Valley","Blossoming Sands"]
if __name__=="__main__":
    names=sorted(set(read(CUR))|set(ser)|set(RAISED))
    hist=set(); 
    for p in HIST.values(): hist|=set(read(p))
    hist|=set(read(IDEAL)); names2=sorted(hist-set(names))
    print(len(ser),"serious; not in cards.h:",[n for n in set(ser)|set(RAISED) if n not in IDS])
    import re
    L=names if sys.argv[1]=="1" else names2
    a,b=int(sys.argv[2]),int(sys.argv[3])
    for n in L[a:b]:
        c=o.get(n)
        if not c: print("??",n); continue
        t=re.sub(r"\([^)]*\)","",c["oracle_text"] or "").replace("\n"," / ")
        print(f"{n} | {c['mana_cost']} | {c['type_line']} {c['power'] or ''}/{c['toughness'] or ''} | {t}")
