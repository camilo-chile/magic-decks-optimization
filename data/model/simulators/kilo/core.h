// Core: card table, state, random numbers, mana. Mana bits: W1 U2 B4 R8 G16.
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
typedef uint8_t u8; typedef int8_t i8; typedef uint16_t u16; typedef int16_t i16; typedef uint32_t u32; typedef uint64_t u64;
enum {CR=1,ART=2,LEG=4,ENC=8,INS=16,SOR=32,LAND=64,BASIC=128,EQP=256,VEH=512,SHIP=1024,ROCK=2048,SUNB=4096,XX=8192,TKN=16384,REM=32768,WIPE=1<<16,CTRS=1<<17,INDES=1<<18,FLSH=1<<19};
enum {FLY=1,HASTE=2,VIG=4,TRM=8,DEF=16,REACH=32,MEN=64,FS=128,WARD=256,UNB=512,DS=1024};
#include "cards.h"
enum Id {
#define X(id,n,c,t,p,q,k,v) id,
CARDS
#undef X
NCARD};
struct Cost{ i8 c[5]={0,0,0,0,0}; i8 g=0; i8 ph=0; int tot()const{return c[0]+c[1]+c[2]+c[3]+c[4]+g+ph;} };
struct Card{ const char*name; Cost cost; int type; int p,t,kw; double val; int mv; };
static Card K[NCARD];
static Cost parseCost(const char*s){ Cost r; const char*W="WUBRG"; for(;*s;s++){ if(*s=='P'){r.ph++;continue;} const char*q=strchr(W,*s); if(q)r.c[q-W]++; else r.g+=*s-'0'; } return r; }
enum {W_=1,U_=2,B_=4,R_=8,G_=16,ANY=31};
struct LandInfo{ u8 mask,sub,ent; }; // ent 0 untapped, 1 tapped, 2 check by subtype, 3 two basics
static LandInfo L[NCARD]; static u8 chk[NCARD];
static void initCards(){ int i=0;
#define X(id,n,c,ty,p_,t_,k,v) { Card&x=K[i++]; x.name=n; x.cost=parseCost(c); x.type=ty; x.p=p_; x.t=t_; x.kw=k; x.val=v; x.mv=x.cost.tot(); }
CARDS
#undef X
 auto S=[&](int id,int m,int sub,int e,int c=0){L[id]={(u8)m,(u8)sub,(u8)e};chk[id]=(u8)c;};
 const int W=1,U=2,R=8;
 S(PLAINS,W,W,0);S(ISLAND,U,U,0);S(MOUNTAIN,R,R,0);S(CTOWER,W|U|R,0,0);S(ADARKAR,W|U,0,0);S(SHIVAN,U|R,0,0);S(BFORGE,R|W,0,0);S(SFALLS,U|R,0,2,U|R);S(GFORTRESS,W|U,0,2,W|U);
 S(CLIFFTOP,R|W,0,2,R|W);S(RSUMMIT,R|W,R|W,3);S(RPRAIRIE,0,0,0);S(CBLUFFS,0,0,0);S(SKYCLOUD,0,0,0);S(ORCHARD,0,0,0);S(SPIRE,0,0,0);S(SEAT,U,0,0);S(DEN,W,0,0);S(FURNACE,R,0,0);
 S(RUSTVALE,R|W,0,1);S(RAZORTIDE,W|U,0,1);S(SILVERBLUFF,U|R,0,1);S(BASTION,0,0,0);S(GARDENS,0,0,0);S(MONASTERY,W|U|R,0,1);S(ANCESTRY,W|U|R,0,1);S(RUIN,0,0,0);
 S(MASSIF,R|W,R|W,1);S(FARMLAND,W|U,W|U,1);S(SANDBAR,U,0,1);S(STEPPE,W,0,1);S(QUARRY,R|W,0,1);S(COVE,W|U,0,1);S(TENLIGHT,W|U,0,1);S(TEPIPHANY,U|R,0,1);S(TTRIUMPH,R|W,0,1);
 S(ENGINEROOM,U|R,0,1);S(HQ,0,0,0);S(TEASHOP,0,0,0);
}
static inline bool is(int id,int t){return (K[id].type&t)!=0;}
static inline bool historic(int id){return (K[id].type&(LEG|ART))!=0;}
// ---------- parameters
struct Par{ double sx=1; int fast=0; double rem=1, blk=1, combo=1; double noise=0; int nseed=0; int cap=15; };
enum {PTAP=1,PSICK=2,PTOK=4,PSACE=8,PUNB=16,PHST=32,PPHASE=64,PATT=128,PUSED=256,PCREW=512,PFLY=1024,PFREE=2048,PIND=4096,PBIG=8192,PPUMP=16384}; // PIND indestructible counter (Tekuthal), PBIG Flexible Waterbender 5/2, PPUMP +3/+1 this turn
struct Perm{ u16 uid; u8 id,orig; i16 ch,p1; u16 fl; i8 mu,mo,an; u16 att; };
enum {OFLY=1,OTOK=2,OTAP=4,OSICK=8,OCMD=16,OENG=32,OART=64,OAUR=128,OWARD=256,OHEXM=512,OKEY=1024,OAIR=2048,OEXI=4096}; // OAIR and OEXI: leaves the fight exiled, airbent or for good; OWARD ward 2, OHEXM hexproof from multicoloured, OKEY a commander that must die at once
struct Oc{ i8 p,t; u16 f; u8 stun; };
struct Opp{ int life; Oc c[32]; Oc re[6]; i8 reN,gyT,burst; bool cmdHit; i8 n; i8 prof; i8 eng; i8 rc,ra,sw,as,ct; bool dead; i8 cmdT,cmdTax; Oc cmd; i8 cool; u8 poison; Oc ret[6]; i8 retN; i8 gift,ramp,owe; /* cards my cards gave him, lands from Path to Exile, mana spent on recasting what I exiled or bounced */ bool island; i8 retEng; };
struct State{
 u64 seed; int turn,life; u8 seat; u8 hand[48]; int nh; u8 lib[100]; int nl; u8 gy[120]; int ng;
 Perm p[72]; int np; u16 nuid; bool landPlayed,cz,cmdHand; i8 tax; i8 fany,fcol; bool sun; bool emry; i8 zgy; i8 pend; bool saveArt; bool planet; int life0; u8 ex[4]; i8 nex; /* exiled with Zuko, playable this turn */ i8 left; /* mana that the last plan of the turn did not want, reserves included */ i8 drawn; /* cards drawn this turn, whoever has it */ bool anc; /* mana of Path of Ancestry in the last payment */ u8 allLand; /* Elsewhere Flask: every land makes this */ i8 spare; /* mana that the plan of the turn leaves free */
 Opp o[3]; bool won,dead,comboLoss,real,inOpp; u64 t0,t1; bool searched; u8 orch; int winT,deadT; const char*why; bool kiloHit; bool atkDone; int depth; int shuf; int rc;
 int stKilo,stProl,stDraw,stRem,stStop,stWipe; };
struct Ctx{ const u8*deck; Par par; double vn[NCARD],wn[NCARD]; double manaN,cardN,remN,holdN,atkN,wipeN,ihoN,trigN,eotN,engT; };
static int ABL=0; /* diagnosis only: switches off uses of my instant removal: 1 main phase, 2 mana held, 4 end of turn, 8 emergency block, 16 blockers, 32 combos, 64 kept in hand */ static thread_local Ctx G; static bool VERB=false;
static inline u64 mix(u64 x){x+=0x9e3779b97f4a7c15ULL;x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;x=(x^(x>>27))*0x94d049bb133111ebULL;return x^(x>>31);}
static inline u64 H(u64 s,u64 a,u64 b,u64 c){return mix(mix(mix(mix(s)^a)^(b*0x100000001b3ULL))^(c*0xc2b2ae3d27d4eb4fULL));}
static inline double UU(const State&s,int a,int b,int c=0){return (H(s.seed,a,b,c)>>11)*(1.0/9007199254740992.0);}
#define LOG(...) do{ if(VERB&&s.real) printf(__VA_ARGS__);}while(0)
template<class T,class N> static inline void rmAt(T*a,N&n,int i){for(int k=i;k+1<n;k++)a[k]=a[k+1];n--;}
// weights of the pilot, tuned once for every card of the pool in the same way (weights.txt), never for one comparison
static double TW[10]={1,1,1,1,1,1,1,1,1,1}, TV[NCARD], TC[NCARD];
static void loadWeights(const char*f){ for(int i=0;i<NCARD;i++)TV[i]=TC[i]=1; std::ifstream in(f); std::string l; while(std::getline(in,l)){ if(!l.empty()&&l.back()=='\r')l.pop_back(); if(l.empty()||l[0]=='#')continue; char k=l[0]; double x=atof(l.c_str()+2); size_t q=l.find(' ',2); std::string nm=q==std::string::npos?"":l.substr(q+1); if(k=='g')TW[atoi(nm.c_str())]=x; else {int id=-1;for(int i=1;i<NCARD;i++)if(nm==K[i].name)id=i; if(id<0){fprintf(stderr,"weights: %s\n",nm.c_str());exit(1);} (k=='v'?TV:TC)[id]=x;} } }
struct WOv{char k;int id;double x;}; // per-job override of one weight
static void setNoise(const std::vector<WOv>*ov=nullptr){ G.manaN=TW[0];G.cardN=TW[1];G.remN=TW[2];G.holdN=TW[3];G.atkN=TW[4];G.wipeN=TW[5];G.ihoN=TW[6];G.trigN=TW[7];G.eotN=TW[8];G.engT=TW[9]; for(int i=0;i<NCARD;i++){G.vn[i]=TV[i];G.wn[i]=TC[i];} if(ov)for(auto&o:*ov)(o.k=='v'?G.vn:G.wn)[o.id]=o.x; if(G.par.noise>0){ auto r=[&](int a,int b){return 1+G.par.noise*(2*((H(777+G.par.nseed,a,b,5)>>11)*(1.0/9007199254740992.0))-1);}; for(int i=0;i<NCARD;i++){G.vn[i]*=r(1,i);G.wn[i]*=r(2,i);} G.manaN*=r(3,1);G.cardN*=r(3,2);G.remN*=r(3,3);G.holdN*=r(3,4);G.atkN*=r(3,5);G.wipeN*=r(3,6);G.ihoN*=r(3,7);G.trigN*=r(3,8);G.eotN*=r(3,9);G.engT*=r(3,10);} }
static inline int popc(unsigned x){return (int)__popcnt(x);}
// ---------- zones and look-ups
static inline bool on(const Perm&p){return !(p.fl&PPHASE);}
static int find(const State&s,int id){for(int i=0;i<s.np;i++)if(s.p[i].id==id&&on(s.p[i]))return i;return -1;}
static int findUid(const State&s,u16 u){for(int i=0;i<s.np;i++)if(s.p[i].uid==u)return i;return -1;}
static int cnt(const State&s,int id){int n=0;for(int i=0;i<s.np;i++)n+=s.p[i].id==id&&on(s.p[i]);return n;}
static bool inHand(const State&s,int id){for(int i=0;i<s.nh;i++)if(s.hand[i]==id)return true;return false;}
static bool takeHand(State&s,int id){for(int i=0;i<s.nh;i++)if(s.hand[i]==id){rmAt(s.hand,s.nh,i);return true;}return false;}
static bool takeGy(State&s,int id){for(int i=0;i<s.ng;i++)if(s.gy[i]==id){rmAt(s.gy,s.ng,i);return true;}return false;}
static void toGy(State&s,int id){ if(id&&!is(id,TKN)&&s.ng<120)s.gy[s.ng++]=(u8)id; }
static void toHand(State&s,int id){ if(s.nh<48)s.hand[s.nh++]=(u8)id; }
static void touch(State&s,int slot){ if(slot<64)s.t0|=1ull<<slot; else s.t1|=1ull<<(slot-64); }
static void shuffleLib(State&s){ u64 key[100]; int idx[100]; u8 t[100]; s.shuf++; for(int i=0;i<s.nl;i++){key[i]=H(s.seed,1000+s.shuf,s.lib[i],7);idx[i]=i;} std::sort(idx,idx+s.nl,[&](int a,int b){return key[a]<key[b];}); for(int i=0;i<s.nl;i++)t[i]=s.lib[idx[i]]; memcpy(s.lib,t,s.nl); }
static int popTop(State&s){ int sl=s.lib[--s.nl]; touch(s,sl); return sl; }
static inline bool isArt(const Perm&p){return is(p.id,ART)||p.orig==METAMORPH;}
static inline bool isCr(const Perm&p){return is(p.id,CR)||p.an>0||(p.fl&PCREW)||(p.id==INSPIRIT&&p.ch>=8)||(p.id==UTHROS&&p.ch>=12);}
static int nArt(const State&s){int n=0;for(int i=0;i<s.np;i++)n+=on(s.p[i])&&isArt(s.p[i]);return n;}
static int nLand(const State&s){int n=0;for(int i=0;i<s.np;i++)n+=is(s.p[i].orig,LAND)&&on(s.p[i]);return n;}
static int totalCtr(const State&s){int n=0;for(int i=0;i<s.np;i++){const Perm&p=s.p[i];if(on(p)&&(isArt(p)||isCr(p)))n+=p.ch+p.p1;}return n;}
static int alive(const State&s){int n=0;for(int j=0;j<3;j++)n+=!s.o[j].dead;return n;}
// ---------- creature stats
struct Glob{ int art,awak,titan,ali,esc,atk; bool mus; };
static Glob globs(const State&s){ Glob g{}; for(int i=0;i<s.np;i++){const Perm&p=s.p[i]; if(!on(p))continue; g.art+=isArt(p); g.awak+=p.id==AWAKENER; g.titan+=p.id==TITAN; g.ali+=p.id==ALIBOU; g.esc+=p.id==ESCARPMENT;} return g; }
struct St{ int p,t,kw; };
static St stats(const State&s,const Glob&g,int i){ const Perm&c=s.p[i]; const Card&k=K[c.id]; St r{k.p,k.t,k.kw}; if(c.an){r.p=r.t=c.an;r.kw=0;} if(c.fl&PBIG){r.p=5;r.t=2;} if(c.fl&PPUMP){r.p+=3;r.t++;} if(c.id==EZIO&&c.p1>=2)r.kw|=FS; if(c.id==UTHROS&&c.ch>=12){r.p=g.art;r.kw|=FLY;} if(c.id==INSPIRIT&&c.ch>=8)r.kw|=FLY;
 r.p+=c.p1; r.t+=c.p1; bool a=isArt(c); if(a){ if(g.awak-(c.id==AWAKENER)>0)r.kw|=FLY; if(g.titan)r.kw|=TRM|HASTE; if(g.ali-(c.id==ALIBOU)>0)r.kw|=HASTE; }
 if(g.esc-(c.id==ESCARPMENT)>0)r.p++; if(c.fl&PUNB)r.kw|=UNB; if(c.fl&PHST)r.kw|=HASTE; if(c.fl&PFLY)r.kw|=FLY;
 if(c.id==HBVET&&!s.inOpp)r.kw|=FLY; if(c.id==RABAROO&&s.landPlayed&&!s.inOpp)r.kw|=FLY;
 for(int j=0;j<s.np;j++)if(s.p[j].att==c.uid&&s.p[j].att&&on(s.p[j])){ const Perm&e=s.p[j]; switch(e.id){ case HOOKBLADE:r.p++;if(!s.inOpp)r.kw|=FLY;break; case CWINGS:r.kw|=FLY;break; case GAUNTLET:r.p++;r.t++;break; case GAVEL:r.p+=e.ch;r.t+=e.ch;if(e.ch>=4)r.kw|=DS;break; case GSTAFF:r.p++;r.t++;r.kw|=FLY;break; case METEOR:r.p+=3;r.t+=3;break; case WINGSPAN:r.p+=2;r.t+=2;r.kw|=FLY;break; } }
 return r; }
// ---------- costs
static int reducers(const State&s){int n=0;for(int i=0;i<s.np;i++)if(on(s.p[i]))n+=s.p[i].id==SCULPTOR||s.p[i].id==MECHANAUT||s.p[i].id==CLOUDKEY;return n;}
static Cost costOf(const State&s,int id,int x){ Cost c=K[id].cost; if(id==CHALICE)c.g=(i8)(2*x); else if(id==CORNUCOPIA)c.g=(i8)(3*x); else if(id==WALKER)c.g=(i8)(2*x); else if(id==SURVEILLANCE||id==PULL)c.g=(i8)x; else if(id==FLESSON&&x)c.g=4; else if(id==OUTBURST&&x){c=Cost();c.g=5;c.c[0]=3;} else if(id==KILO)c.g+=s.tax; else if(id==OPATTACK&&s.kiloHit){c=Cost();c.g=2;c.c[3]=1;}
 int red=0; if(is(id,ART))red+=reducers(s); if(id==EMRY||id==MONITOR)red+=nArt(s); c.g=(i8)std::max(0,c.g-red); return c; }
// ---------- mana
struct Un{ u8 mask,kind,idx; i8 pri; }; // kind 0 permanent, 1 one-shot counter, 2 floating any, 3 floating colourless, 4 tapped by improvise or waterbend, 5 legend for the Relic, 6 converter
enum {F_OS=1,F_IMP=2,F_WB=4,F_SUN=8};
static int permOut(const State&s,const Perm&p){ if(!on(p))return 0; switch(p.id){ case SOLRING:return 2; case CHALICE:case CORNUCOPIA:return p.ch; case AUTOGEN:return p.ch+1; case SIGNET:case SPHERE:case ARRAY:case RELIC:case MINDSTONE:case TALISMAN:return 1; } if(is(p.id,LAND)&&p.id!=WILDS&&p.id!=TERRAMORPHIC&&p.id!=CITYSCAPE)return 1; return 0; }
static u8 baseMask(const State&s,const Perm&p,bool art){ switch(p.id){ case SOLRING:case CHALICE:case MINDSTONE:case BASTION:case GARDENS:case RUIN:case HQ:case TEASHOP:return 0; case SIGNET:case SPHERE:return W_|U_|R_; case TALISMAN:return W_|R_; case CORNUCOPIA:case AUTOGEN:case ARRAY:case RELIC:return ANY; case ORCHARD:return s.orch; case SPIRE:return art?ANY:0; } return L[p.id].mask; }
static int buildUnits(const State&s,Un*u,int fl){ int n=0; bool art=false; for(int i=0;i<s.np;i++)art|=on(s.p[i])&&isArt(s.p[i]);
 u8 have=0; int srcs=0; for(int i=0;i<s.np;i++){const Perm&p=s.p[i]; if((p.fl&PTAP))continue; int o=permOut(s,p); if(o>0){srcs++;have|=baseMask(s,p,art);}} if(s.fany)have|=ANY;
 auto add=[&](u8 m,int k,int i,int pr){ if(n<90){u[n++]={m,(u8)k,(u8)i,(i8)pr};} };
 for(int q=0;q<s.fany;q++)add(ANY,2,0,1); for(int q=0;q<s.fcol;q++)add(0,3,0,0);
 for(int i=0;i<s.np;i++){ const Perm&p=s.p[i]; if(!on(p))continue; int sa=(s.saveArt&&isArt(p)&&!is(p.id,CR))?30:0;
  if(p.fl&PTAP){ for(int q=p.mu;q<p.mo;q++)add(0,0,i,0); }
  else { int o=permOut(s,p); if(o>0){ u8 m=baseMask(s,p,art); if(s.allLand&&is(p.orig,LAND))m=s.allLand; else if(p.id==CBLUFFS)m=(have&(U_|R_))?(U_|R_):0; else if(p.id==RPRAIRIE)m=(have&(W_|R_))?(W_|R_):0; else if(p.id==SKYCLOUD){ if(srcs<2&&!s.fany&&!s.fcol)continue; m=0; /* one mana in, two out: one more generic mana, or W and U through the converter of pay1 */ }
    int pc=popc(m&(W_|U_|R_)); int pr= is(p.id,LAND)? (m?3+pc:3) : m?9+pc:2; add(m,0,i,pr+sa); for(int q=1;q<o;q++)add(0,0,i,pr+sa); } 
   if((fl&(F_IMP|F_WB))&&o==0&&(isArt(p)||((fl&F_WB)&&isCr(p)))&&p.id!=STRIONIC&&p.id!=LITHOFORM){ int pr=p.id==KILO?-5: isCr(p)?4:-1; if(p.id==CANNON||p.id==INSIGHT)pr=5; add(0,4,i,pr); } }
  if(fl&F_OS){ if(p.id==PRISM)for(int q=0;q<p.ch;q++)add(ANY,1,i,40); if(p.id==CRAWLER)for(int q=0;q<p.p1;q++)add(ANY,1,i,41); } }
 if(find(s,RELIC)>=0)for(int i=0;i<s.np;i++){const Perm&p=s.p[i]; if(on(p)&&!(p.fl&PTAP)&&isCr(p)&&is(p.id,LEG)&&p.id!=KILO)add(ANY,5,i,20);}
 return n; }
static bool kuhn(int r,const u64*adj,u64&seen,i8*um,const u8*ord,int n){ for(int q=0;q<n;q++){int x=ord[q]; if((adj[r]>>x&1)&&!(seen>>x&1)&&um[x]<0){um[x]=(i8)r;return true;}} for(int q=0;q<n;q++){int x=ord[q]; if((adj[r]>>x&1)&&!(seen>>x&1)){seen|=1ull<<x; if(kuhn(um[x],adj,seen,um,ord,n)){um[x]=(i8)r;return true;}}} return false; }
static void starDraw(State&s);
// pays a cost; nc receives how many colours were spent (sunburst, converge) when F_SUN is given
static bool pay1(State&s,const Cost&c,int fl,bool commit,int*nc,int conv){ Un u[96]; int n=buildUnits(s,u,fl); int g=c.g; if(conv==GARDENS){ int gi=find(s,GARDENS); if(gi<0||(s.p[gi].fl&PTAP))return false; for(int i=0;i<n;i++)if(u[i].kind==0&&u[i].idx==gi)u[i]={ANY,0,(u8)gi,12}; g++; } else if(conv==SKYCLOUD){ int x=-1; for(int i=0;i<n;i++)if(u[i].kind==0&&s.p[u[i].idx].id==SKYCLOUD&&!(s.p[u[i].idx].fl&PTAP))x=i; if(x<0)return false; u[x].mask=W_;u[x].pri=12; u[n]=u[x];u[n++].mask=U_; g++; } else if(conv==BARRELS){ int k=-1; for(int i=0;i<s.np;i++)if(s.p[i].id==BARRELS&&on(s.p[i])&&!(s.p[i].fl&PUSED))k=i; if(k<0)return false; u[n++]={ANY,6,(u8)k,12}; g++; } else if(conv==STAR){ int k=-1; for(int i=0;i<s.np;i++)if(s.p[i].id==STAR&&on(s.p[i])&&!(s.p[i].fl&PTAP))k=i; if(k<0)return false; u[n++]={ANY,6,(u8)k,12}; g++; }
 if(n>64)n=64; int pip=0; u8 pc[16]; for(int k=0;k<5;k++)for(int j=0;j<c.c[k];j++)pc[pip++]=(u8)k; int need=pip+g; if(need>n)return false; if(need==0){if(nc)*nc=0;return true;}
 u8 ord[64]; for(int i=0;i<n;i++)ord[i]=(u8)i; std::sort(ord,ord+n,[&](int a,int b){return u[a].pri!=u[b].pri?u[a].pri<u[b].pri:a<b;});
 i8 um[64]; memset(um,-1,sizeof um); u64 adj[24]; auto mk=[&](int k){u64 a=0;for(int x=0;x<n;x++)if(u[x].mask>>k&1)a|=1ull<<x;return a;};
 for(int i=0;i<pip;i++){adj[i]=mk(pc[i]); u64 seen=0; if(!adj[i]||!kuhn(i,adj,seen,um,ord,n))return false;}
 int ncol=0; if(fl&F_SUN){ bool has[5]={0,0,0,0,0}; for(int i=0;i<pip;i++)has[pc[i]]=true; static const int od[5]={1,0,3,2,4}; for(int z=0;z<5;z++){int k=od[z]; if(has[k]||g<=0)continue; adj[pip]=mk(k); if(!adj[pip])continue; i8 bk[64]; memcpy(bk,um,64); u64 seen=0; if(kuhn(pip,adj,seen,um,ord,n)){has[k]=true;pc[pip]=(u8)k;pip++;g--;} else memcpy(um,bk,64);} for(int k=0;k<5;k++)ncol+=has[k]; }
 int used=0; for(int x=0;x<n;x++)used+=um[x]>=0; if(used+g>n)return false; if(nc)*nc=ncol;
 for(int q=0;q<n&&g>0;q++){int x=ord[q]; if(um[x]<0){um[x]=99;g--;}}
 { auto sky=[&](int x){return u[x].kind==0&&s.p[u[x].idx].id==SKYCLOUD&&!(s.p[u[x].idx].fl&PTAP);}; int y=-1; for(int x=0;x<n;x++)if(um[x]>=0&&sky(x))y=x; // its {1} must come from another source, and no colour but W and U comes out
   if(y>=0){ bool ok=false; for(int x=0;x<n&&!ok;x++)if(um[x]>=0&&!sky(x)){ if(um[x]==99)ok=true; else if(pc[um[x]]<=1){ ok=conv!=SKYCLOUD; for(int w=0;w<n&&!ok;w++)ok=sky(w)&&um[w]==99&&(u[w].mask>>pc[um[x]]&1); } } if(!ok){ if(conv==SKYCLOUD)return false; int z=-1; for(int q=0;q<n&&z<0;q++)if(um[ord[q]]<0&&!sky(ord[q]))z=ord[q]; if(z<0)return false; um[z]=99; um[y]=-1; } } }
 if(!commit)return true;
 int star=-1; for(int x=0;x<n;x++){ if(um[x]<0)continue; Perm&p=s.p[u[x].idx]; switch(u[x].kind){ case 0: if(!(p.fl&PTAP)){ p.mo=(i8)(conv==SKYCLOUD&&p.id==SKYCLOUD?2:permOut(s,p)); p.mu=0; p.fl|=PTAP; if(p.id==ANCESTRY)s.anc=true; if(p.id==AUTOGEN)p.ch++; if(um[x]<20&&(p.id==ADARKAR||p.id==SHIVAN||p.id==BFORGE||p.id==SPIRE||p.id==TALISMAN))s.life--; } p.mu++; break;
   case 1: if(p.id==PRISM)p.ch--; else p.p1--; break; case 2: s.fany--;break; case 3: s.fcol--;break; case 4: p.fl|=PTAP; p.mu=p.mo=0; if(p.id==KILO)s.pend++; break; case 5: p.fl|=PTAP;p.mu=p.mo=0;break; case 6: if(p.id==BARRELS)p.fl|=PUSED; else star=p.uid; break; } }
 if(star>=0){ int k=findUid(s,(u16)star); if(k>=0){toGy(s,s.p[k].orig);rmAt(s.p,s.np,k);starDraw(s);} }
 return true; }
static bool pay(State&s,const Cost&c0,int fl,bool commit,int*nc=nullptr){ Cost c=c0; int ph=c.ph; c.ph=0; if((fl&F_SUN)&&find(s,SKYCLOUD)>=0){int a=-1,b=-1; if(!pay1(s,c,fl,false,&a,0))a=-1; if(pay1(s,c,fl,false,&b,SKYCLOUD)&&b>a)return pay1(s,c,fl,commit,nc,SKYCLOUD);}
 for(int life=0;life<=ph;life++){ Cost d=c; d.c[1]+=(i8)(ph-life); if(life&&s.life<=2*life+3)break; static const int cv[5]={0,SKYCLOUD,BARRELS,GARDENS,STAR}; for(int k=0;k<5;k++){ if(k&&find(s,cv[k])<0)continue; if(pay1(s,d,fl,commit,nc,cv[k])){ if(commit)s.life-=2*life; return true;} } }
 // Elsewhere Flask: sacrificed, every land becomes one basic type until the end of the turn
 if(!s.allLand){ int k=find(s,FLASK); if(k>=0)for(u8 m:{(u8)U_,(u8)W_,(u8)R_}){ s.allLand=m; if(pay1(s,c,fl,commit,nc,0)){ if(!commit)s.allLand=0; else { k=find(s,FLASK); if(k>=0&&!(s.p[k].fl&PTOK))toGy(s,FLASK); if(k>=0)rmAt(s.p,s.np,k); LOG("      Flask: one basic type for every land\n"); } return true; } s.allLand=0; } }
 return false; }
static bool can(const State&s,const Cost&c,int fl=0){return pay(const_cast<State&>(s),c,fl,false);}
static Cost mk(int g,const char*col=""){Cost c=parseCost(col);c.g+=(i8)g;return c;}
static int avail(const State&s,int fl=0){Un u[96];return buildUnits(s,u,fl);}
static int prodM(const State&s){int n=0;for(int i=0;i<s.np;i++)n+=permOut(s,s.p[i]);return n;}
