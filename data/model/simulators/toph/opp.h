#pragma once
#include "value.h"
// Opponents: development, engines, commander, combo turns, removal, wipes, attacks; and our answers in their turns.
// index: 0 wide boards, 1 midrange, 2 control
// index 3 to 6: the friends' four commanders (3 Krenko, 4 Ghyrson, 5 Niv-Mizzet, 6 Teval): the shared table of the four decks (kilo/README.md), translated to the units of this engine in README.md
static const double REMR[7]={.055,.095,.145,.092,.038,.100,.052}, SWP[7]={.015,.030,.060,.029,.014,.015,.015}, CTR[7]={.010,.025,.075,0,.045,.009,.009}, AGG[7]={.62,.60,.48,.36,.26,.52,.46}, ANS[7]={.04,.08,.14,.05,.12,.08,.05}, ENGR[7]={.13,.16,.21,.10,.07,.07,.10}, CMB[7]={.028,.042,.058,.030,.019,.022,.035};
static const double OTHST[7]={.14,.14,.22,.12,.30,.20,.12}; // the chance that this opponent stops another one's combo turn
// generic pods: one combo or engine deck in seven (wide one in twenty, control one in five) wins through its graveyard: recursion loops, reanimation, Underworld Breach and the like
static const double OVER[4]={.5,0,.2,.1}, GRAVE[7]={.05,.15,.20,.05,0,.05,.6}, ARTS[4]={.24,.60,.40,.43}; // friends: combo turns that are an overrun, that use the graveyard; share of their removal that hits artifacts and enchantments
// hate pieces: about two in the 99 of an average deck of the table, 1.5 cards seen a turn
static const double GROW[7]={.35,.55,.20,0,0,0,0};
static const double STX[7]={.020,.030,.035,0,0,0,0};
static Cost KC(const State&s,int id){Cost c=K[id].c;c.g+=stax(s);return c;}
static double risk(const State&s);
static bool castable(const State&s,const Cost&c,int extra=0){Units U;build(s,U);return can(U,c,extra);}
static void spend(State&s,int id){handDrop(s,id);toGy(s,id);s.casts++;}
static void teacherTrig(State&s,int id);static int sacLand(State&s);static bool bombFinish(State&s);
static void spendP(State&s,int id){spend(s,id);teacherTrig(s,id);} // cast as protection: Teacher and the like see it too
// 1 damage of Goblin Bombardment: a creature of toughness 1 worth more than a point to a player, else the player closest to death
static void ping(State&s){int a=aimPlayer(s);if(!NOSHOOT&&a>=0&&s.o[a].life>1){SRC=GOBLIN_BOMBARDMENT;Tgt t=bestTarget(s,tC,1);if(t.o>=0&&t.v>1.3&&s.o[t.o].prof!=GHYRSON){kill(s,t);return;}}if(a>=0)hit(s,a,1,false);}
// kinds: 0 destroy a creature, 1 exile, 2 bounce, 3 destroy a noncreature artifact/enchantment, 4 wipe that destroys, 5 other wipe, 6 a spell on the stack (counterspell, answer to a loop)
static bool protect(State&s,int kind,int idx,double val){
 bool cre=idx>=0&&isCr(s.p[idx]);bool tgt=kind<=3||kind==6;int uid=idx>=0?s.p[idx].uid:0;auto log=[&](int id){LOG("      saved by %s\n",K[id].name);};
 if(tgt&&idx>=0&&cre){int h=idxOf(s,HAYSTACK);if(h>=0&&!(s.p[h].fl&TAP)&&kind!=6&&true){Cost c=pc("2");if(castable(s,c)){s.p[h].fl|=TAP;pay(s,c);log(HAYSTACK);return true;}}}
 if(tgt){
  if(inHand(s,DEFLECTING_SWAT)&&(HAS(TOPH)||castable(s,KC(s,DEFLECTING_SWAT)))&&val>=4){if(!HAS(TOPH))pay(s,KC(s,DEFLECTING_SWAT));spendP(s,DEFLECTING_SWAT);log(DEFLECTING_SWAT);if(kind<=2)kill(s,bestTarget(s,tC));else if(kind==3)kill(s,bestTarget(s,tA|tE));return true;}
  if(inHand(s,REDIRECT_LIGHTNING)&&val>=5){Cost a=pc("2R"),b=pc("R");bool ok=false;if(castable(s,a)){pay(s,a);ok=true;}else if(castable(s,b)&&s.life>12){pay(s,b);s.life-=5;ok=true;}if(ok){spendP(s,REDIRECT_LIGHTNING);log(REDIRECT_LIGHTNING);if(kind<=2)kill(s,bestTarget(s,tC));else if(kind==3)kill(s,bestTarget(s,tA|tE));return true;}}
  if(kind!=6&&cre)for(int id:{(int)ENTER_THE_AVATAR_STATE,(int)COLLECTIVE_RESISTANCE,(int)ANGELIC_INTERVENTION})if(inHand(s,id)&&val>=6&&castable(s,KC(s,id))){pay(s,KC(s,id));spendP(s,id);log(id);if(id==ANGELIC_INTERVENTION)counters(s,idxU(s,uid),1);return true;}
  if(kind==0&&cre)for(int id:{(int)ORIGIN_OF_METALBENDING,(int)HORRID_VIGOR})if(inHand(s,id)&&val>=6&&castable(s,KC(s,id))){pay(s,KC(s,id));spendP(s,id);log(id);if(id==ORIGIN_OF_METALBENDING)counters(s,idxU(s,uid),1);return true;}
  if(inHand(s,RETURN_THE_FAVOR)&&val>=6){Cost a=pc("1RR");if(castable(s,a)){pay(s,a);spendP(s,RETURN_THE_FAVOR);log(RETURN_THE_FAVOR);if(kind<=2)kill(s,bestTarget(s,tC));return true;}}
  if(kind!=6&&cre&&inHand(s,AIRBENDERS_REVERSAL)&&val>=8&&castable(s,KC(s,AIRBENDERS_REVERSAL))){pay(s,KC(s,AIRBENDERS_REVERSAL));spendP(s,AIRBENDERS_REVERSAL);log(AIRBENDERS_REVERSAL);int j=idxU(s,uid);if(j>=0){if(s.p[j].id==TOPH){leave(s,j,1);s.tax=std::max(-2,s.tax-2);}else{int id=s.p[j].id;leave(s,j,1);toHand(s,id);}}return true;}
  if(kind==0&&cre&&val>=10&&inHand(s,MAKE_A_STAND)&&castable(s,KC(s,MAKE_A_STAND))){pay(s,KC(s,MAKE_A_STAND));spendP(s,MAKE_A_STAND);log(MAKE_A_STAND);return true;} }
 if((kind==0||kind==4)&&HAS(EARTH_KINGDOM_PROTECTORS)){int b=-1;double v=6;for(int i=0;i<s.np;i++)if((kind==4||i==idx)&&is(s.p[i].id,ALLY)&&s.p[i].id!=EARTH_KINGDOM_PROTECTORS&&isCr(s.p[i])){double x=loseVal(s,i);if(x>v){v=x;b=i;}}if(b>=0){int u=s.p[b].uid;log(EARTH_KINGDOM_PROTECTORS);leave(s,idxOf(s,EARTH_KINGDOM_PROTECTORS),3);if(kind==0)return true;s.spare=u;}}
 if(kind==4&&inHand(s,MAKE_A_STAND)&&val>=8&&castable(s,KC(s,MAKE_A_STAND))){pay(s,KC(s,MAKE_A_STAND));spendP(s,MAKE_A_STAND);log(MAKE_A_STAND);return true;}
 if(kind==4)for(int id:{(int)COLLECTIVE_RESISTANCE,(int)ENTER_THE_AVATAR_STATE,(int)ORIGIN_OF_METALBENDING,(int)HORRID_VIGOR})if(inHand(s,id)&&castable(s,KC(s,id))){int b=-1;double v=6;for(int i=0;i<s.np;i++)if(isCr(s.p[i])&&!(s.p[i].fl&EB)&&!indes(s.p[i].id)){double x=loseVal(s,i);if(x>v){v=x;b=i;}}if(b<0)break;int u=s.p[b].uid;pay(s,KC(s,id));spendP(s,id);log(id);if(id==ORIGIN_OF_METALBENDING)counters(s,idxU(s,u),1);s.spare=u;break;} // one creature survives the wipe
 if((kind==4||kind==5)&&val>=12&&inHand(s,APPA_STEADFAST_GUARDIAN)&&castable(s,KC(s,APPA_STEADFAST_GUARDIAN))){pay(s,KC(s,APPA_STEADFAST_GUARDIAN));handDrop(s,APPA_STEADFAST_GUARDIAN);log(APPA_STEADFAST_GUARDIAN); // the best three come back for {2} each: they wait in hand
  for(int r=0;r<3;r++){int b=-1;double v=3;for(int i=0;i<s.np;i++)if(isCr(s.p[i])&&!(s.p[i].fl&(EB|TOK))){double x=loseVal(s,i);if(x>v){v=x;b=i;}}if(b<0)break;int id=s.p[b].id;leave(s,b,1);if(id==TOPH)s.tax=std::max(-2,s.tax-2);else toHand(s,id);}return false;}
 return false;}
static bool answered(State&s,int key,double val,int uid,int kind){ for(int o=0;o<3;o++){Opp&p=s.o[o];if(p.dead||p.slaved)continue;if(U(s,300+key,s.turn,o)<ANS[p.prof]*G.par.rem){LOG("      opponent %d answers the line\n",o);if(protect(s,6,uid?idxU(s,uid):-1,50))continue;if(uid){int i=idxU(s,uid);if(i>=0)leave(s,i,kind);}return true;}}return false;}
// an unlimited loop: lf land entries, tokArt artifact tokens, art nontoken artifact entries, bomb Goblin Bombardment damage, mana unlimited mana
static bool loopKills(const State&s,bool lf,bool tokArt,bool art,bool bomb){bool prov=HAS(TIRELESS_PROVISIONER),tr=HAS(TIRELESS_TRACKER);tokArt=tokArt||(lf&&(prov||tr));
 return bomb||(lf&&(HAS(SABOTENDER)||HAS(TANNUK_MEMORIAL_ENSIGN)||HAS(VALAKUT_EXPLORATION)))||((tokArt||art)&&HAS(RECKLESS_FIREWEAVER))||(art&&HAS(ARBAAZ_MIR))||(lf&&HAS(OMNATH_LOCUS_OF_RAGE)&&HAS(GOBLIN_BOMBARDMENT))||(lf&&HAS(GOBLIN_BOMBARDMENT)&&(HAS(RAMPAGING_BALOTHS)||HAS(SPRINGHEART_NANTUKO)));}
static void infinite(State&s,bool lf,bool tokArt,bool art,bool bomb,int crit){ s.infDone=true;LOG("   === unlimited loop (landfall %d, artifacts %d, damage %d)\n",lf,tokArt||art,bomb);
 if(answered(s,1,50,crit,0))return;
 bool prov=HAS(TIRELESS_PROVISIONER),tr=HAS(TIRELESS_TRACKER);
 if(loopKills(s,lf,tokArt,art,bomb)){win(s,3);return;}
 if(lf){ if(prov){s.tre=60;} if(prov&&tr){win(s,3);return;} // unlimited mana and Clues: the library is drawn and a drain is found
  if(prov||HAS(LOTUS_COBRA)||HAS(DAL_REL)){ if(tr||HAS(DAL_REL)){draw(s,20);} }
  for(int k=0;k<14&&s.np<110;k++){int i=addP(s,FOREST,TOK,0);if(i>=0)s.p[i].fl|=TAP;}
  if(HAS(RAMPAGING_BALOTHS)||HAS(OMNATH_LOCUS_OF_RAGE)||HAS(TITANIA_PROTECTOR_OF_ARGOTH)||HAS(SPRINGHEART_NANTUKO))s.unlim=1; if(HAS(EARTHBENDER_ASCENSION)){int b=bestAttacker(s);if(b>=0){s.p[b].ctr+=200;s.p[b].fl|=TTR;}} } }
// ---- their development
static void hurt(State&s,int d,const char*w){ if(s.prot||d<=0)return;s.life-=d;LOG("      %s: %d damage to us, life %d\n",w,d,s.life);if(s.life<=0&&!s.won){s.dead=true;s.deadT=s.turn;s.why=1;}}
static void goblins(State&s,Opp&p,int o,int k,bool haste){ // k Goblins, at most 30 bodies; Impact Tremors and Purphoros burn each opponent for each one
 int m=0;for(;m<k&&p.n<30;m++)p.c[p.n++]={1,1,(u8)(OTOK|(haste?0:OSICK)),0};int e=0;for(int i=0;i<p.ne;i++)e+=(p.e[i]&EPING)!=0;if(m)LOG("   opp %d: %d Goblins enter (%d creatures)\n",o,m,p.n);
 if(e&&m){hurt(s,e*m,"Goblins entering");for(int j=0;j<3;j++)if(j!=o&&!s.o[j].dead){s.o[j].life-=e*m;if(s.o[j].life<=0)oppDies(s,j,false);}}}
// Soul-Guide Lantern: {T}, sacrifice it: exile each opponent's graveyard
static bool lantern(State&s){int i=idxOf(s,SOUL_GUIDE_LANTERN);if(i<0||(s.p[i].fl&TAP))return false;for(int j=0;j<3;j++){s.o[j].reN=0;s.o[j].gyT=(i8)(s.turn+1+(int)W(21));}LOG("      Soul-Guide Lantern exiles the graveyards\n");leave(s,i,3);return true;}
static void friendDev(State&s,int o){ Opp&p=s.o[o];int t=s.turn+(int)W(21),f=p.prof;double bk=G.par.blk*(HAS(HEARTBEAT_OF_SPRING)?1.4:1);auto add=[&](Oc c){if(p.n<30){c.f=(u8)((c.f&~OTAP)|OSICK);p.c[p.n++]=c;}};
 if(f==TEVAL){if(p.reN>=2)lantern(s);for(int q=0;q<2&&p.reN>0;q++){Oc c=p.re[--p.reN];add(c);LOG("   opp %d: Teval's graveyard gives back a %d/%d\n",o,c.p,c.t);}}
 bool cast=false;if(!p.cmdIn&&!HAS(DRANNITH_MAGISTRATE)){if(p.cmdWait>0)p.cmdWait--;else if(t>=p.cmdT){p.cmdIn=cast=true;add(f==KRENKO?Oc{3,3,OCMD,0}:f==GHYRSON?Oc{3,2,OCMD,0}:f==NIV?Oc{6,6,OCMD|OFLY,0}:Oc{4,4,OCMD|OFLY,0});LOG("   opp %d casts its commander (%d)\n",o,f);}}
 int nb=0;for(int i=0;i<p.n;i++)nb+=!(p.c[i].f&OTOK); double a=t<2?0:f==KRENKO?(t==2?.55:.6):f==GHYRSON?.45:f==NIV?(t==2?.6:.8):(t==2?.55:.72); if(cast&&t<7)a=0; a=a*(1+.10*std::min(3,(int)p.ne))*bk+(p.burst?.6*bk:0);int cap=f==GHYRSON?6:8;
 for(int q=0;q<2;q++){double r=a-q;if(r<=0||U(s,117+q,t,o)>=r||nb>=cap)continue;int t2=t+1,z=f==KRENKO?(t<=6?2:3):f==GHYRSON?(t<=4?1:2):(t2<=2?2:t2<=4?3:t2<=6?4:5);if(f>=NIV&&U(s,119+q,t,o)<.35)z--;Oc c{(i8)z,(i8)(z+(f==GHYRSON)),0,0};if(U(s,123+q,t,o)<(f==NIV?.15:f==TEVAL?.08:0))c.f|=OFLY;if(U(s,125+q,t,o)<(f==KRENKO?.15:f==GHYRSON?.55:.12))c.f|=OENG;add(c);nb++;}
 if(t>=3&&p.ne<3&&U(s,6,t,o)<ENGR[f]*G.par.thr){double u=U(s,7,t,o),w=U(s,8,t,o);p.e[p.ne++]=(u8)((u<.5?EART:EENC)|(f==KRENKO?(w<.35?EPING:w<.70?EANT:0):0));}
 if(f==KRENKO){ if(t>=2&&U(s,162,t,o)<.15*bk&&!(cast&&t<7))goblins(s,p,o,2,false);if(s.dead||s.won)return;
  int k=-1,l=0;for(int i=0;i<p.n;i++){if(p.c[i].f&OCMD)k=i;else l+=(p.c[i].f&OENG)!=0;} if(k>=0&&(!cast||U(s,160,t,o)<.45)){p.c[k].f|=OTAP;goblins(s,p,o,p.n,l>0&&U(s,163,t,o)<.5);} }
}
static void oppDev(State&s,int o){ Opp&p=s.o[o];int t=s.turn+(int)W(21),pr=p.prof;const double hbt=HAS(HEARTBEAT_OF_SPRING)?1.4:1; // they use the doubled mana too, as far as their cards allow
 double e=std::min(4.0,engStr(p)*G.par.thr);double g=1+.22*e;auto add=[&](int P_,int T_,int f){if(p.n<20){p.c[p.n++]={(i8)P_,(i8)T_,(u8)(f|OSICK),0};}};
 for(int i=0;i<p.n;i++)p.c[i].f&=~(OTAP|OSICK);
 // commanders and big attackers grow (equipment, counters, auras): the large attacker of the brief
 for(int i=0;i<p.n;i++)if((p.c[i].f&OCMD)&&p.c[i].p<12&&U(s,14,t,o)<GROW[pr]*G.par.thr){p.c[i].p+=(i8)(U(s,15,t,o)<.5?2:1);p.c[i].t+=1;if(U(s,16,t,o)<.2)p.c[i].f|=OTRM;}
 if(p.slaved){p.slaved=0;p.plays=0;return;} p.plays=1; double bk=G.par.blk*hbt;
 while(p.xc>0){p.xc--;double u=U(s,1220+p.xc,t,o);int z=std::min(5,2+t/3);if(u<.35)add(z,z,0);else if(u<.5&&p.ne<3)p.e[p.ne++]=u<.43?EART:EENC;} // the cards our removal gave them
 if(pr>=3){friendDev(s,o);return;}
 auto fl=[&](int k,double q){return U(s,20+k,t,o)<q?OFLY:0;};
 if(pr==0){ double lam=t<=1?0:t==2?.6:t==3?1.1:1.5;int n=(int)(lam*g*bk+U(s,1,t,o));int nt=0;for(int i=0;i<p.n;i++)nt+=(p.c[i].f&OTOK)!=0;for(int k=0;k<n&&nt<12;k++,nt++)add(1,1,OTOK|fl(k,.08));if(U(s,2,t,o)<(t<4?0:t<6?.15:.22)*bk)add(5,5,U(s,3,t,o)<.4?OTRM:0); }
 else if(pr==1){ if(p.n<9&&t>=2&&U(s,1,t,o)<std::min(.95,(t==2?.55:.75)*std::min(1.35,g))*bk){int z=t==2?2:t==3?3:t==4?3+(U(s,2,t,o)<.5):4+(int)(U(s,2,t,o)*std::min(4,t-3));int P_=z-(U(s,4,t,o)<.35),T_=z-(U(s,5,t,o)<.35);add(P_,T_,fl(9,.2)|(U(s,3,t,o)<.28?OTRM:0));} }
 else { if(p.n<5&&t>=3&&U(s,1,t,o)<.34*g*bk){bool big=t>=6&&U(s,2,t,o)<.4;add(big?5:1+(int)(U(s,4,t,o)*3),big?5:2+(int)(U(s,5,t,o)*3),fl(9,.3));} }
 if(t>=3&&p.ne+[&]{int n=0;for(int i=0;i<p.n;i++)n+=(p.c[i].f&OENG)!=0;return n;}()<3&&U(s,6,t,o)<ENGR[pr]*G.par.thr*hbt){double u=U(s,7,t,o);if(u<.42)add(2+(U(s,8,t,o)<.4),2+(U(s,9,t,o)<.5),OENG);else if(p.ne<4)p.e[p.ne++]=(u8)((u<.72?EART:EENC)|(U(s,8,t,o)<(pr==0?.45:.08)?EANT:0));}
 if(t>=2&&U(s,12,t,o)<STX[pr]*G.par.thr){double u=U(s,13,t,o);if(u<.5)add(2,2+(u<.25),OSTX);else if(p.ne<4)p.e[p.ne++]=(u8)((u<.75?EART:EENC)|ESTX);}
 if(!p.cmdIn){if(p.cmdWait>0)p.cmdWait--;else if(t>=(pr==2?5:4)&&!HAS(DRANNITH_MAGISTRATE)&&U(s,10,t,o)<.55){p.cmdIn=true;add(pr==1?4:3,pr==2?4:4,OCMD|fl(11,.25));}}
}
// ---- our instants in their turns
static bool pieceInstant(State&s,int types,int tough,bool dry){ // an instant that removes the piece; the cheapest first
 int b=-1,bc=99;for(int i=0;i<s.nh;i++){Rm r;int id=s.hand[i];if(!rmSpec(s,id,r)||!r.inst||!(r.ty&types))continue;if(types==tC&&(tough>r.maxT||r.minP>3))continue;Cost c=KC(s,id);if(id==ALLIES_AT_LAST)c.g=std::max(0,r.cost-1);if(id==LIGHTNING_AXE&&s.nh<2)continue;if(!castable(s,c))continue;if(r.cost<bc){bc=r.cost;b=id;}}
 if(b>=0){if(!dry){Rm r;rmSpec(s,b,r);Cost c=KC(s,b);if(b==ALLIES_AT_LAST)c.g=std::max(0,r.cost-1);if(!(types&tC?false:true)||true){Tgt z;z.o=0;z.eng=false;Rm r0;rmSpec0(s,b,r0);if(!(r0.ty&types)){for(int q=0;q<s.np;q++)if(s.p[q].id==LIQUIMETAL_COATING&&!(s.p[q].fl&TAP)){s.p[q].fl|=TAP;break;}}}pay(s,c);spend(s,b);teacherTrig(s,b);LOG("      %s stops it\n",K[b].name);}return true;}
 if(types&(tA|tE))for(int id:{(int)HAYWIRE_MITE,(int)INSIDIOUS_FUNGUS,(int)CURIOUS_FARM_ANIMALS}){int i=idxOf(s,id);if(i<0)continue;Cost c=pc(id==HAYWIRE_MITE?"G":"2");if(!castable(s,c))continue;if(!dry){pay(s,c);i=idxOf(s,id);if(i>=0)leave(s,i,3);LOG("      %s stops it\n",K[id].name);}return true;}
 return false;}
static bool ourInstantKill(State&s,double minV,double perMana,int o,int needO=-1){ // spend an instant on the best target now if it is worth it
 int b=-1;double bv=0;Tgt bt;for(int i=0;i<s.nh;i++){Rm r;int id=s.hand[i];if(!rmSpec(s,id,r)||!r.inst||id==LIGHTNING_AXE&&s.nh<2)continue;Cost c=KC(s,id);if(id==ALLIES_AT_LAST)c.g=std::max(0,r.cost-1);if(!castable(s,c))continue;Tgt t=bestTarget(s,r.ty,r.maxT,r.minP,r.pge);if(t.o<0)continue;double v=t.v-r.back-perMana*r.cost;if(t.v>=minV&&v>bv){bv=v;b=id;bt=t;}}
 (void)o;(void)needO;if(b<0)return false;Rm r;rmSpec(s,b,r);Cost c=KC(s,b);if(b==ALLIES_AT_LAST)c.g=std::max(0,r.cost-1);pay(s,c);LOG("      %s: ",K[b].name);spend(s,b);teacherTrig(s,b);if(b==LIGHTNING_AXE){int w=s.nh-1;if(w>=0){toGy(s,s.hand[w]);handRm(s,w);}}
 {Rm r0;rmSpec0(s,b,r0);coatTap(s,bt,r0.ty);}int vp=tgtPow(s,bt);if(kill(s,bt))drawback(s,b,bt.o,vp);return true;}
static double comboP(const State&s,int o){const Opp&p=s.o[o];if(p.dead||p.cool>0)return 0;int t=s.turn+(int)W(21);static const double R[16]={0,0,0,0,0,0,.15,.5,1.1,1.5,1.8,2.0,2.2,2.3,2.4,2.4};double x=CMB[p.prof]*R[std::min(15,t)]*(.25+.70*engStr(p))*G.par.thr;if(HAS(DRANNITH_MAGISTRATE))x*=.8;if(HAS(HEARTBEAT_OF_SPRING))x*=1.4;if(p.prof>=3&&t<(p.prof==KRENKO?7:8))x=0;return x;}
static void theirRemoval(State&s,int o){ Opp&p=s.o[o];int t=s.turn+(int)W(21);if(t<2)return;double q=(REMR[p.prof]+(p.burst?.039*p.burst:0))*G.par.rem*(t==2?.5:1)*s.hate*(.85+.15*std::min(3.0,engStr(p))); if(U(s,30,t,o)<q){ double u=U(s,31,t,o);int types;int how=0;bool dmg=false;bool nonland=false;double v=U(s,32,t,o);
   int dT=4;if(p.prof>=3){bool ar=u<ARTS[p.prof-3],red=p.prof<=GHYRSON;types=ar?tA|tE:tC;if(red&&!ar){dmg=v<.80;dT=v<.55?3:5;how=0;}else how=red?(v<.5?2:0):v<.58?0:v<.86?1:v<.95?2:0;}else
   if(u<.55){types=tC;how=v<.55?0:v<.8?1:v<.88?2:0;dmg=v>=.88;}else if(u<.75){types=tA|tE;how=v<.8?0:1;}else if(u<.96){types=7;nonland=true;how=v<.6?0:v<.9?1:2;}else types=8;
   int b1=-1,b2=-1;double v1=1.5,v2=1.0;for(int i=0;i<s.np;i++){const P&x=s.p[i];if(x.fl&WR)continue;bool cr=isCr(x),ar=isArt(x),en=is(x.id,ENC)||is(x.id,PW);bool ok=types==8?true:((types&tC)&&cr)||((types&tA)&&ar)||((types&tE)&&en&&!is(x.id,PW))||(types==7&&en);if(!ok)continue;if(nonland&&isLand(s,x))continue;if(how==0&&indes(x.id))continue;if(dmg&&tg(s,x)>dT)continue;bool hex=false;for(int k=0;k<s.np;k++)if(s.p[k].host==x.uid&&(s.p[k].id==SWIFTFOOT_BOOTS||(s.p[k].id==CHAMPIONS_HELM&&is(x.id,LEG))))hex=true;if(hex)continue;double w=threat(s,i);if(w>v1){v2=v1;b2=b1;v1=w;b1=i;}else if(w>v2){v2=w;b2=i;}}
   int i=b1;double w=v1;if(b2>=0&&U(s,33,t,o)<.25){i=b2;w=v2;}
   if(i>=0){LOG("   opp %d removal at %s (%.1f)\n",o,K[s.p[i].id].name,w);int kind=how==0?(isCr(s.p[i])?0:3):how;int uid=s.p[i].uid;
     // in response: sacrifice it for value
     if(!protect(s,kind,i,w)){i=idxU(s,uid);if(i>=0){if(s.p[i].id==SAKURA_TRIBE_ELDER){leave(s,i,3);fetchBasic(s,true);}else if(isCr(s.p[i])&&HAS(GOBLIN_BOMBARDMENT)){ping(s);i=idxU(s,uid);if(i>=0)leave(s,i,3);}else leave(s,i,how);}}} } }
static double loseVal(const State&s,int i);
static int coatSave(const State&s){if(!HAS(TOPH)||!coatUp(s))return -1;int b=-1;double v=3;for(int i=0;i<s.np;i++){const P&x=s.p[i];if(isLand(s,x)||(x.fl&TOK)||is(x.id,TKN))continue;double y=loseVal(s,i);if(y>v){v=y;b=i;}}return b;}
static void coatUse(State&s,int i){for(int k=0;k<s.np;k++)if(s.p[k].id==LIQUIMETAL_COATING&&!(s.p[k].fl&TAP)){s.p[k].fl|=TAP;s.p[i].fl|=COAT;LOG("      Coating makes %s a land\n",K[s.p[i].id].name);return;}}
static void wipeOurs(State&s,int kind,int sparedArt){if(kind==3){int q=coatSave(s);if(q>=0)coatUse(s,q);} // kind 0 destroy creatures, 1 toughness 4 or less, 2 exile, 3 nonland permanents, 4 artifacts
 int u[130],n=0;bool tophGo=false;for(int pass=0;pass<5;pass++)for(int i=0;i<s.np;i++){const P&x=s.p[i];bool cr=isCr(x),hitIt;if(kind<=2||kind==6)hitIt=cr&&(kind!=1||tg(s,x)<=4)&&(kind!=6||tg(s,x)<=sparedArt);else if(kind==3)hitIt=!isLand(s,x);else hitIt=isArt(x);if(!hitIt||(kind!=2&&(indes(x.id)||(int)x.uid==s.spare)))continue;int ps=x.id==OMNATH_LOCUS_OF_RAGE?1:x.id==TITANIA_PROTECTOR_OF_ARGOTH?4:(x.fl&EB)?3:x.id==TOPH?2:0;if(ps==pass){u[n++]=x.uid;if(ps==2)tophGo=true;}}
 (void)tophGo;(void)sparedArt;bool ste=false;for(int k=0;k<n;k++){int i=idxU(s,u[k]);if(i<0)continue;if(s.p[i].id==SAKURA_TRIBE_ELDER){leave(s,i,3);ste=true;fetchBasic(s,true);continue;}leave(s,i,kind==2?1:0);if(s.won)return;}(void)ste;
 if(!s.ourTurn)for(int i=0;i<s.np;i++)s.p[i].fl&=~COAT;s.spare=0;if(kind==3||kind==4){s.tre=s.clue=s.food=0;} if(kind==1||kind==0||kind==2||kind==3){} }
static double ourBoardLoss(const State&s,int kind,int d=0){double v=0;for(int i=0;i<s.np;i++){const P&x=s.p[i];if(kind<=2||kind==6?(isCr(x)&&(kind!=1||tg(s,x)<=4)&&(kind!=6||tg(s,x)<=d)):kind==3?!isLand(s,x):isArt(x))v+=std::max(0.0,threat(s,i));}return v;}
static void theirWipe(State&s,int o){Opp&p=s.o[o];int t=s.turn+(int)W(21);if(t<4)return;double oth=0,own=0;for(int j=0;j<3;j++)if(!s.o[j].dead)for(int i=0;i<s.o[j].n;i++)(j==o?own:oth)+=tv(s,j,s.o[j].c[i]);double us=0;for(int i=0;i<s.np;i++)if(isCr(s.p[i])&&!(s.p[i].fl&EB))us+=2+.5*pw(s,s.p[i]);double q=SWP[p.prof]*G.par.rem*std::min(1.8,std::max(.3,(oth+us*1.2)/(own*2+12)));
 if(U(s,40,t,o)>=q)return;double u=U(s,41,t,o);int kind=u<.66?0:u<.78?1:u<.87?2:u<.94?3:4;if(p.prof>=3){kind=p.prof==GHYRSON||(p.prof==KRENKO&&u<.48)?4:u>.90?2:0;if(kind==4){int na=0;for(int i=0;i<s.np;i++)na+=isArt(s.p[i]);if(t<5||na<5)return;}}LOG("   opp %d wipes (kind %d)\n",o,kind);
 double val=ourBoardLoss(s,kind);bool safe=false;if(kind==0)safe=protect(s,4,-1,val);else if(kind==1||kind==2)protect(s,5,-1,val);
 if(HAS(GOBLIN_BOMBARDMENT)&&!safe&&kind<=2){int n=0;for(int i=0;i<s.np;i++)n+=isCr(s.p[i]);int a=aimPlayer(s);if(a>=0)hit(s,a,n,false);if(s.won)return;}
 if(!safe)wipeOurs(s,kind,0);EXL=kind==2; for(int j=0;j<3;j++){Opp&x=s.o[j];if(x.dead||(kind==4&&p.prof>=3&&j==o))continue;if(kind!=4)for(int i=x.n-1;i>=0;i--)if(kind!=1||x.c[i].t<=4)oppLose(s,j,i);if(kind>=3)for(int i=x.ne-1;i>=0;i--)if(kind==3||(x.e[i]&EART))oppLoseE(s,j,i);}EXL=false; }
// ---- their attack on us
struct At{int i,p,t;u8 f;};
static thread_local bool CONN=false; // their commander connected with us
static double lifeW(const State&s,double inc){double l=s.life-inc;return (l<=0?8:l<8?2.2:l<16?1.2:l<26?.7:.45)*W(10);}
static void defend(State&s,int o,std::vector<At>&a){ Opp&p=s.o[o];CONN=false;std::sort(a.begin(),a.end(),[](const At&x,const At&y){return x.p>y.p;});
 double inc=0;for(auto&x:a)inc+=x.p; int life0=s.life;
 bool haveCom=HAS(SWORDS_TO_PLOWSHARES);(void)haveCom;
 std::vector<int> used;std::vector<int> killO;std::vector<std::pair<int,int>> dies;std::vector<int> blk(a.size(),-1);double left=inc;
 Cx c=context(s);
 for(size_t q=0;q<a.size();q++){At&x=a[q];double lw=lifeW(s,left);if((p.c[x.i].f&OCMD)&&p.cu+x.p>=21)lw=std::max(lw,8*W(10)); // 21 commander damage
  int b=-1;double bv=.05;for(int i=0;i<s.np;i++){const P&y=s.p[i];if(!isCr(y)||(y.fl&TAP))continue;if(std::find(used.begin(),used.end(),(int)y.uid)!=used.end())continue;int k=kwOf(s,y);if((x.f&OFLY)&&!(k&(FLY|REACH)))continue;double P_=pw(s,y),T_=tg(s,y);bool kills=P_>=x.t||((k&DTH)&&P_>0);bool d=x.p>=T_&&!((k&(FS|DS))&&kills)&&!indes(y.id);double loss=0;if(d){if(y.id==SAKURA_TRIBE_ELDER)loss=-1;else if(y.fl&EB)loss=std::max(-2.0,y.ctr*W(12)*.9-c.VE*.8);else loss=is(y.id,TKN)?bodyV(P_,T_,k,c.H):loseVal(s,i);}
    double prev=(x.f&OTRM)?std::min((double)x.p,std::max(0.0,T_)):x.p; double v=prev*lw+(kills?std::min(8.0,tv(s,o,p.c[x.i])):0)-loss; if(y.id==TOPH&&d)v-=4; if(v>bv){bv=v;b=i;}}
  if(b>=0){blk[q]=s.p[b].uid;used.push_back(s.p[b].uid);const P&y=s.p[b];double T_=tg(s,y);left-=(x.f&OTRM)?std::min((double)x.p,T_):x.p;} }
 // tricks when it would kill us or cost a lot
 auto dmgNow=[&](){double d=0;for(size_t q=0;q<a.size();q++){if(a[q].i<0)continue;if(blk[q]<0)d+=a[q].p;else if(a[q].f&OTRM){int i=idxU(s,blk[q]);if(i>=0)d+=std::max(0.0,a[q].p-tg(s,s.p[i]));}}return d;};
 auto cmdKill=[&](){for(size_t q=0;q<a.size();q++)if(a[q].i>=0&&blk[q]<0&&(p.c[a[q].i].f&OCMD)&&p.cu+a[q].p>=21)return true;return false;};
 for(int g=0;g<3;g++){double d=dmgNow();bool ck=cmdKill();if(d<s.life&&!ck&&!(s.life<18&&d>=6))break;int w=-1;for(size_t q=0;q<a.size();q++)if(a[q].i>=0&&blk[q]<0&&(!ck||(p.c[a[q].i].f&OCMD))&&(w<0||a[q].p>a[w].p))w=(int)q;if(w<0||a[w].p<3)break;
   int bid=-1,bc=99;for(int i=0;i<s.nh;i++){Rm r;int id=s.hand[i];bool rev=id==AIRBENDERS_REVERSAL;if(rev){r={2,tC,99,-99,false,true,0};}else if(!rmSpec(s,id,r)||!r.inst||!(r.ty&tC)||r.maxT<a[w].t||r.minP>a[w].p||(r.pge&&a[w].p<a[w].t))continue;if(id==LIGHTNING_AXE)continue;bool cm=(p.c[a[w].i].f&OCMD)!=0;if(cm&&p.prof==NIV&&multi(id))continue;Cost kc=KC(s,id);if(cm&&p.prof==GHYRSON)kc.g+=2;if(!castable(s,kc))continue;if(r.cost<bc){bc=r.cost;bid=id;}}
   if(bid<0)break;{Cost kc=KC(s,bid);if((p.c[a[w].i].f&OCMD)&&p.prof==GHYRSON)kc.g+=2;pay(s,kc);}spend(s,bid);teacherTrig(s,bid);drawback(s,bid,o,a[w].p);if(s.won)return;LOG("      %s on an attacker %d/%d\n",K[bid].name,a[w].p,a[w].t);killO.push_back(a[w].i);a[w].i=-1; }
 double d=dmgNow();
 if(d>=s.life&&HAS(ZURAN_ORB)&&!cmdKill()){int nl=0;for(int i=0;i<s.np;i++)nl+=isLand(s,s.p[i])&&!(s.p[i].fl&GRP);int cf=idxOf(s,THE_STASIS_COFFIN);bool cof=cf>=0&&!(s.p[cf].fl&TAP)&&castable(s,pc("2"));int need=(int)((d-s.life)/2)+1;if(need<=nl&&(!cof||need<=2))for(int k=0;k<need&&d>=s.life&&HAS(ZURAN_ORB);k++){int i=sacLand(s);if(i<0)break;LOG("      Zuran Orb sacrifices %s to live\n",K[s.p[i].id].name);NOSHOOT=true;leave(s,i,3);NOSHOOT=false;gainLife(s,2);if(s.won)return;d=dmgNow();}}
 if(d>=s.life||cmdKill()){bombFinish(s);if(s.won||p.dead)return;d=dmgNow();}
 if(d>=s.life||cmdKill()){ // chump with everything left was already decided; the Coffin or nothing
   int k=idxOf(s,THE_STASIS_COFFIN);if(k>=0&&!(s.p[k].fl&TAP)&&castable(s,pc("2"))){s.p[k].fl|=TAP;pay(s,pc("2"));k=idxOf(s,THE_STASIS_COFFIN);if(k>=0){s.p[k].fl|=TAP;leave(s,k,1);}s.prot=true;LOG("      The Stasis Coffin in response\n");for(size_t q=0;q<a.size();q++)if(blk[q]<0)a[q].p=0;d=0;} }
 // damage
 for(size_t q=0;q<a.size();q++)if(a[q].i>=0&&blk[q]<0&&a[q].p>0&&(p.c[a[q].i].f&OCMD))CONN=true;
 for(size_t q=0;q<a.size();q++){if(a[q].i<0||blk[q]<0)continue;int i=idxU(s,blk[q]);if(i<0)continue;const P&y=s.p[i];int k=kwOf(s,y);double P_=pw(s,y),T_=tg(s,y);bool kills=P_>=a[q].t||((k&DTH)&&P_>0);bool dd=a[q].p>=T_&&!((k&(FS|DS))&&kills)&&!indes(y.id);if(kills)killO.push_back(a[q].i);if(dd)dies.push_back({(int)y.uid,0});}
 int wi=idxOf(s,WRENN_AND_REALMBREAKER);if(wi>=0&&d>0&&U(s,52,s.turn,o)<.4){int big=0;for(size_t q=0;q<a.size();q++)if(a[q].i>=0&&blk[q]<0)big=std::max(big,a[q].p);if(d<s.life){d-=big;s.p[wi].aux-=big;if(s.p[wi].aux<=0)leave(s,wi,0);}}
 for(size_t q=0;q<a.size();q++)if(a[q].i>=0&&a[q].p>0&&(p.c[a[q].i].f&OCMD)){if(blk[q]<0)p.cu+=(i16)a[q].p;else if(a[q].f&OTRM){int i=idxU(s,blk[q]);if(i>=0)p.cu+=(i16)std::max(0.0,a[q].p-tg(s,s.p[i]));}}
 s.life-=(int)d; if(p.cu>=21)s.life=std::min(s.life,0); if(!a.empty())LOG("   opp %d attacks us with %d (%.0f damage in): life %d -> %d\n",o,(int)a.size(),d,life0,s.life);
 if(s.life<=0){s.dead=true;s.deadT=s.turn;s.why=1;return;}
 struct NS{NS(){NOSHOOT=true;}~NS(){NOSHOOT=false;}}ns;
 for(auto&x:dies){int i=idxU(s,x.first);if(i<0)continue;if(s.p[i].id==SAKURA_TRIBE_ELDER){leave(s,i,3);fetchBasic(s,true);}else if(HAS(GOBLIN_BOMBARDMENT)){ping(s);if(s.won)return;i=idxU(s,x.first);if(i>=0)leave(s,i,3);}else leave(s,i,0);if(s.won)return;}
 std::sort(killO.begin(),killO.end());for(int k=(int)killO.size()-1;k>=0;k--)if(killO[k]<p.n)oppLose(s,o,killO[k]);
}
// d damage to any target: the best creature it kills, ours or another opponent's, else a face (3 = us, -1 = at random)
static void burnAny(State&s,int o,int d,int salt,int fc){ int t=s.turn+(int)W(21),b=-1;double x=3.0;for(int i=0;i<s.np&&!s.prot;i++){const P&y=s.p[i];if(!isCr(y)||(y.fl&WR)||tg(s,y)>d||indes(y.id))continue;bool hex=false;for(int k=0;k<s.np;k++)if(s.p[k].host==y.uid&&(s.p[k].id==SWIFTFOOT_BOOTS||(s.p[k].id==CHAMPIONS_HELM&&is(y.id,LEG))))hex=true;if(hex)continue;double z=threat(s,i);if(z>x){x=z;b=i;}}
 double w[4]={0,0,0,0},tot=0;int bi[3]={-1,-1,-1};for(int j=0;j<3;j++)if(j!=o&&!s.o[j].dead){double m=1.0;for(int i=0;i<s.o[j].n;i++){const Oc&c=s.o[j].c[i];if(c.t>d||(c.f&OTOK)||((c.f&OCMD)&&s.o[j].prof==GHYRSON&&U(s,170+salt,t,o)<.4))continue;double y=tv(s,j,c);if(y>m){m=y;bi[j]=i;}}if(bi[j]>=0)w[j]=1;tot+=w[j];} if(b>=0)w[3]=s.hate;tot+=w[3];
 if(tot>0){double u=U(s,180+salt,t,o)*tot;int v=3;for(int j=0;j<4;j++){if(w[j]>0&&u<w[j]){v=j;break;}u-=w[j];}if(v<3){if(bi[v]>=0)oppLose(s,v,bi[v]);return;}if(b<0)return;
  int uid=s.p[b].uid;LOG("   opp %d burns %s for %d (%.1f)\n",o,K[s.p[b].id].name,d,x);if(protect(s,0,b,x))return;b=idxU(s,uid);if(b<0)return;if(s.p[b].id==SAKURA_TRIBE_ELDER){leave(s,b,3);fetchBasic(s,true);}else if(HAS(GOBLIN_BOMBARDMENT)){ping(s);if(s.won)return;b=idxU(s,uid);if(b>=0)leave(s,b,3);}else leave(s,b,0);return;}
 if(fc<0){double k=s.prot?0:s.hate,sum=k;for(int j=0;j<3;j++)sum+=j!=o&&!s.o[j].dead;double u=U(s,200+salt,t,o)*sum;fc=3;for(int j=0;j<3;j++)if(j!=o&&!s.o[j].dead){if(u<1){fc=j;break;}u-=1;}if(fc==3&&s.prot)return;} if(fc==3)hurt(s,d,"burn");else if(!s.o[fc].dead){s.o[fc].life-=d;if(s.o[fc].life<=0)oppDies(s,fc,false);}}
// Ghyrson: every 1 damage becomes 3
static void pings(State&s,int o){ Opp&p=s.o[o];int t=s.turn+(int)W(21),d=p.cmdIn?3:1,n=0;double rm=G.par.rem;for(int i=0,k=0;i<p.n&&k<4;i++)if((p.c[i].f&OENG)&&!(p.c[i].f&OSICK)){n+=U(s,190+k,t,o)<.7*rm;k++;}n+=t>=3&&U(s,195,t,o)<.3*rm;n=std::min(n,3);for(int q=0;q<n&&!s.won&&!s.dead;q++)burnAny(s,o,d,q,-1);if(s.won||s.dead||p.dead)return;
 if(t>=2&&p.sw<1&&U(s,102,t,o)<.07*rm*(1+.09*std::min(4.0,engStr(p)))*(t==2?.5:1))p.sw++;
 if(p.sw){double v=ourBoardLoss(s,6,d),x=0;for(int j=0;j<3;j++)if(j!=o&&!s.o[j].dead)for(int i=0;i<s.o[j].n;i++)if(s.o[j].c[i].t<=d)x+=tv(s,j,s.o[j].c[i]);if(v+x<5||U(s,196,t,o)>.7)return;p.sw--;LOG("   opp %d: %d damage to each creature of the others\n",o,d);if(!protect(s,4,-1,v))wipeOurs(s,6,d);for(int j=0;j<3;j++)if(j!=o&&!s.o[j].dead)for(int i=s.o[j].n-1;i>=0;i--)if(s.o[j].c[i].t<=d)oppLose(s,j,i);}}
// Niv-Mizzet connects: X damage, X life, X cards (about X/2 useful ones, next turn)
static void nivHits(State&s,int o,int tar){Opp&p=s.o[o];int n=0;for(int i=0;i<p.n;i++)n+=!(p.c[i].f&(OCMD|OTOK));int X=std::max(3,std::min(7,2+n/2+p.ne/2));p.life+=X;p.burst=(i8)X;LOG("   opp %d: Niv-Mizzet connects, X=%d\n",o,X);burnAny(s,o,X,5,tar);}
static void overrun(State&s,int o){ // half of Krenko's combo turns: everybody attacks with +3/+3 and trample
 Opp&p=s.o[o];int t=s.turn+(int)W(21);std::vector<At> a;for(int i=0;i<p.n;i++){Oc&c=p.c[i];if(c.f&(OTAP|OSICK))continue;c.f|=OTAP;a.push_back({i,c.p+3,c.t+3,(u8)(c.f|OTRM)});}if(a.empty())return;double sum=s.prot?0:s.hate;for(int j=0;j<3;j++)sum+=j!=o&&!s.o[j].dead;double u=U(s,111,t,o)*sum;int tar=3;for(int j=0;j<3;j++)if(j!=o&&!s.o[j].dead){if(u<1){tar=j;break;}u-=1;}LOG("   opp %d: overrun turn at %d\n",o,tar);
 if(tar==3){if(!s.prot)defend(s,o,a);}else{int d=0;for(auto&x:a)d+=x.p;s.o[tar].life-=d*6/10;if(s.o[tar].life<=0)oppDies(s,tar,false);}}
static void theirAttack(State&s,int o){Opp&p=s.o[o];int t=s.turn+(int)W(21);if(!p.n)return;double wt[4];double tot=0;for(int j=0;j<3;j++){wt[j]=(j==o||s.o[j].dead)?0:1;tot+=wt[j];}wt[3]=1.0*s.hate*(HAS(GHOSTLY_PRISON)?.4:1)*(s.prot?0:1);tot+=wt[3];if(tot<=0)return;double u=U(s,50,t,o)*tot;int tar=3;for(int j=0;j<4;j++){if(u<wt[j]){tar=j;break;}u-=wt[j];}
 int an=anthem(p);bool swarm=U(s,51,t,o)<AGG[p.prof];bool fr=p.prof>=3,cmdA=false;if(fr){int nt=0;for(int i=0;i<p.n;i++)nt+=(p.c[i].f&OTOK)!=0;swarm=nt>=5&&U(s,51,t,o)<(p.prof==KRENKO?.75:.35);}std::vector<At> a;int nb=0;double bp=0;if(tar==3)for(int i=0;i<s.np;i++)if(isCr(s.p[i])&&!(s.p[i].fl&TAP)){nb++;bp=std::max(bp,pw(s,s.p[i]));}
 int cap=99;if(tar==3&&HAS(GHOSTLY_PRISON))cap=std::max(1,(t-1)/3);
 for(int i=0;i<p.n;i++){Oc&c=p.c[i];if(c.f&(OSICK|OTAP))continue;bool go;if(c.f&OTOK)go=swarm;else{double q=AGG[p.prof]*((c.f&(OENG|OCMD))?.55:1);if(tar==3&&nb&&!(c.f&OFLY)&&bp>=c.t)q*=.6;go=U(s,(fr?600:60)+i,t,o)<q*1.25;if(fr&&(c.f&OCMD)){go=U(s,600+i,t,o)<(p.prof>=NIV?.9:.1);if(go&&tar==3&&p.prof>=NIV)for(int k=0;k<s.np;k++){const P&y=s.p[k];if(isCr(y)&&!(y.fl&TAP)&&(kwOf(s,y)&(FLY|REACH))&&pw(s,y)>=c.t&&U(s,107,t,o)<.7){go=false;break;}}}}if(!go||(int)a.size()>=cap)continue;int P_=c.p+((c.f&OTOK)?an:0);if(P_<=0)continue;a.push_back({i,P_,c.t+((c.f&OTOK)?an:0),c.f});c.f|=OTAP;if(c.f&OCMD)cmdA=true;}
 if(a.empty())return; if(cmdA&&p.prof==TEVAL&&p.gyT<t&&p.n<30&&U(s,108,t,o)<.9){p.c[p.n++]={2,2,(u8)(OTOK|OSICK|OTAP),0};LOG("   opp %d: Teval attacks, a Zombie\n",o);} if(tar==3){defend(s,o,a);if(CONN&&cmdA&&p.prof==NIV&&!s.dead&&!s.won)nivHits(s,o,3);return;}
 Opp&q=s.o[tar];double d=0;for(auto&x:a)d+=x.p;d*=.42;int di=(int)(d+U(s,53,t,o));q.life-=di;if(q.life<=0)oppDies(s,tar,false);if(cmdA&&p.prof==NIV&&!s.won&&U(s,109,t,o)<.75){nivHits(s,o,q.dead?-1:tar);if(s.won||s.dead)return;}
 // both sides lose a creature sometimes
 if(U(s,54,t,o)<.30&&!a.empty()){int k=a[(int)(U(s,55,t,o)*a.size())].i;if(k<p.n&&!(p.c[k].f&(OENG|OCMD)))oppLose(s,o,k);} if(!q.dead&&U(s,56,t,o)<.30&&q.n){int k=(int)(U(s,57,t,o)*q.n);if(!(q.c[k].f&(OENG|OCMD)))oppLose(s,tar,k);} }
static void oppTurn(State&s,int o){Opp&p=s.o[o];if(p.dead||s.won||s.dead)return;int t=s.turn+(int)W(21);s.tannuk=0;s.terra=false;if(p.cool>0)p.cool--;
 if(p.slaved){ // we play this turn for them: the army hits another opponent, the resources are wasted
   for(int i=0;i<p.n;i++)p.c[i].f&=~(OTAP|OSICK);int tar=-1;for(int j=0;j<3;j++)if(j!=o&&!s.o[j].dead&&(tar<0||s.o[j].life<s.o[tar].life))tar=j;double d=0;for(int i=0;i<p.n;i++){d+=p.c[i].p;p.c[i].f|=OTAP;}if(tar>=0){hit(s,tar,(int)(d*.6),true);if(s.o[tar].n)kill(s,[&]{Tgt b;for(int i=0;i<s.o[tar].n;i++){double v=tv(s,tar,s.o[tar].c[i]);if(v>b.v){b.o=tar;b.i=i;b.v=v;}}return b;}());}
   if(p.ne&&U(s,70,t,o)<.6)oppLoseE(s,o,p.ne-1);else if(p.n){int b=0;for(int i=1;i<p.n;i++)if(tv(s,o,p.c[i])>tv(s,o,p.c[b]))b=i;if(U(s,71,t,o)<.6)oppLose(s,o,b);}p.slaved=0;return;}
 oppDev(s,o);if(s.won||s.dead||p.dead)return;
 // others at the table answer engines too
 for(int e=p.ne-1;e>=0;e--)if(U(s,80+e,t,o)<.05)oppLoseE(s,o,e); for(int i=p.n-1;i>=0;i--)if((p.c[i].f&(OENG|OCMD))&&U(s,(p.prof>=3?700:90)+i,t,o)<((p.prof==KRENKO||p.prof==GHYRSON)&&(p.c[i].f&OCMD)?.14:.07))oppLose(s,o,i);
 // a combo turn
 double q=comboP(s,o); if(U(s,100,t,o)<q){ LOG("   opp %d goes for the win\n",o);if(p.prof>=3&&p.n>=3&&U(s,106,t,o)<OVER[p.prof-3]){p.cool=2;overrun(s,o);return;} bool stop=false;double others=0;for(int j=0;j<3;j++)if(j!=o&&!s.o[j].dead)others+=OTHST[s.o[j].prof];if(U(s,101,t,o)<others){stop=true;LOG("      another opponent stops it\n");}
   if(!stop){double u=U(s,102,t,o);int ty=u<.46?tC:u<.68?tA:u<.80?tE:0;if(p.prof>=3){int cr=0;for(int i=0;i<p.n;i++)cr+=(p.c[i].f&OCMD)?2:(p.c[i].f&OENG)?1:0;double r=u*(cr+p.ne);ty=cr+p.ne==0?0:r<cr?tC:r<cr+p.ne*.5?tA:tE;}if(U(s,105,t,o)<GRAVE[p.prof]&&lantern(s)){stop=true;ty=0;}s.cAtt++;if(ty&&!stop){stop=pieceInstant(s,ty,1+(int)(U(s,103,t,o)*4),false);if(stop)s.cStop++;else{for(int i=0;i<s.nh;i++){Rm r;if(rmSpec(s,s.hand[i],r)&&r.inst&&(r.ty&ty)){s.cNoMana++;break;}}}}if(!stop&&!s.prot){int k=idxOf(s,THE_STASIS_COFFIN);if(k>=0&&!(s.p[k].fl&TAP)){Cost cc=pc(HAS(BLOSSOMING_TORTOISE)&&isLand(s,s.p[k])?"1":"2");s.p[k].fl|=TAP;if(castable(s,cc)){pay(s,cc);k=idxOf(s,THE_STASIS_COFFIN);leave(s,k,1);s.prot=true;LOG("      The Stasis Coffin in response\n");}else s.p[k].fl&=~TAP;}}
   if(!stop&&s.prot&&U(s,104,t,o)<.45){stop=true;LOG("      protection from everything stops it\n");}}
   if(!stop){bombFinish(s);if(s.won||p.dead)return;}
   if(!stop){s.dead=true;s.deadT=s.turn;s.why=2;LOG("   *** opp %d wins with a combo\n",o);return;} p.cool=5; if(p.ne)oppLoseE(s,o,0); }
 if(p.prof==GHYRSON){pings(s,o);if(s.won||s.dead||p.dead)return;} theirWipe(s,o);if(s.won||s.dead)return; theirRemoval(s,o);p.burst=0;if(s.won||s.dead)return;
 // a new engine or commander: an instant at once if it is worth it
 double keep=0;for(int j=0;j<3;j++)keep+=comboP(s,j);(void)keep; ourInstantKill(s,W(13),W(14),o);
 if(HAS(PATROLLING_PEACEMAKER)&&U(s,75,t,o)<.35)proliferate(s);
 theirAttack(s,o);
}
