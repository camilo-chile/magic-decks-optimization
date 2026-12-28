// Rules: values, counters, proliferate, permanents entering and leaving, removal, spells.
#pragma once
#include "core.h"
// ---------- values (points: a card = 3)
static double manaVal(const State&s){ static const double b[9]={5,5,5,4.6,4,3.2,2.6,2.1,1.7}; double v=b[std::min(8,s.turn)]; int m=prodM(s); if(m>=13)v*=.3; else if(m>=10)v*=.55; return v*G.manaN; }
static double cardVal(const State&s){ return (s.nh>=8?1.6:s.nh>=6?2.5:3.0)*G.cardN; }
static bool artilleryOn(const State&s){return find(s,ARTILLERY)>=0;}
static double ctrBonus(const State&s){ if(!artilleryOn(s))return 0; int t=totalCtr(s); return t<30?.55+.02*t:.03; }
static double reactorW(int ch){ return ch>=19?200:ch>=17?14:ch>=14?6:ch>=10?3.4:2.0+.09*ch; }
// marginal value of one more charge counter (even on a permanent that has none)
static double wch(const State&s,const Perm&p,double mv,double cb){ double v=0; switch(p.id){ case CHALICE:case CORNUCOPIA:v=mv*.95;break; case AUTOGEN:v=mv*.9;break; case PRISM:v=.85;break; case REACTOR:v=reactorW(p.ch);break;
  case INSIGHT:v=2.3;break; case CANNON:v=1.6;break; case SENSOR:v=1.7;break; case FORGE:v=2.2;break; case FOUNDRY:v=.9;break; case GAVEL:v=p.ch<4?1.3:.9;break;
  case UTHROS:v=p.ch<3?1.7:p.ch<12?.75:.1;break; case INSPIRIT:v=p.ch<1?4:p.ch<8?.75:.1;break; default:v=0; } return (v*G.wn[p.id])+cb; }
static double wp1(const State&s,const Perm&p,double cb){ if(!isCr(p)&&p.id!=T_INCUB)return cb; double v=.45; switch(p.id){ case CRAWLER:v=.9;break; case ORACLE:v=(p.p1%4==3)?2.2:.9;break; case WALKER:v=.9;break; case AUTOMATON:v=1.1;break; case CANNONEER:v=1.1;break; case THULK:v=1.3;break; case T_INCUB:v=.4;break; case KILO:v=.6;break; } if(K[p.id].kw&FLY)v+=.2; return v*G.wn[p.id]+cb; }
static double pfVal(const State&s){ double mv=manaVal(s),cb=ctrBonus(s),v=0; for(int i=0;i<s.np;i++){const Perm&p=s.p[i]; if(!on(p))continue; if(p.ch>0&&p.id!=FALLCIV)v+=wch(s,p,mv,cb); if(p.p1>0)v+=wp1(s,p,cb);} for(int j=0;j<3;j++)if(!s.o[j].dead){ for(int i=0;i<s.o[j].n;i++)if(s.o[j].c[i].stun>0&&s.o[j].c[i].stun<9)v+=s.o[j].c[i].stun==1?1.2:.3; if(s.o[j].poison)v+=s.o[j].poison>=8?25:3; } if(find(s,TEKUTHAL)>=0)v*=2; return v; }
static double permVal(const State&s,const Perm&p,double mv,double cb){ double v=K[p.id].val*G.vn[p.id]; switch(p.id){ case CHALICE:case CORNUCOPIA:v=mv*p.ch+.5;break; case AUTOGEN:v=mv*(p.ch+1)+1;break; case SOLRING:v=2*mv;break; case SIGNET:case SPHERE:case ARRAY:case RELIC:case MINDSTONE:case TALISMAN:v=mv+.8;break; case PRISM:v=.85*p.ch+.3;break; case CRAWLER:v=1.6+.9*p.p1;break;
   case REACTOR:v+=p.ch*reactorW(p.ch)*.6;break; case INSIGHT:v+=2.3*p.ch;break; case UTHROS:v+=(p.ch>=12?5:.7*p.ch);break; case INSPIRIT:v+=(p.ch>=8?5:.7*p.ch);break; case MONITOR:v=2.4;break; case SKATE:v=1.8;break; case TROPHY:case TRIBUTE:v=1.2;break; case INVENTOR:v=1.5;break; case IOVERSEER:v=1.4;break; case METAMORPH:v=.5;break; case ANGEL:v=5;break; case SNOWB:v=1.2;break; case AANG:v=2.4;break; default:v+=(p.ch?wch(s,p,mv,0)*p.ch*.7:0); }
  if(is(p.id,LAND))v=mv*.9+1; if(p.p1&&p.id!=CRAWLER)v+=p.p1*wp1(s,p,0); return v+(p.ch+p.p1)*cb*.5; }
static double pval(const State&s,int i){return permVal(s,s.p[i],manaVal(s),ctrBonus(s));}
static double ocv(const Oc&c){ if(c.f&OTOK)return .7+.25*(c.p-1); double v=.8+.45*c.p+((c.f&OFLY)?.5:0); if(c.f&OENG)v+=3; if(c.f&OCMD)v+=1.2; if(c.f&OKEY)v+=2.5; if(c.f&OAUR||c.stun)v*=.4; return v; }
// what I lose when one of my creatures dies in a fight: Kilo comes back, Hangarback Walker leaves its Thopters
static double lossVal(const State&s,const Perm&p,double mv,double cb){ if(p.id==KILO)return 4+s.tax; double v=permVal(s,p,mv,cb); if(p.id==WALKER)v=std::max(0.0,v-K[T_THOPTER].val*std::min(20,(int)p.p1)); return v; }
static double shipGain(const State&s,int w,int pw){ double g=0,mv=manaVal(s),cb=ctrBonus(s); Perm p=s.p[w]; for(int i=0;i<pw;i++){g+=wch(s,p,mv,cb);p.ch++;} return g; }
static double engVal(const State&s){return (s.turn>=6?5.2:4.2);}
// ---------- forward declarations
static void prolTrig(State&s,const char*src);
static void enter(State&s,int id,int orig,bool tok,int ch,int p1,int fl);
static bool copyTrig(State&s,double v);
static bool copyAbil(State&s,double v,double th=2.3);
static void killMine(State&s,int i,int how);
static void draw(State&s,int n);
static void checkWin(State&s){ if(s.won||s.dead)return; for(int i=0;i<s.np;i++)if(s.p[i].id==REACTOR&&on(s.p[i])&&s.p[i].ch>=20){s.won=true;s.winT=s.turn;s.why="Reactor";LOG("*** REACTOR WIN turn %d\n",s.turn);return;} if(!alive(s)){s.won=true;s.winT=s.turn;if(!s.why)s.why="damage";LOG("*** TABLE DEAD turn %d (%s)\n",s.turn,s.why);} }
static void oppLife(State&s,int o,int d,const char*why){ Opp&p=s.o[o]; if(p.dead||d<=0)return; p.life-=d; if(p.life<=0){p.dead=true;p.n=0;p.eng=0;s.why=why;LOG("   *** opponent %d dead (%s)\n",o,why);checkWin(s);} }
static void drainAll(State&s,int d,const char*why){for(int j=0;j<3;j++)oppLife(s,j,d,why);}
static bool copyLow(State&s,double v);
static void starDraw(State&s){ LOG("      Star draws\n"); draw(s,1); if(copyLow(s,cardVal(s)))draw(s,1); }
static void incubate(State&s,int x){ if(x>0)enter(s,T_INCUB,T_INCUB,true,0,x,0); }
static void draw(State&s,int n){ if(!s.real){s.rc+=n;return;} for(int i=0;i<n;i++){ if(s.nl<=0){s.dead=true;s.deadT=s.turn;return;} int id=G.deck[popTop(s)]; toHand(s,id); s.stDraw++; if(++s.drawn==2)for(int q=0;q<s.np;q++)if(s.p[q].id==SEEKER&&on(s.p[q]))s.p[q].p1++; LOG("      draw %s\n",K[id].name);} }
// ---------- counters
static void addCh(State&s,int i,int n){ s.p[i].ch+=(i16)n; if(s.p[i].id==REACTOR)checkWin(s); }
static void proliferate(State&s){ int times=find(s,TEKUTHAL)>=0?2:1; for(int t=0;t<times;t++){ s.stProl++; for(int i=0;i<s.np;i++){Perm&p=s.p[i]; if(!on(p))continue; if(p.ch>0&&p.id!=FALLCIV)p.ch++; if(p.p1>0)p.p1++;}
   for(int j=0;j<3;j++){Opp&o=s.o[j]; if(o.dead)continue; for(int i=0;i<o.n;i++)if(o.c[i].stun>0&&o.c[i].stun<9)o.c[i].stun++; if(o.poison>0&&++o.poison>=10){o.dead=true;o.n=0;o.eng=0;s.why="poison";LOG("   *** opponent %d poisoned\n",j);} } }
 checkWin(s); }
static void prolTrig(State&s,const char*src){ LOG("      proliferate (%s)\n",src); for(int k=0;k<3&&!s.won;k++){ double v=pfVal(s); if(v<1.0||!copyTrig(s,v))break; proliferate(s);} if(!s.won)proliferate(s); }
static void flushKilo(State&s){ while(s.pend>0&&!s.won){s.pend--; s.stKilo++; prolTrig(s,"Kilo tapped");} s.pend=0; }
// Strionic Resonator {2} or Lithoform Engine {2}: copy a triggered ability. One copier is kept for Lux Artillery when it will fire this turn.
static bool kiloPending(const State&s,double v);
static bool copyTrig(State&s,double v){ int a=-1; int n=0; for(int i=0;i<s.np;i++){int id=s.p[i].id; if((id==STRIONIC||id==LITHOFORM)&&on(s.p[i])&&!(s.p[i].fl&PTAP)){n++; if(a<0||id==STRIONIC)a=i;}} if(a<0)return false; if(v<2.4*G.holdN){ /* a cheap trigger is copied with mana that the plan does not want */ if(v<1.0||s.left<2||(kiloPending(s,v)&&n<2))return false; s.left-=2; if(s.spare<90)s.spare=(i8)std::max(0,s.spare-2); }
 if(v<12&&!s.inOpp&&artilleryOn(s)&&totalCtr(s)>=26&&n<2)return false; u16 u=s.p[a].uid; s.p[a].fl|=PTAP; if(!pay(s,mk(2),0,true)){s.p[a].fl&=~PTAP;return false;} a=findUid(s,u); s.p[a].mu=s.p[a].mo=0; LOG("      %s copies the trigger\n",K[s.p[a].id].name); return true; }
// true when Kilo can still tap this turn: the copy is worth more there
static bool kiloPending(const State&s,double v){ if(s.inOpp)return false; int k=find(s,KILO); return ((k>=0&&!(s.p[k].fl&PTAP))||s.pend>0)&&pfVal(s)>v; }
static int copiers(const State&s,bool lith=false){int n=0;for(int i=0;i<s.np;i++)n+=((s.p[i].id==STRIONIC&&!lith)||s.p[i].id==LITHOFORM)&&on(s.p[i])&&!(s.p[i].fl&PTAP);return n;}
// small triggers (a card, a counter): only with mana that the plan leaves free and a copier that nothing better needs
static bool copyLow(State&s,double v){ int n=copiers(s); if(!n||v<1.0||s.spare<2)return false; if(!s.inOpp&&artilleryOn(s)&&totalCtr(s)>=26)n--; if(kiloPending(s,v))n--; if(n<=0)return false; int a=-1; for(int i=0;i<s.np;i++){int id=s.p[i].id; if((id==STRIONIC||id==LITHOFORM)&&on(s.p[i])&&!(s.p[i].fl&PTAP)&&(a<0||id==STRIONIC))a=i;} u16 u=s.p[a].uid; s.p[a].fl|=PTAP; if(!pay(s,mk(2),0,true)){s.p[a].fl&=~PTAP;return false;} a=findUid(s,u); if(a>=0)s.p[a].mu=s.p[a].mo=0; if(s.spare<90)s.spare-=2; s.left=(i8)std::max(0,s.left-2); LOG("      a copier copies a small trigger\n"); return true; }
static bool copyAbil(State&s,double v,double th){ int a=find(s,LITHOFORM); if(a<0||(s.p[a].fl&PTAP)||v<th)return false; if(v<5&&s.spare<2)return false; if(kiloPending(s,v)&&copiers(s)<2)return false; s.p[a].fl|=PTAP; if(!pay(s,mk(2),0,true)){s.p[a].fl&=~PTAP;return false;} LOG("      Lithoform copies the ability\n"); return true; }
// ---------- opponents' permanents
static void ocGone(State&s,int o,int i,bool toZone,bool aside=false){ Opp&p=s.o[o]; if(aside)/* airbent, or back in hand: no death, no tax */; else if(p.c[i].f&OCMD){p.cmdT=(i8)(s.turn+1+p.cmdTax+(s.inOpp?1:0));p.cmdTax++;} else if(p.prof==6&&toZone&&!(p.c[i].f&OTOK)&&p.reN<6&&p.gyT<s.turn&&UU(s,59,s.turn*32+i,o)<.5){Oc c=p.c[i];c.f&=~(OTAP|OAUR);c.stun=0;p.re[p.reN++]=c;} rmAt(p.c,p.n,i); }
static bool multi(int id){int n=0;for(int k=0;k<5;k++)n+=K[id].cost.c[k]>0;return n>1;}
// can this card of mine target the creature? ward {2} needs two more mana, hexproof from multicoloured stops multicoloured sources
static bool targetable(const State&s,int id,const Oc&c){ if((c.f&OHEXM)&&multi(id))return false; if(c.f&OWARD)return avail(s,F_OS)>=2+(inHand(s,id)?costOf(s,id,0).tot():0); return true; }
static int bestOc(const Opp&p,int forb=0){int b=-1;double v=-1;for(int i=0;i<p.n;i++){if(p.c[i].f&forb)continue;double x=ocv(p.c[i]);if(x>v){v=x;b=i;}}return b;}
// what one of my removal spells can hit: value, and the target (i=-2 means a noncreature engine)
static thread_local int KICK=-1; // Firebending Lesson: 1 kicked, 0 not, -1 not decided
static double remTarget(const State&s,int id,int&bo,int&bi){ double best=0;bo=-1;bi=-1; bool metal=id!=DISPATCH||nArt(s)>=3; double danger=1; int inc=0; for(int j=0;j<3;j++)if(!s.o[j].dead)for(int i=0;i<s.o[j].n;i++)if(!(s.o[j].c[i].f&OAUR)&&!s.o[j].c[i].stun)inc+=s.o[j].c[i].p; if(s.life<16)danger=1.6; else if(s.life<26)danger=1.2; int lands=nLand(s);
 for(int j=0;j<3;j++){const Opp&p=s.o[j]; if(p.dead)continue;
  if(id==WARP||id==ALESSON||id==CANNON||id==ANGEL||id==AANG||id==GALE||id==METEOR){ if(p.eng>0){double v=engVal(s)*((id==ALESSON||id==AANG||id==GALE)?.5:1)*(p.life<12?.8:1); if(v>best){best=v;bo=j;bi=-2;}} }
  if(id==ANGEL)continue;
  for(int i=0;i<p.n;i++){const Oc&c=p.c[i]; double v=ocv(c); if(s.turn>=7&&(c.f&OENG))v+=1; v+=(danger-1)*c.p*.9; bool ok=targetable(s,id,c); double m=1;
   switch(id){ case FURY:case VOLT:ok=c.t<=3;break; case FLESSON:ok=c.t<=(KICK==1||(KICK<0&&avail(s,F_OS)>=5)?5:2);break; case BUMIBASH:ok=c.t<=lands;break; case BARRELS:ok=c.t<=5;break; case SANDSTORM:ok=c.p>=4;break; case DISPATCH:m=metal?1:.15;break; case ALESSON:case AANG:case GALE:case GSTAFF:m=(c.f&OTOK)?1:.45;break; case TRANQ:m=(c.f&OENG)?.6:.85;if(c.stun)m=.1;break; case SNOWB:m=.45;if(c.stun)m=.1;break; case DETAINED:m=(c.f&OENG)?.6:.9;if(c.f&OAUR)m=0;break; case GRASP:m=.6;if(c.f&OAUR)m=0;else if(!(c.f&OTAP))m=avail(s,F_OS|F_WB)>=(inHand(s,id)?6:5)?.8:.3;break; }
   if(!ok||!targetable(s,id,c))continue; v*=m; if(v>best){best=v;bo=j;bi=i;} } }
 return best; }
static void gift(State&s,int o,int n){ if(o<0){for(int j=0;j<3;j++)if(!s.o[j].dead&&(o<0||s.o[j].life<s.o[o].life))o=j;} if(o>=0&&!s.o[o].dead){s.o[o].gift=(i8)std::min(20,s.o[o].gift+n);LOG("      opponent %d gets %d cards\n",o,n);} }
static void addOc(State&s,int o,Oc c){Opp&p=s.o[o]; if(!p.dead&&p.n<(p.prof>=3?32:24))p.c[p.n++]=c;}
static void putAside(Opp&p,const Oc&c,int cost){ if((c.f&OTOK)||p.retN>=6)return; Oc r=c;r.f&=~(OTAP|OAUR|OAIR|OEXI);r.stun=0;p.ret[p.retN++]=r;p.owe=(i8)(p.owe+cost); }
// false when nothing happened (no target, hexproof, ward not paid)
static bool hitOpp(State&s,int id,int o,int i){ if(o<0||i==-1||s.o[o].dead)return false; Opp&p=s.o[o]; s.stRem++; if(i==-2){ if(p.eng>0)p.eng--; LOG("      %s: engine of opponent %d\n",K[id].name,o); if(id==ALESSON||id==AANG||id==GALE){p.retEng++;p.owe+=id==GALE?4:2;} if(id==WARP&&UU(s,61,s.turn,o)<.4){Oc r{3,3,OSICK,0};addOc(s,o,r);} return true; }
 if(i>=p.n)return false; Oc c=p.c[i]; if((c.f&OHEXM)&&multi(id))return false; if((c.f&OWARD)&&!pay(s,mk(2),F_OS,true)){LOG("      ward counters %s\n",K[id].name);return false;} LOG("      %s: %d/%d%s of opponent %d\n",K[id].name,c.p,c.t,(c.f&OCMD)?" commander":(c.f&OENG)?" engine":"",o);
 switch(id){ case TRANQ:p.c[i].f|=OTAP;p.c[i].stun=3;return true; case SNOWB:p.c[i].f|=OTAP;p.c[i].stun++;return true; case GRASP:if(!(p.c[i].f&OTAP)&&pay(s,mk(5),F_OS|F_WB,true)){LOG("      waterbend {5}: into the library\n");flushKilo(s);if(!s.won&&!p.dead&&i<p.n)ocGone(s,o,i,false);return true;} p.c[i].f|=OAUR;return true; case DETAINED:p.c[i].f|=OAUR;return true; case DISPATCH:if(nArt(s)<3){p.c[i].f|=OTAP;return true;}break; case SWORDS:p.life+=c.p;break; case PATH:if(p.ramp<4)p.ramp++;break; case ABSENCE:if(UU(s,62,s.turn,o)<.75)gift(s,o,1);break; /* the Clue costs him {2} */ }
 bool aside=id==ALESSON||id==AANG||id==GSTAFF||id==GALE;
 ocGone(s,o,i,!(id==SWORDS||id==PATH||id==DISPATCH||id==WARP),aside); if(aside)putAside(p,c,id==GALE?4:2);
 if(id==WARP&&UU(s,61,s.turn,o)<.4){Oc r{3,3,OSICK,0};addOc(s,o,r);} return true; }
// ---------- my permanents entering and leaving
static void etb(State&s,u16 uid);
static void artEnters(State&s,u16 uid,bool tok){ int fw=cnt(s,FIREWEAVER); if(fw){drainAll(s,fw,"Fireweaver");if(!s.won&&copyLow(s,.5*alive(s)))drainAll(s,1,"Fireweaver");} for(int i=0;i<s.np;i++){Perm&p=s.p[i]; if(p.id==CANNONEER&&on(p)){p.p1++;p.fl|=PUNB;}} if(tok||s.won)return; int nc=0; for(int i=0;i<s.np;i++)nc+=s.p[i].id==CONDUCTOR&&on(s.p[i])&&s.p[i].uid!=uid; for(int k=0;k<nc&&!s.won;k++)prolTrig(s,"Surge Conductor"); }
static void enter(State&s,int id,int orig,bool tok,int ch,int p1,int fl){ if(s.np>=70)return; Perm q{}; q.uid=++s.nuid; q.id=(u8)id;q.orig=(u8)orig;q.ch=(i16)ch;q.p1=(i16)p1;q.fl=(u16)(PSICK|(tok?PTOK:0)|fl); if(id==AUTOGEN)q.fl|=PTAP; if(id==PEACEMAKER||id==AUTOMATON)q.p1+=2; if(id==THULK)q.p1+=3; u16 u=q.uid; s.p[s.np++]=q;
 bool a=isArt(q); if(a)artEnters(s,u,tok); if(s.won)return; if(!tok&&(historic(id)||a)){int ar=cnt(s,ARBAAZ);if(ar){s.life+=ar;drainAll(s,ar,"Arbaaz");}} if(s.won)return; etb(s,u);
 for(int i=s.np-1;i>=0;i--){Perm&p=s.p[i]; if(p.uid==u&&isCr(p)&&K[p.id].t+p.p1<=0&&p.id!=UTHROS&&p.id!=INSPIRIT)killMine(s,i,0);} }
static void returnLand(State&s){ (void)s; }
static void scryN(State&s,int n);
// how: 0 destroy, 1 exile, 2 bounce, 3 sacrifice
static void killMine(State&s,int i,int how){ Perm p=s.p[i]; bool cr=isCr(p); LOG("      I lose %s (%s) ch%d p1%d\n",K[p.id].name,how==0?"destroyed":how==1?"exiled":how==2?"bounced":"sacrificed",p.ch,p.p1);
 // free responses
 if(p.id==CORETAPPER&&how<3){ int b=-1;double v=0,mv=manaVal(s),cb=ctrBonus(s);for(int k=0;k<s.np;k++)if(k!=i&&on(s.p[k])&&isArt(s.p[k])){double w=wch(s,s.p[k],mv,cb);if(w>v){v=w;b=k;}} u16 bu=b>=0?s.p[b].uid:0; if(b>=0){addCh(s,b,2);how=3;} (void)bu; if(s.won)return; }
 if((p.id==SPHERE)&&how<3&&!(p.fl&PTOK)){draw(s,1);how=3;} if(p.id==AUTOMATON&&how<3){draw(s,p.p1/2);p.p1%=2;} if(p.id==ORACLE&&how<3&&p.p1>=4&&pay(s,mk(1),0,true)){draw(s,3);p.p1-=4;i=findUid(s,p.uid);} if(p.id==LANTERN&&how<3&&!(p.fl&PTAP)){if(pay(s,mk(1),0,true)){draw(s,1);i=findUid(s,p.uid);}how=3;}
 if(i<0)i=findUid(s,p.uid); if(i<0)return; rmAt(s.p,s.np,i); for(int k=0;k<s.np;k++)if(s.p[k].att==p.uid)s.p[k].att=0;
 if(cr&&(how==0||how==3)&&find(s,BOMBARD)>=0){int o=-1;for(int j=0;j<3;j++)if(!s.o[j].dead&&(o<0||s.o[j].life<s.o[o].life))o=j;if(o>=0)oppLife(s,o,1,"Bombardment");if(s.won)return;}
 if((p.ch||p.p1)&&find(s,DEFENSE)>=0){ int b=-1;double v=0,mv=manaVal(s),cb=ctrBonus(s);for(int k=0;k<s.np;k++)if(on(s.p[k])){double w=p.ch?wch(s,s.p[k],mv,cb):(isCr(s.p[k])?wp1(s,s.p[k],cb):0); if(s.p[k].id==REACTOR&&p.ch&&s.p[k].ch+p.ch>=20)w=99; if(w>v){v=w;b=k;}} if(b>=0){LOG("      Defense moves %d+%d counters to %s\n",p.ch,p.p1,K[s.p[b].id].name); s.p[b].p1+=p.p1; addCh(s,b,p.ch); if(s.won)return;} }
 if(p.id==WALKER&&(how==0||how==3)){int n=std::min(20,(int)p.p1);for(int k=0;k<n;k++)enter(s,T_THOPTER,T_THOPTER,true,0,0,0);} if(s.won)return;
 if(p.id==MOMO){ if(find(s,PLANETARIUM)>=0&&!s.planet)scryN(s,2); else { int b=-1;double v=-1,cb=ctrBonus(s); for(int k=0;k<s.np;k++)if(on(s.p[k])&&isCr(s.p[k])){double w=wp1(s,s.p[k],cb);if(w>v){v=w;b=k;}} if(b>=0)s.p[b].p1++; } if(s.won)return; }
 if(p.fl&PTOK)return; if(p.orig==KILO){ if(how==2)s.cmdHand=true; else {s.cz=true;s.tax+=2;} return; } if(how==1||(p.fl&PFREE&&how!=2&&false))return; if(how==2){toHand(s,p.orig);return;}
 toGy(s,p.orig); if(p.orig==STAR)starDraw(s); if(p.id==SEEKER)enter(s,T_CLUE,T_CLUE,true,0,0,0); }
static bool indes(const State&s,int i){ if(is(s.p[i].id,INDES)||(s.p[i].fl&PIND))return true; if(!isArt(s.p[i])||s.p[i].id==INSPIRIT)return false; for(int k=0;k<s.np;k++)if(s.p[k].id==INSPIRIT&&k!=i&&on(s.p[k])&&s.p[k].ch>=8)return true; return false; }
static bool hexpr(const State&s,int i){ if(!isArt(s.p[i]))return s.p[i].id==SOKRATES&&!(s.p[i].fl&PTAP); for(int k=0;k<s.np;k++)if(s.p[k].id==INSPIRIT&&k!=i&&on(s.p[k])&&s.p[k].ch>=8)return true; return s.p[i].id==SOKRATES&&!(s.p[i].fl&PTAP); }
// sweepers: mask 1 creatures, 2 artifacts, 4 other nonland; saveBest: Starfall's gift
static void sweep(State&s,int mask,bool ex,bool mineToo,bool oppToo,bool spareArt,int saveUid=0){ s.stWipe++; if(mineToo){ u16 u[72];int n=0; for(int i=0;i<s.np;i++){const Perm&p=s.p[i]; if(!on(p)||(is(p.id,LAND)&&!p.an&&!(mask==2&&isArt(p))))continue; bool c=isCr(p),a=isArt(p); bool h=((mask&1)&&c&&!(spareArt&&a))||((mask&2)&&a)||(mask&4); if(!h)continue; if(!ex&&indes(s,i))continue; u[n++]=p.uid;}
   bool ko=false; for(int k=0;k<n&&!s.won;k++){int i=findUid(s,u[k]); if(i<0)continue; Perm q=s.p[i]; killMine(s,i,ex?1:0); if(saveUid==u[k]&&!(q.fl&PTOK)){ if(q.orig==KILO){s.cz=false;s.tax-=2;ko=true;} else if(takeGy(s,q.orig))ko=true; if(ko){enter(s,q.id==q.orig?q.id:q.orig,q.orig,false,0,0,0);} } } }
 if(oppToo)for(int j=0;j<3;j++){Opp&o=s.o[j]; if(o.dead)continue; if(mask&1)for(int i=o.n-1;i>=0;i--){ if(spareArt&&(o.c[i].f&OART))continue; ocGone(s,j,i,!ex);} if(mask&4)o.eng=0;} }
// ---------- tutors
static double handWorth(const State&s,int id);
static int tutor(State&s,int mv,bool top){ int b=0;double bv=-1; for(int i=0;i<s.nl;i++){int id=G.deck[s.lib[i]]; if(!is(id,ART))continue; if(mv>=0&&(K[id].mv!=mv||is(id,LAND)))continue; double v=handWorth(s,id); if(v>bv){bv=v;b=id;}} s.searched=true; if(!s.real)return b; if(!b){shuffleLib(s);return 0;} int sl=-1; for(int i=0;i<s.nl;i++)if(G.deck[s.lib[i]]==b){sl=s.lib[i];touch(s,sl);rmAt(s.lib,s.nl,i);break;} shuffleLib(s); if(top)s.lib[s.nl++]=(u8)sl; else toHand(s,b); LOG("      tutor finds %s\n",K[b].name); return b; }
static int basicWanted(const State&s){ static const int B[3]={PLAINS,ISLAND,MOUNTAIN}; int n[3]={0,0,0}; for(int i=0;i<s.np;i++){u8 m=L[s.p[i].id].mask; if(!is(s.p[i].id,LAND))continue; if(m&W_)n[0]++; if(m&U_)n[1]++; if(m&R_)n[2]++;} double bv=-9;int b=-1; for(int k=0;k<3;k++){bool in=false;for(int i=0;i<s.nl;i++)in|=G.deck[s.lib[i]]==B[k]; if(!in)continue; double v=-n[k]*(k==1?.55:1); if(n[k]==0)v+=3; if(v>bv){bv=v;b=B[k];}} return b; }
static int libTake(State&s,int id){ for(int i=0;i<s.nl;i++)if(G.deck[s.lib[i]]==id){int sl=s.lib[i];touch(s,sl);rmAt(s.lib,s.nl,i);return sl;} return -1; }
static bool fetchBasic(State&s,bool hand){ int b=basicWanted(s); if(b<0)return false; libTake(s,b); if(hand)toHand(s,b); else enter(s,b,b,false,0,0,PTAP); shuffleLib(s); return true; }
// ---------- hand management
static double handWorth(const State&s,int id);
static void discard1(State&s,bool preferArt=false){ int w=-1;double b=1e9;int hl=0;for(int i=0;i<s.nh;i++)hl+=is(s.hand[i],LAND); for(int i=0;i<s.nh;i++){int id=s.hand[i];double v=is(id,LAND)?(nLand(s)+hl>9?.1:hl>2?2:5):handWorth(s,id); if(preferArt&&is(id,ART))v-=3; if(is(id,ART)&&(find(s,EMRY)>=0||inHand(s,WAKE)))v-=1; if(v<b){b=v;w=i;}} if(w<0)return; LOG("      discard %s\n",K[s.hand[w]].name); int id=s.hand[w]; rmAt(s.hand,s.nh,w); toGy(s,id); }
