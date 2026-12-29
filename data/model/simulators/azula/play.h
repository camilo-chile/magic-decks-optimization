#pragma once
#include "core.h"
// threats we may answer
enum {TH_SPOT=0,TH_EDICT,TH_WIPE,TH_CTR,TH_DIS,TH_CC,TH_CP,TH_CS,TH_CG,TH_ENG,TH_CRE};
struct Threat{int kind;bool ability;bool crSpell;bool ench;int code;int from;int who=-1;};
static double gain(const State&s,int id,int k,int X);
static double cv(const State&s,int id);
static bool castSpell(State&s,int id,int src,int X,int kick,bool alt,int var);
static void resolve1(State&s,int id,int X,int idx,int k);
static bool protect(State&s,Threat th,double val,bool cheap=false);
static void enterPerm(State&s,int id,bool tok,int kick);
static double pvc(const State&s,int id);
static double pLeak(const State&s,int tax);
static double mageV(const State&s);
static int tryWin(State&s);
static void window(State&s,bool post);
// ---------------- zones
static void die(State&s,const char*why){if(!s.won&&!s.dead){s.dead=true;s.deadT=s.turn;s.how=why[0]=='d'?20:why[0]=='a'?21:22;LOG("   ### WE LOSE: %s\n",why);}}
static void winNow(State&s,int how,const char*why){if(!s.won&&!s.dead){s.won=true;s.winT=s.turn;s.how=how;LOG("   *** WE WIN turn %d: %s\n",s.turn,why);}}
static void shuffleLib(State&s){u64 key[100];s.shuf++;int idx[100];for(int i=0;i<s.nl;i++){key[i]=H(s.seed,1000+s.shuf,s.lib[i],7);idx[i]=i;}std::sort(idx,idx+s.nl,[&](int a,int b){return key[a]<key[b];});u8 t[100];for(int i=0;i<s.nl;i++)t[i]=s.lib[idx[i]];memcpy(s.lib,t,s.nl);}
static void toGy(State&s,int id){if(!is(id,TKN)&&s.ng<138)s.gy[s.ng++]=(cid)id;}
static void toHand(State&s,int id){if(s.nh<126)s.hand[s.nh++]=(cid)id;}
static void takeHand(State&s,int id){for(int k=0;k<s.nh;k++)if(s.hand[k]==id){rmAt(s.hand,s.nh,k);return;}}
static void gyTake(State&s,int id){for(int i=0;i<s.ng;i++)if(s.gy[i]==id){rmAt(s.gy,s.ng,i);return;}}
static inline void touch(State&s,int slot){s.touch[slot>>6]|=1ULL<<(slot&63);}
static void drainRaven(State&s); // Raven Eagle: the second card drawn in each turn
static void draw(State&s,int n){for(int i=0;i<n;i++){if(s.nl==0){die(s,"empty library");return;}int sl=s.lib[--s.nl];touch(s,sl);int id=G.deck[sl];toHand(s,id);s.nDraw++;s.stDraw++;LOG("        draw %s\n",K[id].name);if(++s.nDt==2)drainRaven(s);}}
static bool libTake(State&s,int id){for(int i=0;i<s.nl;i++)if(G.deck[s.lib[i]]==id){rmAt(s.lib,s.nl,i);s.tutored=true;return true;}return false;}
static void putTop(State&s,int id){for(int q=98;q>=0;q--){if(G.deck[q]!=id)continue;bool in=false;for(int z=0;z<s.nl;z++)in|=s.lib[z]==q;if(!in){s.lib[s.nl++]=(u8)q;return;}}}
static void putBottom(State&s,int slot){for(int i=s.nl;i>0;i--)s.lib[i]=s.lib[i-1];s.lib[0]=(u8)slot;s.nl++;}
static bool exiled(const State&s,int id){for(int i=0;i<s.npl;i++)if(s.ply[i]==id)return true;if(s.thxOpen)for(int i=0;i<s.nt;i++)if(s.thx[i]==id)return true;return false;} // playable from exile, not in the hand
static void eot(State&s){for(int i=s.nc-1;i>=0;i--){s.c[i].pp=s.c[i].pt=0;s.c[i].fl&=~(TFS|TEV|THEX|THASTE|TTRM);if(s.c[i].id==T_ELEM)rmAt(s.c,s.nc,i);}s.revolt=false;s.dmgCr=false;} // "until end of turn" and "this turn" end with every turn
static void openThx(State&s){if(s.lostLife&&s.nt>0&&!s.thxOpen){s.thxOpen=true;for(int i=0;i<s.nt&&s.nh<120;i++)s.hand[s.nh++]=s.thx[i];}}
static int worst(const State&s){int w=-1;double b=1e9;for(int i=0;i<s.nh;i++){if((s.npl||s.thxOpen)&&exiled(s,s.hand[i]))continue;double v=cv(s,s.hand[i]);if(v<b){b=v;w=i;}}return w;}
static void discardWorst(State&s){int i=worst(s);if(i<0)return;LOG("        discard %s\n",K[s.hand[i]].name);toGy(s,s.hand[i]);rmAt(s.hand,s.nh,i);}
// additional costs are paid too when a spell is cast without paying its mana cost; false = it cannot be cast
static bool canExtra(const State&s,int id){return s.nh>=((id==BIGSCORE||id==THRILL||id==LAXE)?1:id==REUNION?2:0);}
static void payExtra(State&s,int id){if(id==BIGSCORE||id==THRILL||id==LAXE)discardWorst(s);if(id==REUNION){discardWorst(s);discardWorst(s);}if(id==BTRI){int w=worst(s);if(w>=0&&cv(s,s.hand[w])<1.0)discardWorst(s);else s.life-=3;}}
// ---------------- combo lines
struct Line{int a,b,c;}; static const Line LN[]={{NREV,FSEARCH,0},{NREV,TURN,0},{NREV,SKA,0},{RTF,SKA,0},{RTF,ARCH,0},{SNAP,DUAL,0},{DUAL,EIP,0},{MALICE,DUAL,BOMB},{GODO,HELMH,0},{ALARM,KNIGHT,0}};
static bool have(const State&s,int id){return inHand(s,id)||(is(id,CR)?crIdx(s,id)>=0:permIdx(s,id)>=0);}
static double bonus(const State&s,int x){ if(!G.par.combo)return 0; double b=0;int cnt=0; for(const Line&l:LN){ if(G.par.norev&&l.a==NREV)continue; if(x!=l.a&&x!=l.b&&x!=l.c)continue; if(l.a==GODO){ if(x==GODO&&(inLib(s,HELMH)||have(s,HELMH))){b=std::max(b,2.5);cnt++;} if(x==HELMH&&have(s,GODO)){b=std::max(b,4.0);cnt++;} continue;}
  int miss=0;bool ok=true;for(int y:{l.a,l.b,l.c}){if(!y||y==x)continue;if(have(s,y))continue;if(!inLib(s,y)){ok=false;break;}miss++;} if(!ok)continue; cnt++; double v=G.par.pp[miss==0?18:miss==1?19:20]; b=std::max(b,v);} return cnt?b+.25*(cnt-1):0;}
static double holdBase[NCARD];static bool holdVal[NCARD]; // holdVal: the keep value comes from the board value of the permanent, scaled by the general weight pp32
static void initHold(){for(int i=0;i<NCARD;i++){double v=K[i].val*.62;if(is(i,ROCK))v=3;holdBase[i]=v;holdVal[i]=!is(i,ROCK|LAND);}
 auto S=[&](double v,std::initializer_list<int> l){for(int i:l){holdBase[i]=v;holdVal[i]=false;}};
 S(2.6,{BRAINST,OPT,CONSIDER,EXPEDITE,FISTS,CRESC,ENERGY,AUGURY,MIRRODIN,PONDER,ENIGMA,NEONATE,SOLSTICE});S(1.6,{CUNNING,COMINGHOT,LOOTING,REUNION,TINSIDE,ALWAYSLIES,MALICE,AMOK,AGNIKAI,FURY});
 S(3.5,{THIRST,BIGSCORE,THRILL,ABANDON,ESCDET,WRENNR,NOTION});S(4.2,{FOF,PULL,WLESSON,EAGLE,TEACH,SOLVE,DTUTOR});S(3,{SHRED,ENTOMB,RHAND});S(2.4,{FSEARCH,SNAP,TURN,NREV,RTF});
 S(3.2,{SWAN,NEGATE,LEAK,SWAT,REDIRECT,RLIGHT,MISCHIEF,OCTO});S(2.6,{QUENCH,PIERCE,GETOUT,DENY});
 S(3,{TERMINATE,BTRI,HACT,GRASP,GFT,DOWNFALL,MURDER,DERISION,WARP,DOWNPOUR,KCMD,ABRADE});S(2.4,{UPRICE,PUSH,MCUT,SOLDOUT,LSTRIKE,LAXE,FORDING,UNEXPL,LOSTDAYS,ZEXILE,TAKEDOWN,FBLESSON,MISTHIOS,VOLT,ROKUM,FEED,HONEST,UNSCREAM});S(3.2,{IMPRISON});
 S(3.6,{COMET});S(3,{EDOM,BANEFIRE});S(3.2,{EIP});S(2.4,{OVERP,FNATTACKS});S(3,{GALE,SOOT,BLACKSUN,BLASACT,INUNDATE,CHAINR});S(2.2,{WBAUBLE});S(2.6,{GLIMPSE});S(1,{SPYNET});S(3.6,{UNISURV});S(2.2,{RESTART});S(2.4,{DRILL,SWTRAP,TRANQ});S(3,{METEOR});S(2,{RAGS,VAPORS,DECREE});}
// keep value of a card in hand (the X spells win alone: a Kolaghan's Command in hand does not replace them)
static bool remCard(int id){switch(id){case TERMINATE:case BTRI:case HACT:case GRASP:case GFT:case UPRICE:case PUSH:case DOWNFALL:case MURDER:case DERISION:case MCUT:case SOLDOUT:case WARP:case ZEXILE:case DOWNPOUR:case ABRADE:case FORDING:case UNEXPL:case LOSTDAYS:case TAKEDOWN:case LSTRIKE:case LAXE:case ROKUM:case MISTHIOS:case VOLT:case IMPRISON:case HONEST:case UNSCREAM:case FEED:case SOOT:case GALE:case BLACKSUN:case BLASACT:case RAGS:case VAPORS:case INUNDATE:case AGNIKAI:case DECREE:case CHAINR:case DRILL:case SWTRAP:case TRANQ:return true;}return false;}
static double cv(const State&s,int id){ int M=manaTotal(s); if(is(id,LAND)){int h=0;for(int i=0;i<s.nh;i++)h+=is(s.hand[i],LAND);int t=s.ln+h;double v=(t<=4?6.5:t<=6?3.4:t<=8?1.2:.6)*G.par.pp[21];if(id==SLOUGH||id==SANDBAR)v=std::max(v,1.6);u8 hv=coloursHave(s);if((L[id].mask&~hv)&&t<=7)v+=.8;return v;}
 double v=holdBase[id]; if(holdVal[id])v*=G.par.pp[32]; if(is(id,ROCK))v=M<=3?5:M<=5?2.8:.9; if(id==AZULA)return 20; if(id==FAMILIAR||id==GOBELEC||id==MENTOR)v=M<=4?3.2:1.6;
 v-=G.par.pp[22]*std::max(0,K[id].mv-(M+1)); v+=bonus(s,id); if(id==LEAK)v*=std::min(1.15,pLeak(s,3)/.75);if(id==QUENCH||id==PIERCE)v*=std::min(1.15,pLeak(s,2)/.62); if(id==FURY){int a=cmdIdx(s);if(a>=0)for(int j=0;j<3;j++)if(!s.o[j].dead&&std::min<int>(21-s.o[j].cmdDmg,s.o[j].life)<=4*stats(s,a).p){v+=3;break;}} if(id==COMET||id==EDOM||id==KCMD||id==LSTRIKE||id==VOLT){int f=0;for(int i=0;i<s.nh;i++){int x=s.hand[i];f+=x!=id&&(x==COMET||x==EDOM||((id==KCMD||id==LSTRIKE||id==VOLT)&&(x==KCMD||x==LSTRIKE||x==VOLT)));}bool line=(inHand(s,NREV)&&(inHand(s,FSEARCH)||inHand(s,TURN)||crIdx(s,SKA)>=0))||(inHand(s,RTF)&&(crIdx(s,SKA)>=0||crIdx(s,ARCH)>=0));if(line&&!f)v+=6;else if(!f&&s.nl<45)v+=1.0;} if(is(id,LEG)&&!spellIS(id)&&have(s,id)){int n=0;for(int i=0;i<s.nh;i++)n+=s.hand[i]==id;if(is(id,CR)?crIdx(s,id)>=0:permIdx(s,id)>=0)v*=.2;} if(is(id,INS|SOR|AURA)&&remCard(id))v*=G.par.pp[13]; return v*G.sc[id]*G.keep[id];}
// ---------------- opponents
static const double FRV[7]={0,0,0,2.5,2.5,0,0}; // Krenko and Ghyrson are killed first (shared table)
static double oval(const Oc&c){if(c.f&OFROG)return .5;if(c.f&OTOK)return .3+G.par.pp[0];return G.par.pp[25]+G.par.pp[0]*c.p+((c.f&OFLY)?.5:0)+((c.f&OCMD)?G.par.pp[8]+(NOWT>=7?G.par.pp[29]:0)+(c.k?FRV[c.k&15]:0):0)+((c.f&OENG)?G.par.pp[24]+(NOWT>=7?G.par.pp[30]:0):0)+((c.f&OLOCK)?G.par.pp[23]:0);}
static bool locked(const State&s){for(int o=0;o<3;o++){const Opp&p=s.o[o];if(p.dead)continue;if(p.lkA||p.lkE)return true;for(int i=0;i<p.n;i++)if((p.c[i].f&OLOCK)&&!(p.c[i].f&OFROG))return true;}return false;} // one spell each turn (Rule of Law and the like)
static bool mayCast(const State&s){return s.nCast<1||!locked(s);}
static void killEng(State&s,int o,bool art,bool bounce=false){Opp&p=s.o[o];i8&l=art?p.lkA:p.lkE;i8&e=art?p.engA:p.engE;if(l){l--;if(bounce)p.bk[art?2:3]++;LOG("        a lock piece of opponent %d leaves\n",o);}else if(e){e--;if(bounce)p.bk[art?0:1]++;LOG("        an engine of opponent %d leaves\n",o);}}
static void oppCheck(State&s,int o,bool byMe=true){Opp&p=s.o[o];if(p.dead)return;if(p.life>0&&p.cmdDmg<21)return;p.dead=true;p.n=0;for(int i=0;i<s.nc;i++)if(s.c[i].def==o)s.c[i].nb=0;if(s.monarch==o+1)s.monarch=byMe?0:-1;LOG("   *** opponent %d out (%s)\n",o,byMe?"us":"others");if(!nAlive(s))winNow(s,byMe?1:2,"last opponent out");}
static void burnFace(State&s,int o,int n){Opp&p=s.o[o];if(p.dead||n<=0)return;p.life-=n;s.lostLife=true;oppCheck(s,o);}
static void pingAll(State&s,int n){for(int j=0;j<3;j++)burnFace(s,j,n);}
static void artIn(State&s,int n){int k=crCnt(s,FWEAVER);if(k&&n>0&&!s.won)pingAll(s,k*n);} // Reckless Fireweaver
static void drainRaven(State&s){for(int i=0,m=s.nc;i<m&&i<s.nc&&!s.won;i++)if(s.c[i].id==RAVEN){LOG("      Raven Eagle drains 1\n");s.life++;pingAll(s,1);}}
// Raven Eagle enters or attacks: a creature card is in some graveyard with a chance that grows with the turn (graveyards of the opponents are not tracked); ours counts when it holds a creature
static void ravenExile(State&s,int i){bool c=UU(s,597,s.turn,i)<std::min(.9,.35+.12*(s.turn-3));for(int g=0;g<s.ng&&!c;g++)if(is(s.gy[g],CR)&&K[s.gy[g]].val<3.5){gyTake(s,s.gy[g]);c=true;}if(c){s.clue++;artIn(s,1);}}
// code 1 destroy 2 exile 3 bounce 4 neutralise 5 tuck
static double rmVal(const Oc&c,int code){double v=oval(c);if(c.f&OTOK)return code==4||code==6?.6:v;if(code==3)return .5*v;if((c.f&OCMD)&&code!=4&&code!=6)return v-.8;return v;}
static void rmOpp(State&s,int o,int i,int code){Opp&p=s.o[o];if(i<0||i>=p.n){
#ifdef CHK
 printf("STALE rmOpp %d %d n %d\n",o,i,p.n);fflush(stdout);*(volatile int*)0=0;
#endif
 return;}Oc c=p.c[i];LOG("        -> opponent %d %d/%d%s%s%s\n",o,c.p,c.t,(c.f&OCMD)?" (commander)":"",(c.f&OTOK)?" token":"",code==3?" bounced":code==4?" neutralised":" removed");
 if(code==4){p.c[i].f|=OFROG;p.c[i].f&=~(OCMD|OENG|OFLY|OHEX|OLOCK);p.c[i].p=1;p.c[i].t=1;if(c.f&OCMD){p.cmd=2;p.c[i].k|=64;}return;}
 for(int w=0;w<s.nc;w++){Cr&q=s.c[w];if(q.def!=o||!q.nb)continue;for(int z=0;z<q.nb;){if(q.b[z]==i){for(int y=z;y+1<q.nb;y++)q.b[y]=q.b[y+1];q.nb--;q.fl|=USED;}else{if(q.b[z]>i)q.b[z]--;z++;}}}
 rmAt(p.c,p.n,i);if(code==1&&!(c.f&OTOK)){int z=crCnt(s,SENTINELS);if(z)for(int q=0;q<s.nc;q++)s.c[q].ctr=(i8)std::min(100,s.c[q].ctr+z);}if(c.f&OTOK)return;if(code==6){if(c.f&OCMD)p.cmd=2;return;}if(c.k&64){p.cmd=0;p.cmdNext=(i8)(s.turn+1+(code==3?0:p.cmdTax));if(code!=3)p.cmdTax++;return;}if(c.f&OCMD){p.cmd=0;p.cmdC=c;p.cmdNext=(i8)(s.turn+1+(code==3?0:p.cmdTax));if(code!=3)p.cmdTax++;else p.bcmd=true;return;}
 if(c.k&16){c.k=0;c.p-=3;} // an overrun bonus does not come back
 if(code==1&&p.prof==TVL&&p.nb<6&&UU(s,950+o,s.turn,p.nb+8*i)<.5){c.f&=~(OTAP|OSTUN);p.back[p.nb++]=c;return;} // Teval's graveyard brings half of what dies back
 if(code==3&&p.nb<6){c.f&=~(OTAP|OSTUN);c.k|=32;p.back[p.nb++]=c;}}
static int glamPower(const State&s){for(int i=0;i<s.nc;i++)if(s.c[i].eq&EG)return std::max(0,stats(s,i).p);return 0;}
static thread_local bool RSLV=false; // a spell is resolving: its cost is already paid
static bool multicol(int id){int m=0;for(int q=1;q<8;q++)if(K[id].cost.r[q])m|=q;return popc(m)>=2;}
static Cost effCost(const State&s,int id,int X,int kick,bool alt);
// The Last Agni Kai: our strongest creature that survives the fight (damage of a first fight stays on it as lost toughness)
static int fighter(const State&s,int dmg){int b=-1,p=0;for(int i=0;i<s.nc;i++){St st=stats(s,i);if(st.p>p&&(st.t>dmg||(st.kw&INDES))){p=st.p;b=i;}}return b;}
static int fightP(const State&s,int dmg){int f=fighter(s,dmg);return f<0?0:stats(s,f).p;}
// how a spell deals with a creature: 0 = cannot
static int rmCode(const State&s,int id,const Oc&c,int X){ if((c.f&OHEX)&&!(id==SOOT))return 0; if((c.f&ONMUL)&&multicol(id))return 0; switch(id){
 case TERMINATE:case BTRI:case GRASP:case DOWNFALL:case MURDER:case DERISION:case MCUT:case FEED:return 1; case GFT:return (c.f&OART)?0:1;case HACT:return (c.f&OCTR)?0:1;case UPRICE:return (c.f&(OMUL|OART))?0:1;
 case PUSH:return c.mv<=(s.revolt?4:2)?1:0;case ABRADE:case LSTRIKE:case MISTHIOS:case VOLT:return c.t<=3?1:0;case KCMD:return c.t<=2?1:0;case FBLESSON:return c.t<=(X?5:2)?1:0;case LAXE:return c.t<=5?1:0;case ROKUM:case COMET:case EDOM:case BANEFIRE:return c.t<=X?1:0;
 case SOLDOUT:case ZEXILE:return 2;case SNAP:case UNEXPL:case FORDING:case ESCDET:case VENSER:return 3;case TAKEDOWN:return c.t<=4?1:0;case ALWAYSLIES:case NEONATE:return c.t<=1?1:0;case LOSTDAYS:case WARP:return 5;case IMPRISON:return 6;case DOWNPOUR:case HONEST:case UNSCREAM:return 4;
 case AGNIKAI:return c.t<=fightP(s,c.p)?1:0;case DRILL:return (c.f&OART)?1:0;case SWTRAP:return c.t<=3?1:0;case METEOR:return 1;case TRANQ:return 3;} return 0;}
static bool canBlk(const Oc&b,int kw){if(b.f&(OTAP|OSTUN))return false;if(kw&UNB)return false;if((kw&FLY)&&!(b.f&OFLY))return false;if((kw&FEAR)&&!(b.f&(OBLK|OART)))return false;return true;}
struct Tg{double v;int o,i,code;};
static int targets(const State&s,int id,int X,Tg*t){int n=0;int ci=s.inCombat&&!s.post?cmdIdx(s):-1;int kw=ci>=0?stats(s,ci).kw:0;for(int o=0;o<3;o++){const Opp&p=s.o[o];if(p.dead)continue;for(int i=0;i<p.n;i++){int c=rmCode(s,id,p.c[i],X);if(!c)continue;if((p.c[i].f&OWARD)&&manaAvail(s)<2+(RSLV?0:effCost(s,id,X,0,false).tot()))continue;double v=rmVal(p.c[i],c);if(ci>=0&&o==s.cdef&&(s.c[ci].fl&ATT)&&canBlk(p.c[i],kw)&&p.c[i].p>=2)v+=1.0;if(n<66)t[n++]={v,o,i,c};}}
 std::sort(t,t+n,[](const Tg&a,const Tg&b){return a.v>b.v||(a.v==b.v&&(a.o<b.o||(a.o==b.o&&a.i<b.i)));});return n;}
static double remGain(const State&s,int id,int k,int X=0){Tg t[70];int n=targets(s,id,X,t);double v=0;for(int i=0;i<n&&i<k;i++)v+=t[i].v;return v;}
static bool remBest(State&s,int id,int X=0){Tg t[70];int n=targets(s,id,X,t);if(!n)return false;if(s.o[t[0].o].c[t[0].i].f&OWARD){Cost w;w.r[0]=2;if(!pay(s,w)){LOG("        ward counters it\n");return false;}}rmOpp(s,t[0].o,t[0].i,t[0].code);return true;}
static double engVal(const State&s,bool art,int*o=nullptr){double b=0;for(int j=0;j<3;j++)if(!s.o[j].dead){double v=(art?s.o[j].lkA:s.o[j].lkE)>0?std::min(9.0,G.par.pp[23]):(art?s.o[j].engA:s.o[j].engE)>0?G.par.pp[20]+.15*s.turn:0;if(v>b){b=v;if(o)*o=j;}}return b;}
// ---------------- costs
static Cost effCost(const State&s,int id,int X=0,int kick=0,bool alt=false){Cost c=K[id].cost;switch(id){case RTF:c.r[0]+=1;break;case CHALICE:c.r[0]+=(i8)(2*kick);break;case RLIGHT:if(!alt)c.r[0]+=2;break;case SWAT:if(alt)c=Cost();break;
  case EAGLE:if(alt)c=parseCost("1U");break;case OVERP:if(alt)c=parseCost("2R");break;case HARLEQ:case RESTART:if(alt)c=parseCost("1B");break;case TEACH:if(alt)c=parseCost("5B");break;case SOLSTICE:if(alt)c=parseCost("6R");break;case FNATTACKS:if(alt)c=parseCost("8R");break;case LOOTING:if(alt)c=parseCost("2R");break;}
 if(K[id].hasX)c.r[0]+=(i8)std::min(100,X);if(id==COMET)c.r[0]+=(i8)kick;if(id==FBLESSON&&X)c.r[0]+=4;int red=0;
 if(id==THOUGHTM)red+=nArt(s);if(K[id].ub||K[id].ur)red+=crCnt(s,FAMILIAR);if(spellIS(id)){red+=crCnt(s,GOBELEC)+crCnt(s,MENTOR);red+=glamPower(s);if(is(id,INS)&&permIdx(s,CLOUDKEY)>=0)red++;}
 if(id==BLASACT){int n=s.nc;for(int j=0;j<3;j++)n+=s.o[j].n;red+=n;}if(id==MCUT)red+=std::min(4,s.ng);if(id==UNISURV){int n=0;for(int i=0;i<s.np;i++)n+=!s.p[i].tap&&is(s.p[i].id,ART)&&!is(s.p[i].id,ROCK);for(int i=0;i<s.nc;i++)n+=is(s.c[i].id,ART)&&!(s.c[i].fl&TAP);red+=std::min(n+s.clue,std::max(0,X));}
 c.r[0]=(i8)std::max(0,c.r[0]-red);return c;}
static int maxX(const State&s,int id,int kick=0,const Cost*res=nullptr){int hi=manaAvail(s)+glamPower(s)+3;hi=std::min(hi,90);for(int x=hi;x>=0;x--){Cost c=effCost(s,id,x,kick);if(can(s,c,res))return x;}return -1;}
// ---------------- our losses
static double myVal(const State&s,int i){const Cr&c=s.c[i];int id=c.id;if(id==AZULA)return (c.fl&TOK)?6:8+.8*std::min(4,s.casts);if(id==GODO)return (permIdx(s,HELMH)>=0||c.eq&EHH)?8:3.5;if(id==ARCH)return 7;if(id==SKA)return 6.5;if(id==OZAI)return 7;return K[id].val*.75+.5;}
static void loseEquip(State&s,int i){(void)s;s.c[i].eq=0;}
// Electro leaves: everything when it kills, otherwise the mana that would be lost and what the best card in hand does not need. Treasures only for a kill
static void electroX(State&s){int o=-1;for(int j=0;j<3;j++)if(!s.o[j].dead&&(o<0||s.o[j].life<s.o[o].life))o=j;if(o<0)return;auto fit=[&](int x){for(;x>0;x--){Cost k;k.r[0]=(i8)x;if(can(s,k))break;}return x;};int L=s.o[o].life,X=0;
 if(manaAvail(s)>=L&&fit(std::min(L,100))==L)X=L;const int tr=s.treas;if(!X){s.treas=0;int all=fit(std::min(100,manaAvail(s)));int fl=0;if(!banks(s))for(int m=0;m<8;m++)fl+=s.pool[m];if(s.inCombat)fl+=s.fire;int keep=0;for(int i=0;i<s.nh;i++){int id=s.hand[i];if(is(id,LAND)||is(id,CR|ART|ENC|PW|SOR)&&!is(id,FLASH)&&!s.inCombat)continue;int c=effCost(s,id,K[id].hasX?4:0).tot();if(c<=all)keep=std::max(keep,c);}X=std::max(std::min(fl,all),all-keep);}
 if(X>0){Cost k;k.r[0]=(i8)X;if(pay(s,k)){LOG("      Electro deals %d on leaving\n",X);if(tr!=s.treas&&s.treas==0&&X<L)s.treas=tr;burnFace(s,o,X);return;}}if(X<L)s.treas=tr;}
static thread_local bool NOREGEN=false;
static void loseCr(State&s,int i,int code){if(i<0||i>=s.nc){
#ifdef CHK
 printf("STALE loseCr %d n %d\n",i,s.nc);fflush(stdout);*(volatile int*)0=0;
#endif
 return;}if(code==1&&(stats(s,i).kw&INDES)){LOG("      %s is indestructible\n",K[s.c[i].id].name);return;}if(code==1&&!NOREGEN&&s.c[i].id==FAMILIAR&&(!s.inCombat||s.post)){Cost rg=parseCost("1B");if(can(s,rg)){pay(s,rg);s.c[i].fl|=TAP;s.c[i].nb=0;s.c[i].fl&=~ATT;LOG("      Nightscape Familiar regenerates\n");return;}}Cr c=s.c[i];const bool dies=code==1||code==5;LOG("      we lose %s%s\n",K[c.id].name,(c.fl&TOK)?" (token)":"");int m=c.id==ELECTRO?1:0;int pw=std::max(0,stats(s,i).p);bool mask=c.eq&EM;loseEquip(s,i);rmAt(s.c,s.nc,i);s.revolt=true;if(c.id==TYLEE)for(int j=0;j<3;j++)for(int q=0;q<s.o[j].n;q++)s.o[j].c[q].f&=~OSTUN;
 if(permIdx(s,BOMB)>=0){int o=-1;for(int j=0;j<3;j++)if(!s.o[j].dead&&(o<0||s.o[j].life<s.o[o].life))o=j;if(o>=0)burnFace(s,o,1);if(s.won)return;}
 if(m)electroX(s);
 if(dies&&mask&&s.life>pw+12){s.life-=pw;draw(s,pw);} if(c.id==SOLEMN&&dies&&!(c.fl&TOK))draw(s,1); if(c.id==EVIE)s.rc=s.rc;
 if(c.fl&TOK||is(c.id,TKN))return; if(c.id==AZULA){s.cz=true;for(int q=0;q<s.nc;q++)if(s.c[q].id==LWAX)s.c[q].ctr=0;return;} if(c.id==DSWARM&&dies){for(int g=0;g<s.ng;g++)if(is(s.gy[g],LES)){draw(s,1);break;}} if(code==3)toHand(s,c.id);else if(code!=2)toGy(s,c.id);}
static int addCr(State&s,int id,bool tok){if(s.nc>=35)return -1;Cr c{};c.id=(cid)id;c.fl=SICK|(tok?TOK:0);if(id==CRAWLER)c.ctr=3;s.c[s.nc++]=c;if(permIdx(s,ALARM)>=0){for(int i=0;i<s.nc;i++)s.c[i].fl&=~TAP;for(int j=0;j<3;j++)for(int i=0;i<s.o[j].n;i++)s.o[j].c[i].f&=~OTAP;}return s.nc-1;}
static int eqBit(int id){return id==BOOTS?EB:id==CHELM?EH:id==CLOAK?EC:id==FOOTB?EF:id==GLAM?EG:id==HELMH?EHH:id==MASK?EM:id==GLIDER?EGL:id==GAUNT?EGA:0;}
static int eqCost(int id){return id==BOOTS||id==CHELM||id==CLOAK?1:id==MASK?3:id==HELMH?5:2;}
static void attach(State&s,int bit,int ci){for(int i=0;i<s.nc;i++)s.c[i].eq&=~bit;if(ci>=0)s.c[ci].eq|=bit;}
// ---------------- spell triggers
static void mageFor(State&s){int a=crCnt(s,ARCH),k=crCnt(s,SKA);if(a&&s.nl>a)draw(s,a);else if(a)draw(s,a);if(k){s.treas=std::min(100,s.treas+k);artIn(s,k);}}
static void etb(State&s,int id,int ci,bool tok);
static void orvar(State&s,int id){switch(id){case OCTO:case EXPEDITE:case FISTS:case CRESC:case CUNNING:case COMINGHOT:case TINSIDE:case AMOK:case FURY:case MALICE:case ENIGMA:break;default:return;}for(int q=crCnt(s,ORVAR);q>0;q--){int b=0;double v=0;for(int i=0;i<s.nc;i++){int x=s.c[i].id;if(!is(x,LEG|TKN)&&K[x].val>v){v=K[x].val;b=x;}}if(b){LOG("      Orvar copies %s\n",K[b].name);int c=addCr(s,b,true);etb(s,b,c,true);}}}
static void castTriggers(State&s,int id){orvar(s,id);s.nCast++;if(!is(id,CR)){for(int i=0;i<s.nc;i++)if(s.c[i].id==TYLEE||s.c[i].id==MENTOR){s.c[i].pp++;s.c[i].pt++;}for(int q=crCnt(s,SEEDSHARK);q>0&&s.nInc<16;q--)s.inc[s.nInc++]=(i8)K[id].mv;}if(spellIS(id)){int e=crCnt(s,ELECTRO);if(e)s.pool[4]=(i8)std::min(100,s.pool[4]+e);for(int i=0;i<s.nc;i++)if(s.c[i].id==THERMO&&!(s.c[i].fl&SICK))pingAll(s,1);
  int r=permIdx(s,RECORD);if(r>=0){s.p[r].ctr++;if(s.p[r].ctr>=7){s.p[r].ctr=0;s.life-=20;LOG("      Cursed Recording: 20 damage to us (life %d)\n",s.life);if(s.life<=0)die(s,"Cursed Recording");}}
  mageFor(s);}
 if(s.nCast==2)for(int i=0;i<s.nc;i++)if(s.c[i].id==MALCOLM)s.clue++;if(historic(id)&&crIdx(s,JHOIRA)>=0)draw(s,1);
 if(K[id].ur&&crIdx(s,ZUKOAH)>=0)addCr(s,T_BODY,true);}
// opponents counter our spell? w = how much they want to
static bool oppCounters(State&s,int id,double w){for(int q=0;q<3;q++){int o=(s.turn+q+s.rc)%3;Opp&p=s.o[o];if(p.dead||p.nCtr<=0)continue;s.rc++;if(UU(s,500+s.turn,s.rc*4+o,id)<w){p.nCtr--;LOG("      opponent %d counters %s\n",o,K[id].name);Threat th{TH_CTR,false,false,false,0,o};if(protect(s,th,std::max(3.0,w*9)))continue;return true;}}return false;}
