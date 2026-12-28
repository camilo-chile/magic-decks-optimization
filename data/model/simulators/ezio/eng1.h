#pragma once
#include <cstdio>
#include <cstdint>
#include <cstring>
#include <cstdlib>
#include <cmath>
#include <vector>
#include <string>
#include <algorithm>
#include <thread>
#include <fstream>
#include <map>
#include <intrin.h>
typedef uint8_t u8; typedef uint16_t u16; typedef int8_t i8; typedef uint32_t u32; typedef uint64_t u64;
enum {CR=1,LEG=2,ART=4,ENC=8,SAG=16,INS=32,SOR=64,ASN=128,EQP=256,ROCK=512,TKN=1024,LAND=2048,BASIC=4096,PW=8192,VEH=16384};
enum {FLY=1,MEN=2,DT=4,FS=8,DS=16,HASTE=32,VIG=64,LL=128,UNB=256,TRM=512,HEX=1024,FEAR=2048,WARD=4096,SKK=8192,IND=1<<14,PBIG=1<<15,ISLW=1<<16,REA=1<<17,DEFN=1<<18};
enum Id {
#define X(id,n,c,t,p,q,k,f,v) id,
#include "cards.h"
CARDS
#undef X
NCARD};
struct Cost{ i8 c[5]={0,0,0,0,0}; i8 g=0; bool hq=false; i8 h=0,y=0,z=0; int tot()const{return c[0]+c[1]+c[2]+c[3]+c[4]+g+h+y+z;} };
static Cost parseCost(const char*s){Cost r; const char*W="WUBRG"; for(;*s;s++){ if(*s=='X')continue; if(*s=='H'){r.h++;continue;} if(*s=='Y'){r.y++;continue;} if(*s=='Z'){r.z++;continue;} const char*q=strchr(W,*s); if(q) r.c[q-W]++; else r.g+=*s-'0';} return r;}
struct Card{ const char*name; Cost cost; int type; int p,t; int kw; bool hasFr; Cost fr; double val; int mv; };
static Card K[NCARD];
static void initCards(){ int i=0;
#define X(id,n,c,ty,p_,t_,k,f,v) { Card&x=K[i++]; x.name=n; x.cost=parseCost(c); x.type=ty; x.p=p_; x.t=t_; x.kw=k; x.hasFr=f[0]!=0; x.fr=parseCost(f); x.val=v; x.mv=x.cost.tot(); x.fr.hq=x.hasFr; x.cost.hq=x.hasFr||((ty)&ASN);}
CARDS
#undef X
}
static inline bool is(int id,int t){return (K[id].type&t)!=0;}
static inline bool historic(int id){return (K[id].type&(LEG|ART|SAG))!=0;}
// lands: color mask W1 U2 B4 R8 G16 C32 ; subtypes same bit = basic land type
struct Land{ u8 mask; u8 sub; u8 ent; bool pain; };
enum {E_UN=0,E_TAP,E_CHECK,E_BATTLE,E_SHOW,E_FAST,E_LIFE};
static Land L[NCARD]; static u8 chk[NCARD];
static void initLands(){
 auto S=[&](int id,int m,int sub,int e,int c=0,bool p=false){L[id]={(u8)m,(u8)sub,(u8)e,p};chk[id]=(u8)c;};
 const int W=1,U=2,B=4,R=8,G=16,C=32,ANY=31;
 S(COMMAND_TOWER,ANY,0,E_UN);S(ORCHARD,0,0,E_UN);S(ANCESTRY,ANY,0,E_TAP);S(HQ,C,0,E_UN);S(ABSTERGO,C,0,E_UN);S(TUNNEL,C,0,E_UN);
 S(COURTYARD,W|B,0,E_FAST);S(CHAPEL,W|B,0,E_CHECK,W|B);S(CATACOMB,U|B,0,E_CHECK,U|B);S(HOLLOW,U|B,U|B,E_BATTLE);S(DSUMMIT,B|R,0,E_CHECK,B|R);
 S(MARSH,B|R,B|R,E_BATTLE);S(WCEMETERY,B|G,0,E_CHECK,B|G);S(BFORGE,R|W|C,0,E_UN,0,true);S(SFALLS,U|R,0,E_CHECK,U|R);S(HARBOR,G|U,0,E_CHECK,G|U);
 S(PSTREAM,W|U,W|U,E_BATTLE);S(GFORTRESS,W|U,0,E_CHECK,W|U);S(WCHASM,B|G,B|G,E_TAP);S(JSHRINE,R|G|W,0,E_TAP);S(RSUMMIT,R|W,R|W,E_BATTLE);
 S(ESTUARY,U|B,0,E_SHOW,U|B);S(FRUINS,B|R,0,E_SHOW,B|R);S(URIVER,U|B|C,0,E_UN,0,true);S(SSPRINGS,B|R|C,0,E_UN,0,true);S(SRUINS,C,0,E_UN);
 S(CLIFFTOP,R|W,0,E_CHECK,R|W);S(FVILLAGE,G|W,0,E_SHOW,G|W);S(FSNARL,U|R,0,E_SHOW,U|R);S(GTRAIL,R|G,0,E_SHOW,R|G);S(RUMBLE,C,0,E_UN);S(HIDEOUT,C,0,E_UN);S(ENCAMP,C,0,E_UN);
 S(AWASTES,W|U|C,0,E_UN,0,true);S(SHREEF,U|R|C,0,E_UN,0,true);S(CBLUFFS,C,0,E_UN);S(RPRAIRIE,C,0,E_UN);S(DWCATA,0,0,E_UN);S(SBRIDGE,0,0,E_UN);
 S(EVOWILDS,0,0,E_TAP);S(TERRAEXP,0,0,E_TAP);S(VCITY,0,0,E_TAP);S(FCSNARL,R|W,0,E_SHOW,R|W);S(MMONAST,U|R|W,0,E_TAP);S(RCRAG,R|G,0,E_CHECK,R|G);S(SPGROVE,G|W,0,E_CHECK,G|W);S(SPIRE,C,0,E_UN);S(PASSAGE,C,0,E_UN);S(TMOOR,B,0,E_TAP);S(TDQ,0,0,E_TAP);S(CMDBR,ANY,0,E_TAP);S(X_OLAND,ANY,0,E_UN);
 S(MYCO,C,0,E_UN);S(CSLOUGH,B|R,B|R,E_TAP);S(TDECEIT,U|B,0,E_TAP);S(TMALICE,B|R,0,E_TAP);S(TMALADY,B|G,0,E_TAP);S(TSILENCE,W|B,0,E_TAP);S(ITUNNEL,U|B,U|B,E_TAP);S(UCAVE,C,0,E_UN);S(CCOURT,0,0,E_UN);S(TISLE,U,0,E_TAP);S(TGROVE,G,0,E_TAP);S(THEATH,W,0,E_TAP);S(FBSWAMP,B|G,0,E_TAP);S(MSEWER,U|B,0,E_LIFE);S(NMANOR,W|B,0,E_LIFE);
 S(PLAINS,W,W,E_UN);S(ISLAND,U,U,E_UN);S(SWAMP,B,B,E_UN);S(MOUNTAIN,R,R,E_UN);S(FOREST,G,G,E_UN);
}
// ---------- parameters (fixed in the report before lists are compared)
struct Par{ int fast=0; double hr=0, fu=45, fp=5, fo=40; double iw=1.3, hc=.3, hi=.5; int fr=0; double rem=1, blk=1; int pod[3]={0,1,2}; int cap=15; double noise=0; int nseed=0; double black=1; int thland=0; int fix=1; int combo=1; double nv=1; int alarm=1; double thr=1, cpod[7]={.8,1,1.1,.71,.47,.53,.84}; int th=1; int abl=0; double pk=3, pb=8, rm=20, rw=3.2, rx=5; int dx=0, dt=5; double rg=5, rv=1, rc=.6, eg=.25; };
static double REMR[7]={.07,.09,.13,.105,.0225,.09,.045}, SWP[7]={.03,.04,.10,.024,0,.024,.024}, NCR[7]={.02,.03,.04,.0225,.0225,.04,.0225}, CTR[7]={.01,.02,.08,0,.045,.009,.009}, AGG[7]={.50,.45,.35,.35,.25,.50,.45};
// ---------- state
enum:u32 {TAP=1,SICK=2,TOK=4,DEALT=8,ATT=16,ALT=32,TUNB=64,TFLY=128,THEX=256,TLL=512,TFS=1024,CMD=2048,PLAN=4096,SAVE=8192,FINAL=16384,HERO=32768,TDT=1<<16,TIND=1<<17,TMEN=1<<18,TTRM=1<<19,TVIG=1<<20,THASTE=1<<21,NLEG=1<<22,MALI=1<<23,EOT=1<<24,WASATT=1<<25,TDS=1<<26};
enum:u32 {EQ_BOOTS=1,EQ_CLOAK=2,EQ_BLADE=4,EQ_GLIDER=8,EQ_GAUNT=16,EQ_WINGS=32,EQ_HBL=64,EQ_HELM=128,EQ_STAFF=256,EQ_KITE=512,EQ_KAT=1024,EQ_AXE=2048,EQ_MASK=4096,EQ_HEAD=8192,EQ_HID=16384,EQ_CAD=32768,EQ_HOST=65536,EQ_PHAN=1<<17,EQ_BOW=1<<18,EQ_TUT=1<<19,EQ_FAN=1<<20};
struct Cr{ u16 id; i8 ctr; u8 stun; u32 eq; u32 fl; u16 und; i8 tp,tt; i8 na; }; // und: the real card under a face-down permanent or a temporary copy; tp/tt: until end of turn
struct Ld{ u16 id; u8 tap; u8 m; }; // m: chosen or enchanted colour mask
enum {OFLY=1,OBA=2,OART=4,OTOK=8,OTAP=16,OSICK=32,OENG=64,OCMD=128,OHEX=256,ORES=512,OMONO=1024,ONEUT=2048,OHOT=4096,OKEY=8192,OWARD=16384,OHXM=32768};
struct Oc{ i8 p,t,mv; i8 st; u16 f; }; // st stun counters
struct Pm{ u16 id; u8 tap; i8 ctr; i8 ho; Oc hc; }; // ho: opponent+1 that owns the exiled card hc; hc.mv==-1 enchantment engine, -2 artifact engine
struct Opp{ int life; i8 n; Oc c[20]; i8 prof; i8 lands; u8 colors; u8 tokBA; i8 hitc; bool dead; bool attA; bool lost; u8 nbig,ntok; i8 ne,na,wt,cmdT,cmdD,cd; bool cmdOut,cmdGone; i8 nextA; i8 slaved; i8 debt; i8 boost; i8 room, xc; i8 sw; i8 dsc; bool mute; i8 reN; i8 cmdAt; Oc re[4]; i8 bkN, slow; Oc bk[6]; };
struct Req{ u8 k; bool hq; u8 grp; }; // k 0-4 colour,5 generic,6 U/B hybrid,7 R/W,8 W/U
struct State{
 u64 seed; int turn; int life; int seat;
 u16 hand[40]; i8 nh; u8 held[40];
 u8 lib[100]; int nl; // slots, top = lib[nl-1]
 u16 gy[100]; int ng; u16 mem[20]; i8 nm; u16 thx[40]; i8 nt; u16 ab[8]; i8 nab;
 Cr c[32]; i8 nc; Pm p[30]; i8 np; Ld l[24]; i8 ln; i8 treas;
 bool cz, cmdHand; i8 casts; bool freer; bool lostLife; bool basimUsed; u8 siege; u16 jacob; bool landPlayed; i8 pump;
 i8 monarch, initv; i8 room; i8 clue, dct, rav, mph; bool dungeon; // -1 none, 0 me, 1..3 opp
 Opp o[3]; Oc hay[3]; u8 hayN; int shuf; int rc;
 Req rsv[24]; i8 nr; bool ctrUsed; bool won, dead; bool real;
 u16 jc[8]; i8 njc; i8 zuk; bool rev2; bool basic; bool extraC, revolt, trigDraw, kayaBack; bool godoX,godoU,coffin,otho3,senu,surv; i8 morX,natt,elem,tmana,store,mst,xland; i8 fire,spk,nsp,died,exC,nwr; bool survB,rkU,fore; i8 foreT; u16 wr[8]; i8 wrT[8]; u8 wrK[8]; u8 cdead;
 // stats
 int firstElim, winT, deadT, hits, chance, paid, ramWin, elims; u8 orch; u8 aConn, aTurns, fCast, fSave, asnBf, covBf, gauBf;
};
struct Ctx{ const u16*deck; u8 slotOf[NCARD]; Par par; double sc[NCARD]; };
static thread_local Ctx G; static bool VERB=false;
static thread_local u64 SEEN[2]; static thread_local u64 SRCH[8];
static inline int LC(int slot){ SEEN[slot>>6]|=1ull<<(slot&63); return G.deck[slot]; }
static inline u64 mix(u64 x){x+=0x9e3779b97f4a7c15ULL;x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;x=(x^(x>>27))*0x94d049bb133111ebULL;return x^(x>>31);}
static inline u64 H(u64 s,u64 a,u64 b,u64 c){return mix(mix(mix(mix(s)^a)^(b*0x100000001b3ULL))^(c*0xc2b2ae3d27d4eb4fULL));}
static inline double UU(const State&s,int a,int b,int c){return (H(s.seed,a,b,c)>>11)*(1.0/9007199254740992.0);}
#define LOG(...) do{ if(VERB&&s.real) printf(__VA_ARGS__);}while(0)
template<class T,class N> static inline void rmAt(T*a,N&n,int i){for(int k=i;k+1<n;k++)a[k]=a[k+1];n--;}
// ---------- zones
static void shuffleLib(State&s){ u64 key[100]; s.shuf++; int idx[100]; for(int i=0;i<s.nl;i++){key[i]=H(s.seed,1000+s.shuf,s.lib[i],7);idx[i]=i;}
 std::sort(idx,idx+s.nl,[&](int a,int b){return key[a]<key[b];}); u8 t[100]; for(int i=0;i<s.nl;i++)t[i]=s.lib[idx[i]]; memcpy(s.lib,t,s.nl);}
static void toGy(State&s,int id){ if(!is(id,TKN)&&s.ng<100) s.gy[s.ng++]=(u16)id; }
static void toHand(State&s,int id){ if(s.nh<40){s.held[s.nh]=0;s.hand[s.nh++]=(u16)id;} }
static int crIdx(const State&s,int id);
// Raven Eagle: the second card drawn each turn (ours or an opponent's) drains each opponent for 1; the loss is applied at the next safe point (ravFlush)
static double draw(State&s,int n){ double rv=0; if(n>0){ if(s.dct<2&&s.dct+n>=2){int k=0;for(int i=0;i<s.nc;i++){k+=s.c[i].id==REAGLE;if(s.c[i].id==SPIRK){s.spk++;rv+=1.8;}}if(k){s.rav+=(i8)k;s.life+=k;s.lostLife=true;rv+=3*k;}} s.dct=(i8)std::min(100,s.dct+n);} if(s.real) for(int i=0;i<n&&s.nl>0;i++){int id=LC(s.lib[--s.nl]);toHand(s,id);LOG("      draw %s\n",K[id].name);} return rv+n*(s.nh>=7?2.2:3.0);}
static int libFind(const State&s,int id){ SRCH[id>>6]|=1ull<<(id&63); for(int i=0;i<s.nl;i++)if(G.deck[s.lib[i]]==id)return i;return -1;}
static bool libTake(State&s,int id){int i=libFind(s,id);if(i<0)return false;rmAt(s.lib,s.nl,i);return true;}
static int permIdx(const State&s,int id){for(int i=0;i<s.np;i++)if(s.p[i].id==id)return i;return -1;}
static int crIdx(const State&s,int id){for(int i=0;i<s.nc;i++)if(s.c[i].id==id)return i;return -1;}
static bool inHand(const State&s,int id){for(int i=0;i<s.nh;i++)if(s.hand[i]==id)return true;return false;}
static bool inGy(const State&s,int id){for(int i=0;i<s.ng;i++)if(s.gy[i]==id)return true;return false;}
static u32 eqBit(int id){ switch(id){case HELM:return EQ_HELM;case GSTAFF:return EQ_STAFF;case KITESAIL:return EQ_KITE;case KATANA:return EQ_KAT;case WARAXE:return EQ_AXE;case GMASK:return EQ_MASK;case HEADSP:return EQ_HEAD;case HIDBL:return EQ_HID;case CADUC:return EQ_CAD;case HELMH:return EQ_HOST;case PHANTOM:return EQ_PHAN;case BOW:return EQ_BOW;case TUTEL:return EQ_TUT;case KFAN:return EQ_FAN;}
 return id==BOOTS?EQ_BOOTS:id==CLOAK?EQ_CLOAK:id==FOOTBLADE?EQ_BLADE:id==GLIDER?EQ_GLIDER:id==GAUNTLET?EQ_GAUNT:id==WINGS?EQ_WINGS:id==HBLADE?EQ_HBL:0;}
static inline bool isA(const State&s,int id){return is(id,ASN)||(is(id,CR)&&crIdx(s,ROSHAN)>=0);}
static inline bool isAc(const State&s,const Cr&c){ if((c.id==EZIOBN&&c.ctr>=2)||(c.id==ADRESTIA&&(c.fl&WASATT)))return true; return isA(s,c.id); }
static bool legIn(const State&s,int id){for(int i=0;i<s.nc;i++)if(s.c[i].id==id&&!(s.c[i].fl&(HERO|NLEG)))return true;return false;}
static inline bool isLeg(const Cr&c){return is(c.id,LEG)&&!(c.fl&(HERO|NLEG));}
static inline void addCtr(State&s,int i,int n){ if(n<=0)return; if(permIdx(s,SCALES)>=0)n++; s.c[i].ctr=(i8)std::min(100,s.c[i].ctr+n); }
static void unAlarm(State&s){ if(permIdx(s,ALARM)<0)return; for(int i=0;i<s.nc;i++){Cr&c=s.c[i];if(c.stun)c.stun--;else c.fl&=~TAP;} for(int j=0;j<3;j++)for(int i=0;i<s.o[j].n;i++)s.o[j].c[i].f&=~OTAP; }
// ---------- creature stats
struct Glob{ bool mor; int ram,arno,bayek,asn,asnGy,gycr; bool siegeT,cover,legAsn,thop,delir,aang,stab; int conq; int team; };
static Glob globs(const State&s){ Glob g{}; for(int i=0;i<s.nc;i++){int id=s.c[i].id; if(id==RAMSES)g.ram++; if(id==ARNO)g.arno++; if(id==BAYEK)g.bayek++; if(id==THOPTERYX)g.thop=true; if(id==MORAUG)g.mor=true; if(id==AANGN)g.aang=true; if(isAc(s,s.c[i])){g.asn++; if(isLeg(s.c[i]))g.legAsn=true;}}
 for(int i=0;i<s.ng;i++)if(isA(s,s.gy[i]))g.asnGy++;

 g.conq=(permIdx(s,CONQUEST)>=0)+s.mst; if(permIdx(s,UPRISING)>=0)g.team|=TRM; if(s.mst)g.team|=IND;
 if(permIdx(s,BLEED)>=0){ int kw=0;for(int i=0;i<s.ng;i++)if(is(s.gy[i],CR))kw|=K[s.gy[i]].kw; g.gycr=kw&(FLY|FS|DS|DT|MEN|LL|TRM|VIG); }
 if(crIdx(s,STAB)>=0){u32 mv=0;for(int i=0;i<s.ng;i++)mv|=1u<<std::min(20,K[s.gy[i]].mv);g.stab=(int)__popcnt(mv)>=5;}
 g.siegeT=s.siege==2&&permIdx(s,SIEGE)>=0; g.cover=permIdx(s,COVER)>=0; g.delir=false; if(crIdx(s,CULT)>=0){int ty=0;for(int i=0;i<s.ng;i++)ty|=K[s.gy[i]].type&(CR|ART|ENC|INS|SOR|LAND|PW);g.delir=__popcnt(ty)>=4;} return g;}
struct St{int p,t,kw;};
static St stats(const State&s,const Glob&g,int i,bool my){ const Cr&c=s.c[i]; const Card&k=K[c.id]; St r{(c.fl&HERO?4:k.p)+c.ctr+c.tp,(c.fl&HERO?4:k.t)+c.ctr+c.tt,k.kw};
 bool a=isAc(s,c), h=((k.type&LEG)&&!(c.fl&(HERO|NLEG))||(k.type&ART))&&!is(c.id,TKN);
 if(a){ int n=g.ram-(c.id==RAMSES); r.p+=n;r.t+=n; r.p+=2*(g.arno-(c.id==ARNO)); if(g.cover)r.kw|=FEAR; }
 if(g.mor)r.p+=c.na; if(g.siegeT){r.p++; r.kw|=TRM|HASTE;} r.p+=g.conq; r.kw|=g.team; if(my)r.kw|=g.gycr; if(g.aang&&c.id!=AANGN)r.kw|=VIG;
 if(c.eq){ if(c.eq&EQ_BOOTS)r.kw|=HASTE|HEX; if(c.eq&EQ_CLOAK)r.kw|=HASTE|VIG|TRM; if(c.eq&EQ_BLADE){r.kw|=HASTE;r.p++;} if(c.eq&EQ_GLIDER)r.kw|=FLY; if(c.eq&EQ_GAUNT){r.p++;r.t++;} if(c.eq&EQ_WINGS)r.kw|=FLY; if(c.eq&EQ_HBL){r.p++;if(my)r.kw|=FLY;} if(c.id==WSOLDIER)r.p+=2*__popcnt(c.eq&~EQ_TUT);
  if(c.eq&~127u){ if(c.eq&EQ_HELM){r.p+=2;r.t+=2;if(isLeg(c))r.kw|=HEX;} if(c.eq&EQ_STAFF){r.p++;r.t++;r.kw|=FLY;} if(c.eq&EQ_KITE){r.p++;r.kw|=FLY;} if((c.eq&EQ_KAT)&&my){r.p+=2;r.kw|=FS;} if(c.eq&EQ_AXE){r.p+=2;r.kw|=TRM;} if(c.eq&EQ_MASK)r.kw|=FLY|LL; if(c.eq&EQ_HEAD)r.p++; if(c.eq&EQ_HID){r.p++;r.kw|=FS;} if(c.eq&EQ_CAD){r.kw|=LL;if(s.life>=30){r.p+=5;r.t+=5;r.kw|=IND;}} if(c.eq&EQ_PHAN){r.p++;r.t++;r.kw|=MEN;} if(c.eq&EQ_BOW)r.kw|=WARD; if(c.eq&EQ_FAN)r.p++; } }
 if(c.fl&TFLY)r.kw|=FLY; if(c.fl&THEX)r.kw|=HEX; if(c.fl&TLL)r.kw|=LL; if(c.fl&TFS)r.kw|=FS; if(c.fl&TUNB)r.kw|=UNB; if(c.fl&TDS)r.kw|=DS; if(c.fl&(TDT|TIND|TMEN|TTRM|TVIG|THASTE)){ if(c.fl&TDT)r.kw|=DT;if(c.fl&TIND)r.kw|=IND;if(c.fl&TMEN)r.kw|=MEN;if(c.fl&TTRM)r.kw|=TRM;if(c.fl&TVIG)r.kw|=VIG;if(c.fl&THASTE)r.kw|=HASTE; }
 if(c.id==T_CLOAK){r.kw|=WARD; if(a)r.kw|=MEN;} if(c.id==CULT&&g.delir)r.kw|=DT; if(c.id==DARKB&&s.surv)r.kw|=DT; if(g.thop&&isLeg(c))r.kw|=WARD; 
 switch(c.id){ case JUNE: if(my&&s.dct>=2)r.kw|=UNB; break; case OZAI: if(s.fire>=6)r.kw|=FLY|IND; break; case DESMOND: r.p+=g.asn-1+g.asnGy; break; case RATON: if(!(c.fl&DEALT))r.kw|=HEX|UNB; break;
  case VETERAN: if(my)r.kw|=FLY; break; case SHAO: if(my)r.kw|=FLY|FS; break; case SPY: if(my&&g.legAsn){r.p++;r.kw|=UNB;} break; case BASIM: if(my&&s.basimUsed)r.kw|=UNB; break; case STAB: if(g.stab){r.p+=2;r.t+=2;r.kw|=DT;} break; case EZIOBN: if(c.ctr>=2)r.kw|=FS; break; case SOKRATES: r.kw|=(c.fl&TAP)?0:HEX; break; }
 if(my&&g.bayek&&h&&c.id!=BAYEK)r.kw|=DS;
 return r; }
static double cval(const State&s,int i){const Cr&c=s.c[i]; double v=K[c.id].val+.7*c.ctr; if(c.id==DESMOND)v+=.3*std::min(6,(int)s.nc); if(c.eq)v+=.7; if(c.id==SLASHER&&c.stun)v-=2; if(c.id==HAYTHAM)v+=1.5; if(c.und){ if(c.id==T_FDN)v=std::max(3.0,K[c.und].val-1.5); } return v;}
static double ocv(const Oc&c){ if(c.f&ONEUT)return (c.f&OENG)?1.5:.3; double v=(c.f&OTOK)?1.1+.6*std::max(0,c.p-1): 1+.7*c.p+((c.f&OFLY)?.5:0); if(c.f&OENG)v+=2.5; if(c.f&OCMD)v+=.5; if(c.f&OHOT)v+=1.5; if(c.st)v*=.5; return v;}
// ---------- mana
struct Un{ u8 mask; bool hq; i8 kind; i8 idx; i8 pri; i8 flt; bool pain; }; // kind 0 land 1 rock 2 treasure 3 relic-creature 4 filter output
static const u8 ANYC=31,CLS=32;
static int popc(unsigned x){return (int)__popcnt(x);}
struct Fil{ i8 kind; i8 idx; u8 out[2]; i8 nout; u8 need; u8 idle; };
static int buildUnits(const State&s,Un*u,Fil*f,int&nf,bool myturn){ int n=0; nf=0; bool lan=permIdx(s,LANTERN)>=0||crIdx(s,GUIDE)>=0||permIdx(s,WRENN)>=0;
 auto add=[&](u8 m,bool hq,int k,int idx,int pri,bool pain=false){ if(n<30){u[n]={m,hq,(i8)k,(i8)idx,(i8)pri,-1,pain};n++;} };
 auto pr=[&](u8 m){ return popc(m&31)*2; };
 for(int i=0;i<s.ln;i++){ if(s.l[i].tap)continue; int id=s.l[i].id; if(lan){add(ANYC|CLS,false,0,i,id==TUNNEL||id==PASSAGE?11:10);continue;} if(s.l[i].m){add(s.l[i].m,false,0,i,pr(s.l[i].m));continue;}
  if(id==HQ){add(CLS,true,0,i,5);continue;} if(id==ORCHARD){add(s.orch,false,0,i,pr(s.orch));continue;}
  if(id==ENCAMP){ bool av=false;for(int q=0;q<s.nc;q++)av|=!(s.c[q].fl&(TAP|ALT)); add(av?(ANYC|CLS):CLS,false,av?5:0,i,av?7:1); continue;}
  if(id==ABSTERGO||id==RUMBLE||id==HIDEOUT||id==MYCO){ if(nf<5)f[nf++]={0,(i8)i,{ANYC,0},1,5,CLS}; continue;}
  if(id==SPIRE){bool ar=s.treas>0;for(int q=0;q<s.np;q++)ar|=is(s.p[q].id,ART);for(int q=0;q<s.nc;q++)ar|=is(s.c[q].id,ART);add(ar?(ANYC|CLS):CLS,false,0,i,ar?11:1,ar);continue;}
  if(id==CBLUFFS||id==RPRAIRIE){ u8 m=id==CBLUFFS?10:9; if(nf<5)f[nf++]={0,(i8)i,{m,m},2,(u8)(id==CBLUFFS?9:7),CLS}; continue;}
  if(id==DWCATA||id==SBRIDGE){ if(nf<5){if(id==DWCATA)f[nf++]={0,(i8)i,{2,4},2,5,0};else f[nf++]={0,(i8)i,{4,8},2,5,0};} continue;}
  if(id==SRUINS){ if(nf<5)f[nf++]={0,(i8)i,{6,6},2,6,CLS}; continue;}
  add(L[id].mask,false,0,i,pr(L[id].mask)+(L[id].pain?1:0),L[id].pain); }
 for(int i=0;i<s.np;i++){ if(s.p[i].tap||!is(s.p[i].id,ROCK))continue; switch(s.p[i].id){
  case SOL: add(CLS,false,1,i,0);add(CLS,false,1,i,0);break; case FELLWAR: add(s.orch,false,1,i,pr(s.orch));break;
  case TALISMAN: add(3|CLS,false,1,i,5,true);break; case LOCKET: add(6,false,1,i,4);break; case CHALICE: for(int q=0;q<s.p[i].ctr;q++)add(CLS,false,1,i,0);break; case SIG_BG: if(nf<5)f[nf++]={1,(i8)i,{4,16},2,5,0};break; case SIG_BR: if(nf<5)f[nf++]={1,(i8)i,{4,8},2,5,0};break;
  case SIG_WB: if(nf<5)f[nf++]={1,(i8)i,{1,4},2,5,0};break; case SIG_UB: if(nf<5)f[nf++]={1,(i8)i,{2,4},2,5,0};break; case SIG_UR: if(nf<5)f[nf++]={1,(i8)i,{2,8},2,5,0};break; case SIG_GW: if(nf<5)f[nf++]={1,(i8)i,{1,16},2,5,0};break;
  case TAL_RW: add(9|CLS,false,1,i,5,true);break; case TAL_RG: add(24|CLS,false,1,i,5,true);break; case MINDST: add(CLS,false,1,i,0);break; case SKULL: add(2,false,1,i,2);break; case BARRELS: if(nf<5)f[nf++]={1,(i8)i,{ANYC,0},1,5,0};break;
  case PRISM: for(int q=0;q<s.p[i].ctr;q++)add(ANYC,false,7,i,15);break; case LTILE: {int q=0;for(int k=0;k<s.nc;k++)q+=isAc(s,s.c[k]);q=std::max(q,s.nc>0?1:0);for(int k=0;k<q;k++)add(ANYC,false,1,i,9);break;} default: add(ANYC,false,1,i,10);} }
 for(int i=0;i<s.nc;i++)if(s.c[i].id==CULT&&!(s.c[i].fl&(TAP|SICK|ALT))&&!s.c[i].stun)add(20,false,3,i,6);
 for(int i=0;i<s.nc;i++)if(s.c[i].id==CRAWLER){ if(!(s.c[i].fl&(TAP|SICK|ALT))&&!s.c[i].stun)add(ANYC,false,3,i,8); for(int q=0;q<s.c[i].ctr;q++)add(ANYC,false,8,i,17); } else if(s.c[i].id==GUIDE&&!(s.c[i].fl&(TAP|SICK|ALT))&&!s.c[i].stun)add(ANYC,false,3,i,7);
 for(int i=0;i<s.tmana;i++)add(ANYC,false,6,0,-2); for(int i=0;i<s.store&&i<12;i++)add(CLS,false,9,0,-1);
 for(int i=0;i<s.fire&&i<8;i++)add(8,false,10,0,-3);
 for(int i=0;i<s.treas;i++)add(ANYC,false,2,0,14);
 if(permIdx(s,RELIC)>=0) for(int i=0;i<s.nc;i++) if(!(s.c[i].fl&(TAP|ALT))&&isLeg(s.c[i])) add(ANYC,false,3,i,16);
 return n; }
static bool kuhn(int r,const u32*adj,u32&seen,i8*um,const i8*ord,int n){ for(int q=0;q<n;q++){int x=ord[q]; if((adj[r]>>x&1)&&!(seen>>x&1)&&um[x]<0){um[x]=(i8)r;return true;}}
 for(int q=0;q<n;q++){int x=ord[q]; if((adj[r]>>x&1)&&!(seen>>x&1)){seen|=1u<<x; if(kuhn(um[x],adj,seen,um,ord,n)){um[x]=(i8)r;return true;}}} return false;}
static int addReq(Req*r,int n,const Cost&c,int grp){ for(int k=0;k<5;k++)for(int j=0;j<c.c[k];j++)r[n++]={(u8)k,c.hq,(u8)grp}; for(int j=0;j<c.h;j++)r[n++]={6,c.hq,(u8)grp}; for(int j=0;j<c.y;j++)r[n++]={7,c.hq,(u8)grp}; for(int j=0;j<c.z;j++)r[n++]={8,c.hq,(u8)grp}; for(int j=0;j<c.g;j++)r[n++]={5,c.hq,(u8)grp}; return n;}
// pay cost(s) c[0..nc) jointly with the reserve; commit taps only what the costs use
static bool pay(State&s,const Cost*cs,int ncst,bool commit,bool useRes=true){
 Req r[48]; int nr=0; for(int i=0;i<ncst;i++)nr=addReq(r,nr,cs[i],0); int own=nr; if(useRes)for(int i=0;i<s.nr&&nr<40;i++){r[nr]=s.rsv[i];r[nr].grp=1;nr++;}
 if(own==0)return true; if(nr>40)return false;
 Un u0[40]; Fil f[5]; int nf; int n0=buildUnits(s,u0,f,nf,true); int cap=n0; for(int i=0;i<nf;i++)cap+=f[i].nout; if(cap<nr)return false;
 int subs[32],ns=1<<nf; for(int i=0;i<ns;i++)subs[i]=i; std::sort(subs,subs+ns,[](int a,int b){int x=popc(a),y=popc(b);return x<y||(x==y&&a<b);});
 for(int si=0;si<ns*2;si++){ int sub=subs[si/2]; int dir=si&1; if(dir&&popc(sub)<2)continue; Un u[48]; int n=n0; memcpy(u,u0,sizeof(Un)*n0); Req q[60]; memcpy(q,r,sizeof(Req)*nr); int m=nr;
  for(int k=0;k<nf;k++){ if(sub>>k&1){ for(int j=0;j<f[k].nout;j++)u[n++]={f[k].out[j],false,4,f[k].idx,3,(i8)k,false}; q[m++]={f[k].need,false,(u8)(10+k)}; }
   else if(f[k].idle)u[n++]={f[k].idle,false,f[k].kind,f[k].idx,1,(i8)-1,false}; }
  if(n<m||n>31)continue; i8 ord[48]; for(int i=0;i<n;i++)ord[i]=(i8)i; std::stable_sort(ord,ord+n,[&](int a,int b){return u[a].pri<u[b].pri;});
  u32 adj[60]; bool ok=true; int seq[60]; int z=0;
  for(int i=0;i<m;i++){ u32 a=0; for(int x=0;x<n;x++){ if(q[i].grp>=10&&u[x].kind==4&&(dir?u[x].flt>=q[i].grp-10:u[x].flt<=q[i].grp-10))continue; int k=q[i].k; bool c= k==5?true: k>=6?((u[x].mask&(k==6?6:k==7?9:k==8?3:10))!=0||(u[x].hq&&q[i].hq)):((u[x].mask>>k&1)||(u[x].hq&&q[i].hq)); if(c)a|=1u<<x;} adj[i]=a; if(!a){ok=false;break;} }
  if(!ok)continue; for(int i=0;i<m;i++)if(q[i].k!=5)seq[z++]=i; for(int i=0;i<m;i++)if(q[i].k==5)seq[z++]=i;
  i8 um[48]; memset(um,-1,sizeof um);
  for(int i=0;i<m&&ok;i++){u32 seen=0; ok=kuhn(seq[i],adj,seen,um,ord,n);}
  if(!ok)continue; if(!commit)return true;
  bool actv[5]={0,0,0,0,0}; for(int x=0;x<n;x++)if(um[x]>=0&&u[x].kind==4&&q[um[x]].grp==0)actv[u[x].flt]=true; for(int z2=0;z2<nf;z2++)for(int x=0;x<n;x++)if(um[x]>=0&&u[x].kind==4&&q[um[x]].grp>=10&&actv[q[um[x]].grp-10])actv[u[x].flt]=true;
  for(int x=0;x<n;x++){ if(um[x]<0)continue; const Req&qq=q[um[x]]; bool use= qq.grp==0||(qq.grp>=10&&actv[qq.grp-10]); if(!use)continue;
   switch(u[x].kind){case 0:s.l[u[x].idx].tap=1; if(u[x].pain&&qq.k!=5)s.life--; break; case 1:s.p[u[x].idx].tap=1; if(u[x].pain&&qq.k!=5)s.life--; break; case 2:s.treas--;break; case 6:s.tmana--;break; case 10:s.fire--;break; case 9:s.store--;break; case 7:s.p[u[x].idx].ctr--;break; case 8:s.c[u[x].idx].ctr--;break; case 3:s.c[u[x].idx].fl|=TAP;break; case 5:{s.l[u[x].idx].tap=1; if(qq.k!=5){int w=-1;double wv=1e9;for(int z3=0;z3<s.nc;z3++)if(!(s.c[z3].fl&(TAP|ALT))){double vv=cval(s,z3)-((s.c[z3].fl&(SICK|ATT))?20:0);if(vv<wv){wv=vv;w=z3;}} if(w>=0)s.c[w].fl|=TAP;} break;} case 4: if(f[u[x].flt].kind==0)s.l[u[x].idx].tap=1; else s.p[u[x].idx].tap=1; break;} }
  return true; }
 return false; }
static bool can(const State&s,const Cost&c,bool res=true){return pay(const_cast<State&>(s),&c,1,false,res);}
static Cost mk(const char*x,bool hq=false){Cost c=parseCost(x);c.hq=hq;return c;}
static int manaCount(const State&s){int n=s.ln;for(int i=0;i<s.np;i++)if(is(s.p[i].id,ROCK))n+=s.p[i].id==SOL?2:s.p[i].id==CHALICE?s.p[i].ctr:s.p[i].id==BARRELS||s.p[i].id==PRISM?0:s.p[i].id==LTILE?std::max(1,(int)s.nc*2/3):1; for(int i=0;i<s.nc;i++)n+=s.c[i].id==CULT||s.c[i].id==CRAWLER||s.c[i].id==GUIDE; return n;}
static int untappedMana(const State&s){Un u[40];Fil f[5];int nf;int n=buildUnits(s,u,f,nf,true);for(int i=0;i<nf;i++)n+=f[i].kind==0?1:(n>0?1:0);return n;}
static u8 colorsHave(const State&s){ if((permIdx(s,LANTERN)>=0||crIdx(s,GUIDE)>=0||permIdx(s,WRENN)>=0)&&s.ln)return 31; u8 m=0; for(int i=0;i<s.ln;i++){int id=s.l[i].id; m|= id==ORCHARD?s.orch: (id==ABSTERGO||id==RUMBLE||id==HIDEOUT||id==ENCAMP||id==MYCO)?31: id==SRUINS||id==DWCATA?6: id==CBLUFFS?10: id==RPRAIRIE?9: id==SBRIDGE?12: id==SPIRE?31: s.l[i].m?s.l[i].m: L[id].mask;}
 for(int i=0;i<s.np;i++)switch(s.p[i].id){case ARCANE:case LANTERN:case WATERSKIN:case RELIC:case SPHERE:m|=31;break;case FELLWAR:m|=s.orch;break;case TALISMAN:m|=3;break;case SIG_BG:m|=20;break;case SIG_BR:m|=12;break;case SIG_WB:m|=5;break;case LOCKET:case SIG_UB:m|=6;break;case SIG_UR:m|=10;break;case SIG_GW:m|=17;break;case TAL_RW:m|=9;break;case TAL_RG:m|=24;break;case SOLARA:case LTILE:case BARRELS:case PRISM:m|=31;break;case SKULL:m|=2;break;} if(crIdx(s,CRAWLER)>=0)m|=31; if(crIdx(s,CULT)>=0)m|=20; return m&31;}
