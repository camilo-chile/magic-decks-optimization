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
#include <atomic>
#include <mutex>
#include <fstream>
#include <iostream>
#include <sstream>
#include <map>
#include <intrin.h>
#undef EDOM
typedef uint8_t u8; typedef int8_t i8; typedef uint16_t u16; typedef uint32_t u32; typedef uint64_t u64; typedef u16 cid;
enum {CR=1,LEG=2,ART=4,ENC=8,INS=16,SOR=32,EQP=64,ROCK=128,TKN=256,LAND=512,BASIC=1024,PW=2048,FLASH=4096,AURA=8192,LES=16384};
enum {FLY=1,DT=2,HASTE=4,VIG=8,LL=16,TRM=32,DEFN=64,WARD=128,HEX=256,FS=512,UNB=1024,FEAR=2048,INDES=4096};
enum Id {
#define X(id,n,c,t,p,q,k,v) id,
#include "cards.h"
CARDS
#undef X
NCARD};
enum {cU=1,cB=2,cR=4};
struct Cost{ i8 r[8]={0,0,0,0,0,0,0,0}; int col()const{return r[1]+r[2]+r[3]+r[4]+r[5]+r[6]+r[7];} int tot()const{return r[0]+col();} };  // r[mask] coloured/hybrid pips, r[0] generic
static Cost parseCost(const char*s){Cost c;for(;*s;s++){switch(*s){case 'X':break;case 'U':c.r[1]++;break;case 'B':c.r[2]++;break;case 'R':c.r[4]++;break;case 'Y':c.r[5]++;break;case 'Z':c.r[3]++;break;case 'W':c.r[6]++;break;default:c.r[0]+=*s-'0';}}return c;}
struct Card{const char*name;Cost cost;int type,p,t,kw;double val;int mv;bool ub,ur;bool hasX;};
static Card K[NCARD];
static void initCards(){int i=0;
#define X(id,n,c,ty,p_,t_,k,v) {Card&x=K[i++];x.name=n;x.cost=parseCost(c);x.type=ty;x.p=p_;x.t=t_;x.kw=k;x.val=v;x.mv=x.cost.tot();x.ub=strpbrk(c,"UYZ")!=nullptr;x.ur=strpbrk(c,"RY")!=nullptr;x.hasX=strchr(c,'X')!=nullptr;}
CARDS
#undef X
 K[RTF].mv=2;
}
static inline bool is(int id,int t){return (K[id].type&t)!=0;}
static inline bool spellIS(int id){return is(id,INS|SOR);}
static inline bool historic(int id){return is(id,LEG|ART)||id==REVEZIO;}
enum {E_UN=0,E_TAP,E_CHECK,E_BATTLE,E_SHOW,E_PAL};
struct LandT{u8 mask,sub,ent,chk;bool pain;}; static LandT L[NCARD];
static void initLands(){auto S=[&](int id,int m,int sub,int e,int c=0,bool p=false){L[id]={(u8)m,(u8)sub,(u8)e,(u8)c,p};};
 const int U=1,B=2,R=4;
 S(COMMAND_TOWER,7,0,E_UN);S(SPIRE,7,0,E_UN,0,true);S(ORCHARD,0,0,E_UN);S(SREEF,U|R,0,E_UN,0,true);S(URIVER,U|B,0,E_UN,0,true);S(SSPRINGS,B|R,0,E_UN,0,true);
 S(ESTUARY,U|B,0,E_SHOW,U|B);S(FRUINS,B|R,0,E_SHOW,B|R);S(FSNARL,U|R,0,E_SHOW,U|R);S(CBLUFFS,0,0,E_UN);S(SRUINS,0,0,E_UN);
 S(SFALLS,U|R,0,E_CHECK,U|R);S(CATACOMB,U|B,0,E_CHECK,U|B);S(DSUMMIT,B|R,0,E_CHECK,B|R);S(HOLLOW,U|B,U|B,E_BATTLE);S(MARSH,B|R,B|R,E_BATTLE);
 S(ANCESTRY,7,0,E_TAP);S(SLOUGH,B|R,B|R,E_TAP);S(DCATA,0,0,E_UN);S(SBRIDGE,0,0,E_UN);S(FNPALACE,R,0,E_PAL);S(PASSAGE,0,0,E_UN);
 S(WILDS,0,0,E_TAP);S(EXPANSE,0,0,E_TAP);S(CITYSCAPE,0,0,E_TAP);S(TDECEIT,U|B,0,E_TAP);S(TEPIPHANY,U|R,0,E_TAP);S(TMALICE,B|R,0,E_TAP);
 S(TBLUFF,R,0,E_TAP);S(TISLE,U,0,E_TAP);S(TMOOR,B,0,E_TAP);S(BACKWATER,U|B,0,E_TAP);S(AENGINE,U|R,0,E_TAP);S(SPASS,U|B,0,E_TAP);S(ICETUN,U|B,U|B,E_TAP);
 S(RUMBLE,0,0,E_UN);S(ABSTERGO,0,0,E_UN);S(SANDBAR,U,0,E_TAP);S(CBRIDGE,7,0,E_TAP);S(HIDEOUT,0,0,E_UN);S(GARDENS,0,0,E_UN);S(GFURN,R,0,E_UN);S(SEATS,U,0,E_UN);S(ENCAMP,0,0,E_UN);
 S(ISLAND,U,U,E_UN);S(SWAMP,B,B,E_UN);S(MOUNTAIN,R,R,E_UN);
}
// ---------------- state
enum {TAP=1,SICK=2,TOK=4,ATT=8,HERO=16,TFS=32,TEV=64,THEX=128,THASTE=256,TTRM=512,PAIR=1024,USED=2048};
enum {EB=1,EH=2,EC=4,EF=8,EG=16,EHH=32,EM=64,EGL=128,EGA=256};
struct Cr{cid id;i8 ctr;i8 pp,pt;u16 eq,fl;i8 def,nb;i8 b[3];}; // pp/pt until end of turn; def = attacked player; b = blockers
struct Pm{cid id;u8 tap;i8 ctr;};
struct Ld{cid id;u8 tap;u8 mask;};
enum {OFLY=1,OBLK=2,OART=4,OTOK=8,OTAP=16,OCMD=32,OCTR=64,OMUL=128,OENG=256,OFROG=512,OSICK=1024,OHEX=2048,OSTUN=4096,OLOCK=8192,OWARD=16384,ONMUL=32768};
enum {KRE=3,GHY=4,NIV=5,TVL=6};
struct Oc{i8 p,t,mv;u16 f;u8 k=0;}; // k: profile of a friend's commander (3 Krenko, 4 Ghyrson, 5 Niv-Mizzet, 6 Teval)
struct Opp{int life;int cmdDmg;i8 n;Oc c[22];i8 prof;double blockP;i8 engA,engE,nRem,nCtr,nWipe,nDis;i8 cmd;i8 cmdTax;i8 cmdNext;Oc cmdC;i8 nb;Oc back[6];i8 comboCd;bool dead;bool hitMe;bool skip;i8 lkA,lkE;i8 bk[4];i8 xc,nAsw;bool over;bool bcmd;};  // lkA/lkE: lock pieces (artifact, enchantment); bk: bounced engine A/E, lock A/E
struct State{
 u64 seed;int turn,seat,life;
 cid hand[128];int nh;u8 lib[100];int nl;cid gy[140];int ng;cid thx[60];int nt;bool thxOpen;bool off;bool dmgCr;cid ply[24];i8 plyT[24];int npl;   // ply: exiled cards that may be played until a turn
 Cr c[36];int nc;Pm p[36];int np;Ld l[30];int ln;int treas,clue;
 i8 pool[8];int fire;                       // floating mana by mask; fire = {R} that lasts until end of combat
 bool cz;int casts;bool inCombat,post;int combats;
 bool revd;bool landPlayed;int landfalls;bool lostLife,cmdHit;int nCast,nDraw,nDt;bool revolt;
 int siege;int narL;int monarch;int recCtr;bool recArm;bool infTok;int cdef;
 Opp o[3];u8 orch;int shuf;int rc;
 bool won,dead,winCombo;int winT,deadT;int how;int storm;
 u64 touch[2];bool tutored;bool keepRed;bool pm1;
 i8 inc[16];int nInc;
 int stAtt,stCopies,stDraw,stWinTry;
};
static thread_local int NOWT=0; // current turn, for the values of the pilot
struct Par{int norev=0;int xh=0,xb=0;double rem=1,blk=1,noise=0;int nseed=0;int pod=0;double hold=1;double combo=1;int cap=15;double thr=1;double cmbx=1,engx=1,grow=1;int fast=0;double pp[40]={0.7,2.2,0.924,2.618,2.2,1.6,6.5,1.9,1.04,4.84,0.7,0.77,0.12,0.16,1,1.1,0,3,17.6,3.36,3,1,0.35,20,1.6,1.12,1.0,.7,.4,.9,0,.6,.375,12,.8,1.2,12};}; // pp: pilot weights, tuned on three lists, the keep weights 19 and 32 again on four (README)
struct Ctx{const cid*deck;Par par;double sc[NCARD];double tune[NCARD];double keep[NCARD];u8 slot[NCARD];};
static thread_local Ctx G; static bool VERB=false; static thread_local bool TRACEOK=true;struct Mute{bool o=TRACEOK;Mute(){TRACEOK=false;}~Mute(){TRACEOK=o;}}; // copies of the state are played silently
static inline u64 mix(u64 x){x+=0x9e3779b97f4a7c15ULL;x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;x=(x^(x>>27))*0x94d049bb133111ebULL;return x^(x>>31);}
static inline u64 H(u64 s,u64 a,u64 b,u64 c){return mix(mix(mix(mix(s)^a)^(b*0x100000001b3ULL))^(c*0xc2b2ae3d27d4eb4fULL));}
static inline double UU(const State&s,int a,int b,int c){return (H(s.seed,a,b,c)>>11)*(1.0/9007199254740992.0);}
#define LOG(...) do{ if(VERB&&TRACEOK) printf(__VA_ARGS__);}while(0)
template<class T,class N> static inline void rmAt(T*a,N&n,int i){for(int k=i;k+1<n;k++)a[k]=a[k+1];n--;}
static inline int popc(unsigned x){return (int)__popcnt(x);}
// ---------------- lookups
static int permIdx(const State&s,int id){for(int i=0;i<s.np;i++)if(s.p[i].id==id)return i;return -1;}
static int crIdx(const State&s,int id){for(int i=0;i<s.nc;i++)if(s.c[i].id==id)return i;return -1;}
static int crCnt(const State&s,int id){int n=0;for(int i=0;i<s.nc;i++)n+=s.c[i].id==id;return n;}
static bool inHand(const State&s,int id){for(int i=0;i<s.nh;i++)if(s.hand[i]==id)return true;return false;}
static bool inGy(const State&s,int id){for(int i=0;i<s.ng;i++)if(s.gy[i]==id)return true;return false;}
static bool inLib(const State&s,int id){for(int i=0;i<s.nl;i++)if(G.deck[s.lib[i]]==id)return true;return false;}
static int cmdIdx(const State&s){for(int i=0;i<s.nc;i++)if(s.c[i].id==AZULA&&!(s.c[i].fl&TOK))return i;return -1;}
static int nAlive(const State&s){int n=0;for(int j=0;j<3;j++)n+=!s.o[j].dead;return n;}
static int nArt(const State&s){int n=s.treas+s.clue;for(int i=0;i<s.ln;i++)n+=is(s.l[i].id,ART);for(int i=0;i<s.np;i++)n+=is(s.p[i].id,ART);for(int i=0;i<s.nc;i++)n+=is(s.c[i].id,ART);return n;}
// ---------------- creature stats
struct St{int p,t,kw;};
static int floatable(const State&s){int m=s.inCombat?s.fire:0;for(int q=0;q<8;q++)m+=s.pool[q];for(int i=0;i<s.ln;i++)m+=!s.l[i].tap;for(int i=0;i<s.np;i++)if(!s.p[i].tap&&is(s.p[i].id,ROCK))m+=s.p[i].id==SOL?2:s.p[i].id==CHALICE?s.p[i].ctr:s.p[i].id==PRISM?0:1;return m;}
static St stats(const State&s,int i){const Cr&c=s.c[i];const Card&k=K[c.id];St r{(c.fl&HERO?4:k.p)+c.ctr+c.pp,(c.fl&HERO?4:k.t)+c.ctr+c.pt,k.kw};
 if(c.id==SKA)r.p+=nArt(s);if(c.id==DSWARM){int n=0;for(int g=0;g<s.ng;g++)n+=!is(s.gy[g],CR|LAND);r.p+=n;}
 if(c.eq&EB)r.kw|=HASTE|HEX;if(c.eq&EH){r.p+=2;r.t+=2;if(is(c.id,LEG)&&!(c.fl&HERO))r.kw|=HEX;}if(c.eq&EC)r.kw|=VIG|TRM|HASTE;if(c.eq&EF){r.p++;r.kw|=HASTE;}
 if(c.eq&EM)r.kw|=FLY|LL;if(c.eq&EGL)r.kw|=FLY;if(c.eq&EGA){r.p++;r.t++;}
 if(s.siege==2&&permIdx(s,SIEGE)>=0){r.p++;r.kw|=TRM|HASTE;}
 if(c.fl&TFS)r.kw|=FS;if(c.fl&TEV)r.kw|=UNB;if(c.fl&THEX)r.kw|=HEX;if(c.fl&THASTE)r.kw|=HASTE;if(c.fl&TTRM)r.kw|=TRM;
 if(c.id==OZAI&&floatable(s)>=6)r.kw|=FLY|INDES;
 if((c.id==AZULA||c.id==OZAI||c.id==AZHUNT||c.id==ZUKOX||c.id==ZUKOAH)){if(permIdx(s,COVER)>=0)r.kw|=FEAR;if(crIdx(s,LOLI)>=0)r.kw|=LL;}
 if(c.id==DEPTHG&&r.p>=5)r.kw&=~DEFN;int mo=crCnt(s,MORAUG);if(mo&&s.combats>0)r.p+=s.combats; return r;}
static int fbOf(int id){return id==AZULA?2:id==OZAI?4:id==AZHUNT?2:id==ZUKOX?3:id==RANSHAW||id==ZHAO?2:id==T_SOLDIER?1:id==FSAGES?1:0;}
static int lwz(const State&s){bool l=false,c=false;for(int i=0;i<s.nc;i++){l|=s.c[i].id==LWAX&&(s.c[i].fl&TAP)&&s.c[i].ctr==1;c|=s.c[i].id==AZULA&&!(s.c[i].fl&TOK);}return l&&c;} // Lwaxana Troi, tapped and linked to Azula: each trigger of hers happens once more
static int nAz(const State&s){int n=0;for(int i=0;i<s.nc;i++)n+=s.c[i].id==AZULA&&(s.c[i].fl&ATT);return n?n+lwz(s):0;}
// ---------------- mana
struct Un{u8 mask;i8 kind,idx,pri;u8 pain;}; // kind 0 land,1 perm,2 treasure,3 pool,4 fire,5 filter output,6 crawler counter
struct Fil{i8 kind,idx;u8 out[2];i8 nout;u8 need;bool idle;};
static int banks(const State&s);
static int buildUnits(const State&s,Un*u,Fil*f,int&nf){const bool rl=!s.inCombat&&!s.pm1&&banks(s)==1,p1=s.pm1&&!s.inCombat;int n=0;nf=0;bool lan=permIdx(s,LANTERN)>=0;
 auto add=[&](int m,int k,int idx,int pri,int pain=0){if(k<=1||k==3){if(rl&&(m&4))pri=std::min(13,pri+(k==3?12:8));else if(p1&&k<=1&&m)pri=std::min(13,pri+((m&1)?1:0)-(m==4?1:0));}if(n<150)u[n++]={(u8)m,(i8)k,(i8)idx,(i8)pri,(u8)pain};};
 auto pr=[](int m){return 1+popc(m)*2;};
 if(s.fire>0&&s.inCombat)for(int i=0;i<s.fire;i++)add(4,4,0,-10);
 for(int m=0;m<8;m++)for(int i=0;i<s.pool[m];i++)add(m,3,m,-6+popc(m));
 for(int i=0;i<s.ln;i++){if(s.l[i].tap)continue;int id=s.l[i].id;if(lan){add(7,0,i,id==FNPALACE||id==PASSAGE?8:7);continue;}
  switch(id){case CBLUFFS:if(nf<8)f[nf++]={0,(i8)i,{5,5},2,5,true};break;case SRUINS:if(nf<8)f[nf++]={0,(i8)i,{3,3},2,3,true};break;
   case DCATA:if(nf<8)f[nf++]={0,(i8)i,{1,2},2,0,false};break;case SBRIDGE:if(nf<8)f[nf++]={0,(i8)i,{2,4},2,0,false};break;
   case RUMBLE:case ABSTERGO:case HIDEOUT:case GARDENS:if(nf<8)f[nf++]={0,(i8)i,{7,0},1,0,true};break;
   case ENCAMP:{bool cr=false;for(int q=0;q<s.nc;q++)cr|=!(s.c[q].fl&TAP)&&s.c[q].id!=AZULA;add(cr?7:0,0,i,cr?7:1);break;}
   default:{int m=id==ORCHARD?s.orch:id==SPIRE&&!nArt(s)?0:s.l[i].mask;add(m,0,i,pr(m),L[id].pain);}}}
 for(int i=0;i<s.np;i++){if(s.p[i].tap||!is(s.p[i].id,ROCK))continue;switch(s.p[i].id){case SOL:add(0,1,i,0);add(0,1,i,0);break;case MINDST:case PTALIS:add(0,1,i,1);break;
   case CHALICE:for(int q=0;q<s.p[i].ctr;q++)add(0,1,i,0);break;case FELLWAR:add(s.orch,1,i,pr(s.orch));break;case LOCKET:add(3,1,i,5);break;case SKULL:add(1,1,i,3);break;
   case PRISM:for(int q=0;q<s.p[i].ctr;q++)add(7,1,i,12);break;
   case SIG_UB:if(nf<8)f[nf++]={1,(i8)i,{1,2},2,0,false};break;case SIG_UR:if(nf<8)f[nf++]={1,(i8)i,{1,4},2,0,false};break;case SIG_BR:if(nf<8)f[nf++]={1,(i8)i,{2,4},2,0,false};break;
   default:add(7,1,i,7);}}
 if(permIdx(s,RELICL)>=0)for(int i=0;i<s.nc;i++)if(is(s.c[i].id,LEG)&&(s.c[i].fl&SICK)&&!(s.c[i].fl&TAP)&&!(stats(s,i).kw&HASTE))add(7,7,i,13);
 for(int i=0;i<s.nc;i++)if(s.c[i].id==CRAWLER)for(int q=0;q<s.c[i].ctr;q++)add(7,6,i,11);
 if(s.ln)for(int i=0;i<s.nc;i++)if(s.c[i].id==NPATROL&&!(s.c[i].fl&(TAP|SICK))){int m=0;for(int q=0;q<s.ln;q++){int z=lan?7:s.l[q].id==ORCHARD?s.orch:s.l[q].mask;if(popc(z)>popc(m))m=z;}add(m,7,i,9);}
 int tr=std::min(s.treas,60);for(int i=0;i<tr;i++)add(7,2,0,14);
 return n;}
static inline bool feas(const int*cnt,int tot,const int*rq,int rtot){if(rtot>tot)return false;for(int S=1;S<8;S++){int nd=0,av=0;for(int m=1;m<8;m++){if((m&~S)==0)nd+=rq[m];if(m&S)av+=cnt[m];}if(nd>av)return false;}return true;}
static const u8*subOrder(){static u8 t[256];static bool ok=[](){int n=0;for(int k=0;k<=8;k++)for(int i=0;i<256;i++)if(popc(i)==k)t[n++]=(u8)i;return true;}();(void)ok;return t;}
// find the smallest set of filters that makes the payment possible; -1 = impossible
static int solve(const Un*u,int n,const Fil*f,int nf,const int*rq,int rtot,int*cntOut=nullptr){
 int c0[8]={0};for(int i=0;i<n;i++)c0[u[i].mask]++;const u8*ord=subOrder();int full=1<<nf;
 for(int q=0;q<256;q++){int sub=ord[q];if(sub>=full)continue;int c[8];memcpy(c,c0,sizeof c);int r[8];memcpy(r,rq,sizeof r);int tot=n,rt=rtot;bool ok=true;
  for(int k=0;k<nf;k++){if(sub>>k&1){int nd=f[k].need;int src=0;for(int m=0;m<8;m++)if(nd==0||(m&nd))src+=c0[m];
     if(!src){ // the input may come from another active filter with a free input
       for(int k2=0;k2<nf;k2++)if(k2!=k&&(sub>>k2&1))for(int z=0;z<f[k2].nout;z++)if(nd==0||(f[k2].out[z]&nd)){int s2=0;for(int m=0;m<8;m++)if(f[k2].need==0||(m&f[k2].need))s2+=c0[m];src+=s2>0;}
       if(!src){ok=false;break;}}
     r[nd]++;rt++;for(int z=0;z<f[k].nout;z++){c[f[k].out[z]]++;tot++;}}
   else if(f[k].idle){c[0]++;tot++;}}
  if(!ok)continue;if(feas(c,tot,r,rt)){if(cntOut)memcpy(cntOut,c,sizeof c);return sub;}}
 return -1;}
static bool can(const State&s,const Cost&c,const Cost*res=nullptr){Un u[160];Fil f[8];int nf;int n=buildUnits(s,u,f,nf);int rq[8],t=0;for(int m=0;m<8;m++){rq[m]=c.r[m]+(res?res->r[m]:0);t+=rq[m];}int cap=n;for(int k=0;k<nf;k++)cap+=f[k].nout;if(t>cap)return false;return solve(u,n,f,nf,rq,t)>=0;}
static bool pay(State&s,const Cost&c,const Cost*res=nullptr){if(c.tot()==0)return true;Un u[200];Fil f[8];int nf;int n=buildUnits(s,u,f,nf);int rq[8],t=0;
 for(int m=0;m<8;m++){rq[m]=c.r[m]+(res?res->r[m]:0);t+=rq[m];}int cnt[8];int sub=solve(u,n,f,nf,rq,t,cnt);if(sub<0){if(res)return pay(s,c,nullptr);return false;}
 int own[8];for(int m=0;m<8;m++)own[m]=c.r[m];int rt=t;
 for(int k=0;k<nf;k++){if(sub>>k&1){own[f[k].need]++;rq[f[k].need]++;rt++;for(int z=0;z<f[k].nout;z++)u[n++]={f[k].out[z],5,(i8)k,1,0};}else if(f[k].idle)u[n++]={0,f[k].kind,f[k].idx,1,0};}
 int tot=n;bool used[200]={0};bool colUse[200]={0};static const int mo[8]={1,2,4,3,5,6,7,0};int left[8];memcpy(left,rq,sizeof left);
 for(int q=0;q<8;q++){int m=mo[q];for(int j=0;j<own[m];j++){int b=-1;int bp=99;for(int pass=0;pass<2&&b<0;pass++)for(int x=0;x<n;x++){if(used[x])continue;if(m&&!(u[x].mask&m))continue;if(u[x].pri>=bp)continue;
     if(pass==0){cnt[u[x].mask]--;left[m]--;bool ok=feas(cnt,tot-1,left,rt-1);cnt[u[x].mask]++;left[m]++;if(!ok)continue;}b=x;bp=u[x].pri;}
   if(b<0)return false;used[b]=true;colUse[b]=m!=0;cnt[u[b].mask]--;left[m]--;tot--;rt--;}}
 const int tr0=s.treas;for(int x=0;x<n;x++){if(u[x].kind==5){if(!used[x])s.pool[u[x].mask]++;continue;}if(!used[x])continue;
  switch(u[x].kind){case 0:s.l[u[x].idx].tap=1;if(u[x].pain&&colUse[x])s.life--;break;case 1:if(s.p[u[x].idx].id==PRISM)s.p[u[x].idx].ctr--;else if(s.p[u[x].idx].id==CHALICE||s.p[u[x].idx].id==SOL){if(!s.p[u[x].idx].tap){s.p[u[x].idx].tap=1;int extra=(s.p[u[x].idx].id==SOL?2:s.p[u[x].idx].ctr);int us=0;for(int y=0;y<n;y++)us+=used[y]&&u[y].kind==1&&u[y].idx==u[x].idx;s.pool[0]+=(i8)(extra-us);}}else s.p[u[x].idx].tap=1;break;
   case 2:s.treas--;s.revolt=true;break;case 3:s.pool[u[x].idx]--;break;case 4:s.fire--;break;case 6:s.c[u[x].idx].ctr--;break;case 7:s.c[u[x].idx].fl|=TAP;break;}}
 for(int k=0;k<nf;k++)if(sub>>k&1){if(f[k].kind==0)s.l[f[k].idx].tap=1;else s.p[f[k].idx].tap=1;}
 if(s.treas<tr0){int z=crCnt(s,ZHAO)*(tr0-s.treas);if(z)for(int i=0;i<s.nc;i++)s.c[i].pp=(i8)std::min(100,s.c[i].pp+z);} // Zhao: each Treasure sacrificed
 return true;}
static int manaAvail(const State&s){Un u[160];Fil f[8];int nf;int n=buildUnits(s,u,f,nf);for(int k=0;k<nf;k++)n+=f[k].idle||n>0?1:0;return n;}
static int manaTotal(const State&s){int n=s.ln;for(int i=0;i<s.np;i++)if(is(s.p[i].id,ROCK))n+=s.p[i].id==SOL?2:s.p[i].id==CHALICE?s.p[i].ctr:s.p[i].id==PRISM?0:1;n+=crCnt(s,CRAWLER)+crCnt(s,NPATROL);return n;}
static u8 coloursHave(const State&s){if(permIdx(s,LANTERN)>=0)return 7;u8 m=0;for(int i=0;i<s.ln;i++){int id=s.l[i].id;m|=id==ORCHARD?s.orch:id==CBLUFFS?0:id==DCATA?3:id==SBRIDGE?6:(id==RUMBLE||id==ABSTERGO||id==HIDEOUT||id==GARDENS)?7:s.l[i].mask;}
 for(int i=0;i<s.np;i++)switch(s.p[i].id){case ARCANE:case WATERSKIN:case SPHERE:case SOLARR:case RELICL:m|=7;break;case FELLWAR:m|=s.orch;break;case SIG_UB:case LOCKET:m|=3;break;case SIG_UR:m|=5;break;case SIG_BR:m|=6;break;case SKULL:m|=1;break;}return m;}
// untap up to n lands; untapped lands are tapped for floating mana first if that lets more lands untap
static void untapLands(State&s,int n,bool wantFloat){bool lan=permIdx(s,LANTERN)>=0;int tp=0;for(int i=0;i<s.ln;i++)tp+=s.l[i].tap!=0;
 if(wantFloat)for(int i=0;i<s.ln&&tp<n;i++)if(!s.l[i].tap){int id=s.l[i].id;int m=lan?7:id==ORCHARD?s.orch:s.l[i].mask;if(!lan&&(id==DCATA||id==SBRIDGE))continue;s.l[i].tap=1;s.pool[m]++;tp++;}
 for(int k=0;k<n;k++){int b=-1,bv=-1;for(int i=0;i<s.ln;i++)if(s.l[i].tap){int id=s.l[i].id;int v=lan?7:id==CBLUFFS||id==SRUINS?4:id==DCATA||id==SBRIDGE?3:1+2*popc(id==ORCHARD?s.orch:s.l[i].mask);if(v>bv){bv=v;b=i;}}if(b<0)break;s.l[b].tap=0;}}
// Horizon Stone and Ozai keep every unspent mana, Electro (and The Last Agni Kai this turn) the red one
static int banks(const State&s){return permIdx(s,HORIZON)>=0||crIdx(s,OZAI)>=0?2:crIdx(s,ELECTRO)>=0?1:0;}
// just before our untap step everything still untapped is tapped for mana that stays
static void bankAll(State&s){int bk=banks(s);if(!bk)return;bool lan=permIdx(s,LANTERN)>=0;int red=0,oth=0,conv=0;
 for(int i=0;i<s.ln;i++){if(s.l[i].tap)continue;s.l[i].tap=1;int id=s.l[i].id;if(id==SBRIDGE&&!lan){conv++;continue;}if(id==DCATA&&!lan){oth++;continue;}if(id==CBLUFFS&&!lan){conv++;continue;}int m=lan?7:id==ORCHARD?s.orch:id==SPIRE&&!nArt(s)?0:s.l[i].mask;(m&4?red:oth)++;}
 for(int i=0;i<s.np;i++){int id=s.p[i].id;if(s.p[i].tap||!is(id,ROCK)||id==PRISM)continue;s.p[i].tap=1;switch(id){case SOL:oth+=2;break;case CHALICE:oth+=s.p[i].ctr;break;case MINDST:case PTALIS:case LOCKET:case SKULL:case SIG_UB:oth++;break;case FELLWAR:(s.orch&4?red:oth)++;break;case SIG_UR:case SIG_BR:conv++;break;case WATERSKIN:for(int j=0;j<3;j++)red+=!s.o[j].dead;break;default:red++;}}
 if(!red&&!oth&&s.pool[0]+s.pool[4]==0)conv=0;for(;conv>0;conv--){red++;} // a filter gives one red net: its input is another mana, coloured in exchange
 int n=red+oth;auto put=[&](int m,int k){s.pool[m]=(i8)std::min(100,s.pool[m]+k);};if(crIdx(s,OZAI)>=0)put(4,n);else if(permIdx(s,HORIZON)>=0){if(crIdx(s,ELECTRO)>=0){put(4,red);put(0,oth);}else put(0,n);}else put(4,red);}
static void emptyPool(State&s,bool endCombat){bool oz=crIdx(s,OZAI)>=0,el=crIdx(s,ELECTRO)>=0||s.keepRed,hz=permIdx(s,HORIZON)>=0;int f=endCombat?s.fire:0;if(endCombat)s.fire=0;
 if(oz){int t=f;for(int m=0;m<8;m++){t+=s.pool[m];s.pool[m]=0;}s.pool[4]=(i8)std::min(t,100);return;}
 int keepR=0,rest=0;for(int m=0;m<8;m++){if(m&4)keepR+=s.pool[m];else rest+=s.pool[m];s.pool[m]=0;}
 if(el){s.pool[4]=(i8)std::min(100,keepR+f);if(hz)s.pool[0]=(i8)std::min(100,rest);}else if(hz)s.pool[0]=(i8)std::min(100,keepR+rest+f);}
