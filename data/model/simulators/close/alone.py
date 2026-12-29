"""python data/model/simulators/close/alone.py <azula|toph> <threads>, from the project root (update C, the partners of each piece, when a list changes; `check_verdicts.py combos <slug>` names them).
Owner's lesson of iteration 3: every combo piece must help alone. Its partners are replaced by normal free cards, then the piece itself by a normal free card. Positive = the piece is better than a normal card without its combo."""
import sys,os,json; H=os.path.dirname(os.path.abspath(__file__)); D=sys.argv[1]; TH=sys.argv[2] if len(sys.argv)>2 else "4"; sys.path.insert(0,H); sys.argv=["x",D,TH]
import recheck_final as F
C={"azula":{"Archmage Emeritus":["Return the Favor"],"Dualcaster Mage":["Snap"],"Snap":["Dualcaster Mage"],"Return the Favor":["Storm-Kiln Artist","Archmage Emeritus","Narset's Reversal"],"Frantic Search":["Narset's Reversal"],"Turnabout":["Narset's Reversal"],"Narset's Reversal":["Frantic Search","Turnabout","Storm-Kiln Artist","Return the Favor"],"Storm-Kiln Artist":["Narset's Reversal","Return the Favor"]},
 "toph":{"Ashaya, Soul of the Wild":["Bumi, Unleashed","Goblin Bombardment","Zuran Orb"],"Bumi, Unleashed":["Ashaya, Soul of the Wild"],"Goblin Bombardment":["Ashaya, Soul of the Wild","Toph, Hardheaded Teacher"],"Zuran Orb":["Ashaya, Soul of the Wild","Toph, Hardheaded Teacher"],"Toph, Hardheaded Teacher":["Goblin Bombardment","Zuran Orb"],"Springheart Nantuko":["Lotus Cobra","Tireless Provisioner","Dal R'El, Augment Orphan"],"Dal R'El, Augment Orphan":["Springheart Nantuko"],"Lotus Cobra":["Springheart Nantuko"],"Tireless Provisioner":["Springheart Nantuko"]}}[D]
FILL={"azula":["Cryogen Relic","Notion Rain","Enter the Enigma","Energybending"],"toph":["Tome of Legends","Explore","Abundant Growth"]}[D]; TEST={"azula":["Waterbending Lesson","Glimpse the Cosmos"],"toph":["Titania, Protector of Argoth","Fellwar Stone"]}[D]
N0=list(F.N); n={"azula":7000,"toph":3500}[D]
SL={"azula":"fire-lord-azula","toph":"toph-the-first-metalbender"}[D]; O={}
for x,ps in C.items():
    b=list(N0)
    for p,f in zip(ps,FILL): b[b.index(p)]=f
    F.N[:]=b; r=F.meas([(x,t) for t in TEST],n,83000000)
    O[x]={"without":ps,"replaced_by":FILL[:len(ps)],"rivals":{t:{"delta_W":round(-q["d"],2),"ci99":[round(-q["ci"][1],2),round(-q["ci"][0],2)]} for t,q in zip(TEST,r)},"games":r[0]["games"]}
    print(D,x,"without",ps,O[x]["rivals"],flush=True)
json.dump({"note":"Each combo piece without its partners (normal free cards in their seats) against a normal free card in its own seat, whole deck. delta_W > 0: the piece is better than the normal card. Owner's rule of 2026-12-28: a piece under -0.50 on average leaves.","measured":"2026-12-28","cards":O},open(f"{F.R}/decks/phase2/optimal/{SL}.combo-alone.json","w",encoding="utf-8"),ensure_ascii=False,indent=1)
