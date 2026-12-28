#pragma once
// Added in the optimality round: removal table, counterspells, opponents' threats and win attempts, instant-speed window.
#include "eng2.h"
static double pv(const State&s,int id);
struct Rs{ u8 typ=0; bool ex=false; i8 minmv=0,minp=0,dmg=0; u16 forb=0; bool mono=false; i8 hold=0; }; // typ 1 creature 2 artifact 4 enchantment; hold 1 until it leaves, 2 base 1/1, 3 cannot attack or block, 4 becomes a land
static Rs RS[NCARD];
static void initRs(){ auto R=[&](int id,int typ,bool ex=false,int mv=0,int p=0,int d=0,int forb=0,bool mono=false,int hold=0){RS[id]={(u8)typ,ex,(i8)mv,(i8)p,(i8)d,(u16)forb,mono,(i8)hold};};
 R(SWORDS,1,true);R(PATHX,1,true);R(GFT,1,false,0,0,0,OART);R(GRASP,1);R(TERMINATE,1);R(TROPHY,7);R(MORTIFY,5);R(UTTER,7,true);R(BTRI,1);R(MURDER,1);R(PUSH,1);R(FABS,1);R(STROKE,7);R(WARP,7,true);R(FEED,5);
 R(BEASTW,7);R(HACT,1);R(DOWNFALL,1);R(UPRICE,1,false,0,0,0,0,true);R(EXORCISE,7,true,0,4);R(EPICD,1,true,3);R(DERISION,1);R(MCUT,1);R(OREMORSE,1,true);R(ABRADE,3,false,0,0,3);R(LAXE,1,false,0,0,5);
 R(ICEBERG,7,true,0,0,0,0,false,1);R(SCREEN,7,true,0,0,0,0,false,1);R(HARDL,1,true,0,0,0,0,false,1);R(HONEST,1,true,0,0,0,0,false,2);R(PATHRED,1,true,0,0,0,0,false,3);R(IMPRISON,1,true,0,0,0,0,false,4);
 R(PHANTOM,1);R(BOW,1,false,0,0,1);R(COLLRES,6);R(ORIGINMB,6);R(RETNAT,6);
 R(SNAP,1,true,0,0,0,0,false,5);R(LAVAC,1,true,0,0,4,ORES);R(JSTRIKE,1);R(SOLDO,1,true);R(NHUNGER,1);R(DOWNP,1,true,0,0,0,0,false,2);R(UNSCREAM,1,true,0,0,0,0,false,2);R(WGRASP,1,true,0,0,0,0,false,3); } // hold 5: back to hand
static bool isRem(int id){return RS[id].typ!=0;}
static bool isRemX(int id){return isRem(id);}
static int bowPow(const State&s,int t){ if(t<0||t>=s.nc)return 0; Glob g=globs(s); return stats(s,g,t,true).p; }
static bool okTgt(const State&s,int id,const Oc&c,int host=-1){ const Rs&r=RS[id]; if(!(r.typ&1)||(c.f&ONEUT))return false; if((c.f&OHXM)&&multiCol(id)&&crIdx(s,SHAYC)<0)return false; if(id==HARDL){bool h=false;for(int i=0;i<s.np;i++)h|=is(s.p[i].id,ART);for(int i=0;i<s.nc;i++)h|=is(s.c[i].id,ART)&&!(s.c[i].fl&TOK);if(!h)return false;} if((c.f&OHEX)&&crIdx(s,SHAYC)<0)return false; if((c.f&ORES)&&!r.ex&&crIdx(s,SHAYC)<0)return false; if(c.f&r.forb)return false; int mv=(c.f&OTOK)?0:c.mv; if(mv<r.minmv||c.p<r.minp)return false; if(r.mono&&!(c.f&(OMONO|OTOK)))return false; int d=id==BOW?bowPow(s,host):r.dmg; if((r.dmg&&c.t>d))return false; if(id==JSTRIKE&&c.p<c.t)return false; if(id==WGRASP&&!(c.f&OTAP))return false;
 if(id==PUSH&&mv>(s.revolt?4:2))return false; return true; }
static inline double tv(const Oc&c){return ocv(c)*((c.f&OCMD)?G.par.rc:1)+((c.f&OKEY)&&!(c.f&ONEUT)?2.5:0);} // value of a target for the pilot: a commander comes back
static inline double bf(int id,const Oc&c){return RS[id].hold==5?((c.f&(OTOK|OCMD))?.8:.4):1;} // a creature that goes back to hand is cast again
static bool engTgt(const State&s,int id,int o,int&k){ const Opp&p=s.o[o]; if((RS[id].typ&4)&&p.ne>0){k=0;return true;} if((RS[id].typ&2)&&p.na>0){k=1;return true;} return false; }
static void bestTgt(const State&s,int id,int&o,int&t,int host=-1){ o=t=-1;double bv=0;for(int j=0;j<3;j++){if(s.o[j].dead)continue;for(int i=0;i<s.o[j].n;i++)if(okTgt(s,id,s.o[j].c[i],host)&&tv(s.o[j].c[i])*bf(id,s.o[j].c[i])>bv){bv=tv(s.o[j].c[i])*bf(id,s.o[j].c[i]);o=j;t=i;} int k; if(engTgt(s,id,j,k)&&engVal(s,j)>bv){bv=engVal(s,j);o=j;t=40+k;}} }
static void bestTgtX(const State&s,int id,int&o,int&t){bestTgt(s,id,o,t);}
static double tgtVal(const State&s,int o,int t){return o<0?0:t>=40?engVal(s,o):tv(s.o[o].c[t]);}
static void discardSmart(State&s);
static void untapLands(State&s,int n){ for(;n>0;n--){int b=-1,q=-1;for(int i=0;i<s.ln;i++)if(s.l[i].tap){int m=s.l[i].m?popc(s.l[i].m):popc(L[s.l[i].id].mask&31);if(m>q){q=m;b=i;}} if(b<0)return; s.l[b].tap=0;} }
static double doRem(State&s,int id,int o,int t){ double r=0; if(o<0||t<0||s.o[o].dead)return 0; Opp&p=s.o[o]; const Rs&R=RS[id]; Oc c{}; if(crIdx(s,SHAYC)>=0&&t<40&&!R.ex&&id!=WARP)addCtr(s,crIdx(s,SHAYC),2);
 if(t>=40){ r=rmEng(s,o,t-40); if(r<=0)return 0; c.mv=(i8)(-1-(t-40)); LOG("      %s removes an engine of opp %d\n",K[id].name,o); }
 else { if(t>=p.n)return 0; c=p.c[t]; LOG("      %s on a %d/%d%s%s of opp %d\n",K[id].name,c.p,c.t,(c.f&OENG)?" engine":"",(c.f&OCMD)?" commander":"",o); double v=ocv(c);
  if(id==SWORDS){p.life+=c.p;r-=.5*c.p;} if(id==FEED){int mv=(c.f&OTOK)?0:c.mv;s.life-=mv;r-=.15*mv;} if(id==PATHX){p.lands++;p.xc=1;}
  if(R.hold==2){ p.c[t].p=p.c[t].t=1;p.c[t].f&=~(OFLY|OENG|OHOT|OHEX|ORES|OWARD|OHXM);if(id==UNSCREAM){p.c[t].p=0;p.c[t].t=2;p.c[t].f|=OART;}if(id==HONEST)p.c[t].f|=OTAP;if(c.f&OCMD)p.mute=true;r+=v-1; }
  else if(R.hold==5){ r+=v*bf(id,c); bncOpp(s,o,t); }
  else if(R.hold==3){ r+=v-((c.f&OENG)?3.2:.3); p.c[t].f|=ONEUT; }
  else if(R.hold==4){ r+=v; rmAt(p.c,p.n,t); if(c.f&OCMD)p.cmdGone=true; }
  else if(R.ex||id==WARP)r+=exOpp(s,o,t); else r+=rmOpp(s,o,t); if(c.f&OCMD)r-=(1-G.par.rc)*v; }
 if(R.hold==1&&!(c.f&OCMD)&&!(c.f&OTOK)&&s.np>0){ s.p[s.np-1].ho=(i8)(o+1); s.p[s.np-1].hc=c; }
 switch(id){ case SNAP:untapLands(s,2);r+=1;break; case NHUNGER:if(s.life>10){s.life-=2;r-=.3;}break;
  case DOWNP:{ static thread_local bool in=false; if(in)break; in=true; int k=s.mph?s.nsp-1:s.turn>=3; for(;k>0;k--){int o2,t2;bestTgt(s,DOWNP,o2,t2);if(o2<0||t2>=40||ocv(s.o[o2].c[t2])<2)break;r+=doRem(s,DOWNP,o2,t2);} in=false; break; } // storm: our spells of this turn; one spell on an opponent's turn
  case TROPHY:p.lands++;p.xc=1;break; case GRASP:s.life-=2;r-=.4;break; case BTRI: if(s.life>18){s.life-=3;r-=.5;}else{if(s.real)discardSmart(s);r-=1;} break; case FABS:r-=.5;break; case DERISION:mkT(s,1);r+=1;break;
  case STROKE:addOpp(s,o,oc(1,1,0,OTOK|OSICK));r-=.6;break; case BEASTW:addOpp(s,o,oc(3,3,0,OTOK|OSICK|OMONO));r-=2;break;
  case WARP: if(!s.real)r-=.8; else if(UU(s,700,s.turn,0)<.25)addOpp(s,o,oc(3,3,3,OSICK)); break; }
 return r; }
static double castFree(State&s,int x,int o,int t){ if(isRem(x))return doRem(s,x,o,t); if(x==FOF)return draw(s,3); if(x==BIGSCORE){mkT(s,2);return draw(s,2)+3;} if(x==FRANTIC){draw(s,2);if(s.real){discard(s);discard(s);}untapLands(s,3);return 2.4;} if(x==THIRST){double r=draw(s,3);if(s.real){discard(s);discard(s);}return r-3;} return draw(s,1); }
// ---------- counterspells
static void useCard(State&s,int id){ for(int k=0;k<s.nh;k++)if(s.hand[k]==id){for(int q=k;q+1<s.nh;q++)s.held[q]=s.held[q+1];rmAt(s.hand,s.nh,k);toGy(s,id);LOG("      answered with %s\n",K[id].name);break;} s.nr=0; }
static double payQ(const State&s,int x){ return x==3?std::min(.75,std::max(0.0,(s.turn-4)*.15)):std::min(.85,std::max(0.0,(s.turn-3)*.17)); }
// cls 0 instant or sorcery, 1 creature, 2 enchantment, 3 artifact. key separates the random numbers.
static bool heldIn(const State&s,int id){for(int k=0;k<s.nh;k++)if(s.hand[k]==id&&s.held[k])return true;return false;}
static bool counterSpell(State&s,int j,int cls,int key){ static const int ord[8]={SWAN,NEGATE,GETOUT,NREV,LEAK,QUENCH,PIERCE,VENSER};
 for(int q=0;q<8;q++){ int id=ord[q]; if(!inHand(s,id))continue; if((id==NEGATE||id==PIERCE)&&cls==1)continue; if(id==SWAN&&(cls==1||cls==3))continue; if(id==GETOUT&&!(cls==1||cls==2))continue; if(id==NREV&&cls!=0)continue; if(id==VENSER&&legIn(s,VENSER))continue; if(!pay(s,&K[id].cost,1,true,false))continue;
  if(id==VENSER){takeHand(s,VENSER);addCr(s,VENSER,false);s.nr=0;LOG("      Venser returns the spell\n");return true;} useCard(s,id); if(id==SWAN)addOpp(s,j,oc(2,2,0,OFLY|OTOK)); double pq=id==LEAK?payQ(s,3):(id==QUENCH||id==PIERCE)?payQ(s,2):0; if(UU(s,600+j*8+q,s.turn,key)>=pq)return true; LOG("      paid for\n"); }
 return false; }
static int nCounters(const State&s){int n=0;for(int i=0;i<s.nh;i++){int x=s.hand[i];n+=x==SWAN||x==NEGATE||x==GETOUT||x==NREV||x==LEAK||x==QUENCH||x==PIERCE;}return n;}
static bool isCtr(int x){return x==SWAN||x==NEGATE||x==GETOUT||x==NREV||x==LEAK||x==QUENCH||x==PIERCE||x==VENSER;}
// change the target of a spell or ability that has one target
static bool redirect(State&s,bool abil){ if(inHand(s,SWAT)&&crIdx(s,EZIO)>=0){useCard(s,SWAT);return true;} if(inHand(s,REDLIGHT)){ Cost r=mk("R"),r2=mk("2R"); if(pay(s,&r2,1,true,false)){useCard(s,REDLIGHT);return true;} if(s.life>12&&pay(s,&r,1,true,false)){s.life-=5;useCard(s,REDLIGHT);return true;} }
 if(!abil&&inHand(s,MISCHIEF)&&pay(s,&K[MISCHIEF].cost,1,true,false)){useCard(s,MISCHIEF);s.life-=2;return true;} if(!abil&&inHand(s,REDIRECT)&&pay(s,&K[REDIRECT].cost,1,true,false)){useCard(s,REDIRECT);return true;} if(inHand(s,RETFAV)&&pay(s,&K[RETFAV].cost,1,true,false)){useCard(s,RETFAV);return true;} return false; }
// ---------- threats of the opponents. All rates fixed before any comparison (see README.md for the reasons).
static double ATTC=.045; // win attempts per opponent turn from turn 8, growing by 20 % of itself each turn
static const double OSTOP[7]={.10,.15,.30,.10,.26,.15,.10}, NCE[7]={.15,.15,.20,.16,.11,.11,.16};
static bool liveEng(const Opp&p,int wt){ if(wt==0){for(int i=0;i<p.n;i++)if(((p.c[i].f&OENG)||((p.c[i].f&OCMD)&&!p.mute))&&!(p.c[i].f&ONEUT))return true;return false;} if(wt==1)return p.ne+p.na>0; int n=0,P=0;for(int i=0;i<p.n;i++)if(!(p.c[i].f&ONEUT)&&!p.c[i].st){n++;P+=p.c[i].p;} return n>=5||P>=12; }
static double attRate(const State&s,int j,int t){ const Opp&p=s.o[j]; if(p.dead||!G.par.th||t<(p.prof==3?7:8)||t<p.nextA)return 0; bool lv=liveEng(p,p.wt); double k=lv?1:p.wt==1?.35:p.wt==0?.15:0; if(p.wt==0&&crIdx(s,DRANN)>=0)k*=.7; return ATTC*G.par.thr*G.par.cpod[p.prof]*(1+.2*(t-8))*k; }
static double threatRisk(const State&s){ if(s.turn<7)return 0; double r=0; for(int j=0;j<3;j++){double x=attRate(s,j,std::max(8,s.turn+1));for(int q=0;q<3;q++)if(q!=j&&!s.o[q].dead)x*=1-OSTOP[s.o[q].prof];r+=x;} return r; }
static bool coffin(State&s){ int k=permIdx(s,COFFIN);Cost two;two.g=2; if(k<0||s.p[k].tap||!pay(s,&two,1,true,false))return false; rmAt(s.p,s.np,k); s.coffin=true; LOG("      The Stasis Coffin: protection from everything\n"); return true; }
static void attempt(State&s,int j,int t){ Opp&p=s.o[j]; double c=attRate(s,j,t); if(c<=0||UU(s,110+j,t,0)>=c)return; p.nextA=(i8)(t+2); static const char*W[3]={"creature engine","noncreature engine","overrun"}; LOG("   !!! opp %d goes for the win (%s)\n",j,W[p.wt]);
 for(int q=0;q<3;q++)if(q!=j&&!s.o[q].dead&&UU(s,113+q,t,j)<OSTOP[s.o[q].prof]){LOG("      another opponent stops it\n");return;}
 bool lv=liveEng(p,p.wt); double u=UU(s,116+j,t,0); int cls=p.wt==1?(u<.6?0:u<.8?2:3):(u<.5?1:0); if(counterSpell(s,j,cls,9)){LOG("      stopped by our counterspell\n");return;}
 if(p.wt<2&&lv){ int ids[40],n=0; for(int i=0;i<s.nh;i++){int x=s.hand[i];if(isRem(x)&&(is(x,INS)||x==ICEBERG||x==DOWNP))ids[n++]=x;} int bi=-1,bt=-1;
  for(int i=0;i<n&&bi<0;i++){ int x=ids[i]; if(!pay(s,&K[x].cost,1,false,false))continue; if(p.wt==1){int k;if(engTgt(s,x,j,k)){bi=x;bt=40+k;}} else for(int q=0;q<p.n;q++)if((p.c[q].f&(OENG|OCMD))&&okTgt(s,x,p.c[q])){bi=x;bt=q;break;} }
  if(bi>=0){ pay(s,&K[bi].cost,1,true,false); useCard(s,bi); doRem(s,bi,j,bt); if(UU(s,119+j,t,0)<(p.wt?.7:.75)){LOG("      stopped by our removal\n");return;} } }
 if(p.wt==2){ // overrun: every creature that can attack gets +3/+3 and trample; the damage is shared in proportion to the life totals
  int at[20],n=0;double P=0;for(int i=0;i<p.n;i++)if(!(p.c[i].f&(OTAP|OSICK|ONEUT))&&!p.c[i].st){at[n++]=i;P+=p.c[i].p+3;} double S=s.life;for(int q=0;q<3;q++)if(q!=j&&!s.o[q].dead)S+=s.o[q].life; bool all=P>=.8*S; double ub=0;for(int i=0;i<s.nc;i++)ub+=!(s.c[i].fl&TAP); if(!all&&UU(s,122+j,t,0)>=1.0/(1+[&]{int k=0;for(int q=0;q<3;q++)k+=q!=j&&!s.o[q].dead;return k;}())){ int v=-1;for(int q=0;q<3;q++)if(q!=j&&!s.o[q].dead&&(v<0||s.o[q].life<s.o[v].life))v=q; if(v>=0){s.o[v].life-=(int)(P*.7);oppCheck(s,v,false);} for(int i=0;i<n;i++)p.c[at[i]].f|=OTAP; return; }
  std::sort(at,at+n,[&](int a,int b){return p.c[a].p>p.c[b].p||(p.c[a].p==p.c[b].p&&a<b);}); int k=n; if(all)k=(int)std::ceil(n*std::min(1.0,1.3*s.life/std::max(1.0,S))); int tax=(permIdx(s,PROPAGANDA)>=0)+(permIdx(s,PRISON)>=0); if(tax)k=std::min(k,std::max(0,(int)((p.lands-4)/(2.0*tax)))); double d=0;for(int i=0;i<k;i++)d+=p.c[at[i]].p+3; Glob g=globs(s); int bl=0;for(int i=0;i<s.nc&&bl<k;i++)if(!(s.c[i].fl&TAP)&&!s.c[i].stun){St st=stats(s,g,i,false);d-=std::max(0,st.t);bl++;} LOG("      overrun: %d attackers on us, %.0f damage, life %d\n",k,d,s.life); if(all)for(int q=0;q<3;q++)if(q!=j&&!s.o[q].dead){s.o[q].life=0;oppCheck(s,q,false);} for(int i=0;i<n;i++)p.c[at[i]].f|=OTAP;
  if(d>=s.life&&coffin(s))return; if(d>0)s.life-=(int)d; if(s.life<=0&&!s.won){s.dead=true;s.deadT=s.turn;s.cdead=1;} return; }
 if(UU(s,125+j,t,0)<.4&&coffin(s))return; s.dead=true;s.deadT=s.turn;s.cdead=1; }
// our instants in the turn of opponent j with the mana left over
static int lastBefore(const State&s){ for(int q=1;q<=3;q++){int j=((s.seat-q)%3+3)%3;if(!s.o[j].dead)return j;} return -1; }
static Cost costOf(const State&s,int id);
static void payExtra(State&s,int id);
static void window(State&s,int j){ bool last=j==lastBefore(s); double thr=last?G.par.rw:G.par.rx; for(int it=0;it<3;it++){ int bx=-1,bo=-1,bt=-1;double bv=thr; bool seen[2]={0};(void)seen; for(int i=0;i<s.nh;i++){int x=s.hand[i]; if(!isRem(x)||!(is(x,INS)||x==ICEBERG||x==DOWNP)||x==PHANTOM)continue; if(x==LAXE&&s.nh<2)continue; int o,t;bestTgt(s,x,o,t);if(o<0)continue; double v=tgtVal(s,o,t)*(t<40?bf(x,s.o[o].c[t]):1)-(x==BEASTW?2:0); const int wd=(t<40&&(s.o[o].c[t].f&OWARD))?2:0; if(x==SWORDS)v-=t<40?.5*s.o[o].c[t].p*.5:0; v-=.1*K[x].mv; if(v<=bv)continue; Cost c=costOf(s,x); c.g+=wd; if(!pay(s,&c,1,false,!heldIn(s,x)))continue; bv=v;bx=x;bo=o;bt=t;} if(bx<0)break; Cost c=costOf(s,bx); if(bt<40&&(s.o[bo].c[bt].f&OWARD))c.g+=2; { const bool hd=heldIn(s,bx); pay(s,&c,1,true,!hd); if(hd)s.nr=0; } payExtra(s,bx); takeHand(s,bx); if(bx==ICEBERG){if(s.np<30)s.p[s.np++]={ICEBERG,0,0};}else if(bx!=DOWNP)toGy(s,bx); LOG("   window (opp %d):\n",j); doRem(s,bx,bo,bt); }
 if(last){ { int e=crIdx(s,EVIE); Cost c;c.g=1; int w=worstHand(s); if(e>=0&&!(s.c[e].fl&(TAP|SICK))&&!s.c[e].stun&&w>=0&&pay(s,&c,1,true)){ s.c[e].fl|=TAP; LOG("   Evie loots\n"); draw(s,1); discard(s); } }
  for(int id:{(int)GEARH,(int)ROOFA,(int)TYLEEC,(int)HIREDB,(int)HERALD}){ if(!inHand(s,id)||s.nc>=30||(is(id,LEG)&&legIn(s,id)))continue; Cost c=K[id].cost; if(!pay(s,&c,1,true,false))continue; takeHand(s,id); LOG("   flash %s\n",K[id].name); int q=addCr(s,id,false); etb(s,id,q,false); }
  for(int i=s.nc-1;i>=0;i--)if(s.c[i].id==STELDER){ rmAt(s.c,s.nc,i); toGy(s,STELDER); fetchBasic(s,true); shuffleLib(s); LOG("   Sakura-Tribe Elder fetches a land\n"); }
  Cost two; two.g=2; while(s.clue>0&&pay(s,&two,1,true,false)){s.clue--;LOG("   Clue\n");draw(s,1);} ravFlush(s); } }
