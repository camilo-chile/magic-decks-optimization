#pragma once
// State, mana, zones. Colours: W=1 R=2 G=4 (the deck is Naya); colourless = mask 0.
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
enum {CR=1,LEG=2,ART=4,ENC=8,INS=16,SOR=32,PW=64,LAND=128,BASIC=256,EQP=512,AURA=1024,SAGA=2048,ALLY=4096,LES=8192,VEH=1<<14,FOODT=1<<15,SHR=1<<16,HUM=1<<17,TKN=1<<18};
enum {FLY=1,TRM=2,HASTE=4,VIG=8,REACH=16,FS=32,DS=64,DEFN=128,LL=256,DTH=512,MEN=1024,UNB=2048};
enum Id {
#define X(id,n,c,t,p,q,k,m) id,
#include "cards.h"
CARDS
#undef X
NID};
#define TOPH TOPH_THE_FIRST_METALBENDER
struct Cost{ u8 pm[8]={0,0,0,0,0,0,0,0}; int g=0; int pips()const{int n=0;for(int i=1;i<8;i++)n+=pm[i];return n;} int tot()const{return pips()+g;} };
static Cost pc(const char*s){Cost r;for(;*s;s++){switch(*s){case 'W':r.pm[1]++;break;case 'R':r.pm[2]++;break;case 'G':r.pm[4]++;break;case 'a':r.pm[3]++;break;case 'b':r.pm[5]++;break;case 'c':r.pm[6]++;break;case 'X':break;default:r.g+=*s-'0';}}return r;}
struct Card{const char*name;Cost c;int type;int p,t,kw,mv;}; static Card K[NID];
struct Land{u8 mask;u8 ent;u8 chk;u8 pain;}; static Land L[NID]; static u8 LT[NID]; // LT: basic land types of the land (W Plains, R Mountain, G Forest)
enum {E_UN=0,E_TAP,E_CHECK,E_SNARL,E_BASIC1,E_BASIC2};
static void initCards(){int i=0;
#define X(id,n,c_,t_,p_,q_,k_,m_) {Card&x=K[i++];x.name=n;x.c=pc(c_);x.type=t_;x.p=p_;x.t=q_;x.kw=k_;x.mv=m_;}
CARDS
#undef X
 memset(L,0,sizeof L);memset(LT,0,sizeof LT); auto S=[&](int id,int m,int e=E_UN,int c=0,int pain=0){L[id]={(u8)m,(u8)e,(u8)c,(u8)pain};};
 S(FOREST,4);S(MOUNTAIN,2);S(PLAINS,1);LT[FOREST]=4;LT[MOUNTAIN]=2;LT[PLAINS]=1;
 S(COMMAND_TOWER,7);S(EXOTIC_ORCHARD,0);S(ROOTBOUND_CRAG,6,E_CHECK,6);S(SUNPETAL_GROVE,5,E_CHECK,5);S(CLIFFTOP_RETREAT,3,E_CHECK,3);S(GAME_TRAIL,6,E_SNARL,6);S(FORTIFIED_VILLAGE,5,E_SNARL,5);S(FURYCALM_SNARL,3,E_SNARL,3);
 S(RUGGED_PRAIRIE,0);S(BATTLEFIELD_FORGE,3,E_UN,0,1);S(EVOLVING_WILDS,0);S(TERRAMORPHIC_EXPANSE,0);S(VIBRANT_CITYSCAPE,0);S(BA_SING_SE,4,E_BASIC1);S(SECRET_TUNNEL,0);S(URZAS_CAVE,0);S(GRUUL_TURF,6,E_TAP);
 S(ANCIENT_DEN,1);S(GREAT_FURNACE,2);S(DARKSTEEL_CITADEL,0);S(RUSTVALE_BRIDGE,3,E_TAP);S(SLAGWOODS_BRIDGE,6,E_TAP);S(THORNGLINT_BRIDGE,5,E_TAP);S(JUNGLE_SHRINE,7,E_TAP);S(RADIANT_SUMMIT,3,E_BASIC2);LT[RADIANT_SUMMIT]=3;
 S(RUMBLE_ARENA,0);S(SPIRE_OF_INDUSTRY,0);S(CABARETTI_COURTYARD,0);S(KYOSHI_VILLAGE,5,E_TAP);S(OMASHU_CITY,6,E_TAP);S(SUN_BLESSED_PEAK,3,E_TAP);S(BURIED_RUIN,0);S(ROGUES_PASSAGE,0);S(KARNS_BASTION,0);S(THE_MYCOSYNTH_GARDENS,0);
 S(PATH_OF_ANCESTRY,7,E_TAP);S(THRIVING_BLUFF,6,E_TAP);S(THRIVING_GROVE,6,E_TAP);S(THRIVING_HEATH,5,E_TAP);S(TEMPLE_OF_TRIUMPH,3,E_TAP);S(BLOSSOMING_SANDS,5,E_TAP);S(MOSSFIRE_VALLEY,0);S(STONE_QUARRY,3,E_TAP);S(WIND_SCARRED_CRAG,3,E_TAP);S(RAUCOUS_CARNIVAL,3,E_TAP);
 S(GLITTERING_MASSIF,3,E_TAP);LT[GLITTERING_MASSIF]=3;S(SECLUDED_STEPPE,1,E_TAP);S(SURVIVORS_ENCAMPMENT,0);S(ABSTERGO_ENTERTAINMENT,0);S(FACELESS_HAVEN,0);S(WHITE_LOTUS_HIDEOUT,0);S(BROTHERHOOD_HEADQUARTERS,0);S(JASMINE_DRAGON_TEA_SHOP,0);S(BUCOLIC_RANCH,0);S(FIRE_NATION_PALACE,2,E_BASIC1);S(COMMAND_BRIDGE,7,E_TAP);
}
static inline bool is(int id,int t){return (K[id].type&t)!=0;}
// ---- permanents
enum {TAP=1,SICK=2,TOK=4,EB=8,WR=16,COAT=32,T33=64,NORET=128,ATT=256,TTR=512,GRP=1024,EXTRA=2048,INDES=4096,RSV=8192};
struct P{u16 id;u16 fl;i16 ctr;i16 aux;u16 uid;u16 host;u8 at;}; // at: times it attacked this turn; aux of Everflowing Chalice and Astral Cornucopia: their charge counters
struct Oc{i8 p,t;u8 f;i8 r;}; enum {OFLY=1,OTOK=2,OTAP=4,OSICK=8,OCMD=16,OENG=32,OTRM=64,OSTX=128};
struct Opp{int life;i8 n;Oc c[40];i8 ne;u8 e[4];i8 cmdWait;bool cmdIn;i8 cool;bool dead;i8 prof;u8 col;i8 slaved;i8 plays;Oc re[4];i8 reN;i8 gyT;i8 lc;i8 sw;i8 burst;i8 cmdT;i16 cd;i16 cu;i8 xc;}; // cd: damage our commander dealt to it, cu: damage its commander dealt to us, xc: cards our removal gave it
// profiles: 0 wide, 1 midrange, 2 control, 3 Krenko, 4 Ghyrson, 5 Niv-Mizzet, 6 Teval. re: Teval's creatures that come back, gyT: no graveyard until this turn; lc: losses counted for the random numbers; sw: small sweeps Ghyrson holds; burst: cards Niv drew; cmdT: first turn of the commander
enum {KRENKO=3,GHYRSON=4,NIV=5,TEVAL=6}; static thread_local int SRC=0; static thread_local bool EXL=false; // the card behind the removal, and whether it exiles
enum {EART=1,EENC=2,EANT=4,ESTX=8,EPING=16};
struct Par{double rem=1,blk=1,thr=1;int pod=1;int cap=15;double noise=0;int nseed=0;double w[24];};
struct State{
 u64 seed;int turn,life,seat;u16 hand[48];int nh;u8 lib[100];int nl;bool bottomed;int shuf;u16 gy[130];int ng;
 u16 ex[60];u8 exT[60];int nex; P p[128];int np;u16 uidc;u8 cnt[NID];int tre,clue,food;u8 fl[8];bool cz;int tax;
 int drops;int tannuk;bool terra,gen,gained,inMain,preC,ourTurn;int xc;int delayed;double want;bool infDone;int unlim;bool prot;double hate;u8 orch;bool noNew;int recur;bool goFlagInf;bool ctrTried;int ragUsed;bool real;int slaveT;int extraEnd;u8 flaskT;int grave7;i8 sun;bool inEnd;bool main2;int spare;double soft;
 Opp o[3];bool won,dead;int winT,deadT;u8 why;u8 how;int resv;
 // stats
 float drainD,combD;int entN;u8 cAtt,cStop,cNoMana;int tophT;int stDraw;int casts;
};
struct Rec{u8 win,dead,why,how,tophT;u8 kills;u16 ent;float drain,comb;u8 draws;u8 pad[3];};
struct Ctx{const u16*deck;Par par;double nz[NID];}; static thread_local Ctx G; static bool VERB=false;
#define LOG(...) do{if(VERB&&s.real)printf(__VA_ARGS__);}while(0)
static inline u64 mix(u64 x){x+=0x9e3779b97f4a7c15ULL;x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;x=(x^(x>>27))*0x94d049bb133111ebULL;return x^(x>>31);}
static inline u64 H4(u64 s,u64 a,u64 b,u64 c){return mix(mix(mix(mix(s)^a)^(b*0x100000001b3ULL))^(c*0xc2b2ae3d27d4eb4fULL));}
static inline double U(const State&s,int a,int b=0,int c=0){return (H4(s.seed,a,b,c)>>11)*(1.0/9007199254740992.0);}
static inline int popc(unsigned x){return (int)__popcnt(x);}
#ifdef __SANITIZE_ADDRESS__
static void CHK(const State&s,const char*w){bool b=s.nh<0||s.nh>47||s.nl<0||s.nl>99||s.ng<0||s.ng>129||s.nex<0||s.nex>59||s.np<0||s.np>126;for(int i=0;i<s.nh&&!b;i++)b=s.hand[i]>=NID;for(int i=0;i<s.nl&&!b;i++)b=s.lib[i]>=99;if(b){printf("BAD STATE at %s nh %d nl %d ng %d nex %d np %d turn %d\n",w,s.nh,s.nl,s.ng,s.nex,s.np,s.turn);fflush(stdout);abort();}}
#else
#define CHK(s,w) ((void)0)
#endif
#define HAS(id) (s.cnt[id]>0)
static inline int dbl(const State&s){return 1+s.cnt[ANNIE_JOINS_UP];}
static inline int lwT(const State&s){if(!s.cnt[LWAXANA])return -1;for(int i=0;i<s.np;i++)if(s.p[i].id==LWAXANA&&(s.p[i].fl&TAP)&&s.p[i].host)for(int k=0;k<s.np;k++)if(s.p[k].uid==s.p[i].host)return k;return -1;}
static inline int lwx(const State&s,int id){int k=lwT(s);return k>=0&&s.p[k].id==id;} // Lwaxana Troi, tapped, doubles the triggers of the creature she chose
static inline bool indes(int id){return id==NUTRIENT_BLOCK||id==DARKSTEEL_CITADEL||id==RUSTVALE_BRIDGE||id==SLAGWOODS_BRIDGE||id==THORNGLINT_BRIDGE;}
static inline bool isArt(const P&p){return is(p.id,ART)||(p.fl&COAT);}
static inline bool isCr(const P&p){return (is(p.id,CR)&&!(p.id==SPRINGHEART_NANTUKO&&p.host))||(p.fl&(EB|WR|T33|NORET));}
static inline bool isLand(const State&s,const P&p){if(is(p.id,LAND))return true;if(p.fl&TOK)return false;return (HAS(TOPH)&&isArt(p))||(HAS(ASHAYA_SOUL_OF_THE_WILD)&&isCr(p));}
static inline bool hasHaste(const State&s,const P&p){return (p.fl&(EB|WR|T33|NORET))||(K[p.id].kw&HASTE)||(s.cnt[ALIBOU_ANCIENT_WITNESS]&&isArt(p)&&p.id!=ALIBOU_ANCIENT_WITNESS);}
static int nLands(const State&s){int n=0;for(int i=0;i<s.np;i++)n+=isLand(s,s.p[i])*(s.p[i].fl&GRP?s.p[i].aux:1);return n;}
static int realLands(const State&s){int n=0;for(int i=0;i<s.np;i++)n+=is(s.p[i].id,LAND);return n;}
static int idxU(const State&s,int uid){for(int i=0;i<s.np;i++)if(s.p[i].uid==uid)return i;return -1;}
static int idxOf(const State&s,int id){if(!s.cnt[id])return -1;for(int i=0;i<s.np;i++)if(s.p[i].id==id)return i;return -1;}
static bool inHand(const State&s,int id){for(int i=0;i<s.nh;i++)if(s.hand[i]==id)return true;return false;}
static int libFind(const State&s,int id){for(int i=s.nl-1;i>=0;i--)if(G.deck[s.lib[i]]==id)return i;return -1;}
static void libRm(State&s,int i){for(int k=i;k+1<s.nl;k++)s.lib[k]=s.lib[k+1];s.nl--;}
static void gyRm(State&s,int i){for(int k=i;k+1<s.ng;k++)s.gy[k]=s.gy[k+1];s.ng--;}
static void handRm(State&s,int i){for(int k=i;k+1<s.nh;k++)s.hand[k]=s.hand[k+1];s.nh--;}
static bool handDrop(State&s,int id){for(int i=0;i<s.nh;i++)if(s.hand[i]==id){handRm(s,i);return true;}return false;}
static void toHand(State&s,int id){if(s.nh<47)s.hand[s.nh++]=(u16)id;}
static void toGy(State&s,int id){if(s.ng<129&&!is(id,TKN))s.gy[s.ng++]=(u16)id;}
static void shuffleLib(State&s){ // the library is already in random order; only needed when the bottom is known
 if(!s.bottomed)return;s.bottomed=false;s.shuf++;u64 k[100];int ix[100];for(int i=0;i<s.nl;i++){k[i]=H4(s.seed,1000+s.shuf,s.lib[i],7);ix[i]=i;}std::sort(ix,ix+s.nl,[&](int a,int b){return k[a]<k[b];});u8 t[100];for(int i=0;i<s.nl;i++)t[i]=s.lib[ix[i]];memcpy(s.lib,t,s.nl);}
static void draw(State&s,int n){for(int i=0;i<n&&s.nl>0;i++){int id=G.deck[s.lib[--s.nl]];toHand(s,id);s.stDraw++;LOG("      draw %s\n",K[id].name);}}
static double pw(const State&s,const P&p){ // power
 int b=(p.fl&(WR|T33))?3:(p.fl&(EB|NORET))?0:K[p.id].p; if(!(p.fl&(EB|WR|T33|NORET))){ if(p.id==ASHAYA_SOUL_OF_THE_WILD)b=nLands(s); else if(p.id==TOPH_THE_BLIND_BANDIT){b=0;for(int i=0;i<s.np;i++)if(isLand(s,s.p[i]))b+=s.p[i].ctr;} else if(p.id==STORM_KILN_ARTIST){for(int i=0;i<s.np;i++)b+=isArt(s.p[i]);b+=s.tre+s.clue+s.food;} else if(p.id==SUKI_KYOSHI_WARRIOR){for(int i=0;i<s.np;i++)b+=isCr(s.p[i]);} }
 b+=p.ctr; if(p.id==HANGARBACK_WALKER&&(p.fl&EB))b+=0; if(HAS(BLOSSOMING_TORTOISE)&&isLand(s,p))b+=s.cnt[BLOSSOMING_TORTOISE];b+=s.sun;if(HAS(ESCARPMENT_FORTRESS)&&p.id!=ESCARPMENT_FORTRESS)b+=s.cnt[ESCARPMENT_FORTRESS];
 for(int i=0;i<s.np;i++)if(s.p[i].host==p.uid)switch(s.p[i].id){case SPRINGHEART_NANTUKO:case HOOKBLADE:case HIDDEN_FOOTBLADE:b++;break;case CHAMPIONS_HELM:b+=2;break;case METEOR_SWORD:b+=3;break;}
 return b;}
static double tg(const State&s,const P&p){int b=(p.fl&(WR|T33))?3:(p.fl&(EB|NORET))?0:K[p.id].t;if(p.id==ASHAYA_SOUL_OF_THE_WILD&&!(p.fl&(EB|T33)))b=nLands(s);b+=p.ctr;if(HAS(BLOSSOMING_TORTOISE)&&isLand(s,p))b+=s.cnt[BLOSSOMING_TORTOISE];b+=s.sun;
 for(int i=0;i<s.np;i++)if(s.p[i].host==p.uid)switch(s.p[i].id){case SPRINGHEART_NANTUKO:b++;break;case CHAMPIONS_HELM:b+=2;break;case METEOR_SWORD:b+=3;break;} return b;}
static int kwOf(const State&s,const P&p){int k=(p.fl&(EB|T33|NORET))&&!is(p.id,CR)?0:K[p.id].kw;if(p.id==SECRET_TUNNEL&&(p.fl&(EB|WR|T33|NORET)))k|=UNB;if(p.fl&EXTRA)k|=UNB;if(p.id==RUMBLE_ARENA)k|=VIG;if(p.fl&WR)k|=VIG;if(p.fl&TTR)k|=TRM;if(p.fl&T33&&(HAS(EMBODIMENT_OF_INSIGHT)))k|=VIG;
 if(isLand(s,p)&&isCr(p)){if(HAS(EMBODIMENT_OF_FURY))k|=TRM;if(HAS(EMBODIMENT_OF_INSIGHT))k|=VIG;} if(p.ctr>0&&HAS(BADGERMOLE))k|=TRM;if(HAS(GARRUKS_UPRISING)||s.sun)k|=TRM;if(HAS(AANG_AIR_NOMAD)&&p.id!=AANG_AIR_NOMAD)k|=VIG;
 for(int i=0;i<s.np;i++)if(s.p[i].host==p.uid)switch(s.p[i].id){case HOOKBLADE:case MECHANICAL_GLIDER:k|=FLY;break;case SWIFTFOOT_BOOTS:case HIDDEN_FOOTBLADE:k|=HASTE;break;case HAUNTED_CLOAK:k|=HASTE|TRM|VIG;break;} return k;}
// ---- mana
struct Un{u8 mask;i8 pri;i16 idx;u8 pain;}; struct Units{int n;Un u[180];int c[8];int tot;int filt;};
static bool isFetch(int id){return id==EVOLVING_WILDS||id==TERRAMORPHIC_EXPANSE||id==VIBRANT_CITYSCAPE;}
static int tapUse(int id){switch(id){case EVOLVING_WILDS:case TERRAMORPHIC_EXPANSE:case VIBRANT_CITYSCAPE:case WAYFARERS_BAUBLE:case MISHRAS_BAUBLE:case HEAPED_HARVEST:case SOUL_GUIDE_LANTERN:case CHROMATIC_STAR:case NUTRIENT_BLOCK:case BRAINSTONE:case THE_STASIS_COFFIN:case MINDSLAVER:case LIQUIMETAL_COATING:case STRIONIC_RESONATOR:case LITHOFORM_ENGINE:case TOME_OF_LEGENDS:case HAYSTACK:case BOOMPILE:case SPARRING_DUMMY:case LUX_CANNON:return 7;case BA_SING_SE:case URZAS_CAVE:return 5;case SECRET_TUNNEL:return 4;case ZURAN_ORB:case ELSEWHERE_FLASK:case ICHOR_WELLSPRING:case MYCOSYNTH_WELLSPRING:return 1;}return 0;}
static void build(const State&s,Units&U,bool chord=false){
 U.n=0;U.tot=0;U.filt=0;memset(U.c,0,sizeof U.c);auto add=[&](int mask,int pri,int idx,int pain=0){if(U.n<178){U.u[U.n++]={(u8)mask,(i8)pri,(i16)idx,(u8)pain};U.c[mask]++;U.tot++;}};
 for(int m=0;m<8;m++)for(int k=0;k<s.fl[m];k++)add(m,-5,-1);
 bool guide=HAS(GREAT_DIVIDE_GUIDE),gr=guide||HAS(CHROMATIC_LANTERN)||HAS(WRENN_AND_REALMBREAKER),ash=HAS(ASHAYA_SOUL_OF_THE_WILD),rel=HAS(RELIC_OF_LEGENDS),cit=HAS(CITANUL_HIEROPHANTS),hb=HAS(HEARTBEAT_OF_SPRING); int late[180],nl=0;int ag=-1;if(HAS(ABUNDANT_GROWTH))for(int i=0;i<s.np;i++)if(s.p[i].id==ABUNDANT_GROWTH&&s.p[i].host)ag=s.p[i].host;
 for(int i=0;i<s.np;i++){const P&p=s.p[i]; int id=p.id; if(p.fl&(TAP|RSV))continue; bool cr=isCr(p); bool sick=cr&&(p.fl&SICK)&&!hasHaste(s,p); int crp=cr?(8):0; if(p.fl&EB)crp=p.ctr>=3?7:5;
  if(chord&&cr&&!(p.fl&TAP)){ if(sick||!isLand(s,p)&&!is(id,ALLY)){int col=0; for(int m:{1,2,4})if(K[id].c.pm[m])col|=m; add(col,3,i);continue;} }
  if(sick){if(rel&&is(id,LEG)&&is(id,CR))add(7,4,i);continue;} bool ld=isLand(s,p); int g=(p.fl&GRP)?p.aux:1;
  if(s.flaskT&&ld){for(int q=0;q<g;q++){add(s.flaskT,1+crp,i);if(hb)add(s.flaskT,1+crp,i);}continue;} // Elsewhere Flask: every land has only the chosen basic type
  if(is(id,LAND)){ int m=L[id].mask,pr=tapUse(id); if(id==GRUUL_TURF){add(2,3+crp,i);add(4,3+crp,i);if(hb)add(6,3,i);continue;} if(id==EXOTIC_ORCHARD)m=s.orch; if(id==SPIRE_OF_INDUSTRY){bool a=s.tre+s.clue+s.food>0;for(int q=0;q<s.np&&!a;q++)a=isArt(s.p[q]);if(a)m=7;}
   if(gr||p.uid==ag)m=7; else { if(isFetch(id)||id==CABARETTI_COURTYARD)continue; if(id==RUGGED_PRAIRIE||id==MOSSFIRE_VALLEY){late[nl++]=i;continue;} if(id==RUMBLE_ARENA||id==ABSTERGO_ENTERTAINMENT||id==WHITE_LOTUS_HIDEOUT||id==THE_MYCOSYNTH_GARDENS)U.filt++; if(ash&&is(id,CR))m|=4; }
   int pri=(m==0?0:popc(m)==1?1:popc(m)==2?2:4)+pr+crp; for(int q=0;q<g;q++){add(m,pri,i,L[id].pain&&!gr);if(hb)add(m,pri,i);} continue; }
  int base=-1,am=1,pain=0,pr=0; switch(id){ case SOL_RING:base=0;am=2;break;case ARCANE_SIGNET:case CHROMATIC_LANTERN:case COMMANDERS_SPHERE:case BENDERS_WATERSKIN:case RELIC_OF_LEGENDS:case SOLAR_ARRAY:base=7;pr=3;break;case TALISMAN_OF_IMPULSE:base=6;pain=1;pr=2;break;case TALISMAN_OF_CONVICTION:base=3;pain=1;pr=2;break;
   case MIND_STONE:case PRISTINE_TALISMAN:base=0;break;case BOROS_LOCKET:base=3;pr=2;break;case FELLWAR_STONE:base=s.orch;pr=2;break;case EVERFLOWING_CHALICE:base=0;am=p.aux;break;case ASTRAL_CORNUCOPIA:base=7;am=p.aux;pr=2;break;case EMPOWERED_AUTOGENERATOR:base=7;am=p.aux+1;break;case SELESNYA_SIGNET:if(!gr||!ld){late[nl++]=i;continue;}break;
   case PENTAD_PRISM:base=7;am=p.aux;pr=8;break;
   case RAUCOUS_AUDIENCE:{base=4;am=1;for(int q=0;q<s.np;q++)if(isCr(s.p[q])&&pw(s,s.p[q])>=4){am=2;break;}break;} case CRYSTALLINE_CRAWLER:base=7;am=1+p.ctr;break; case BARRELS_OF_BLASTING_JELLY:U.filt++;break; }
  if((p.fl&(EB))&&is(id,CR))base=base<0?-1:base;
  if(base<0||am==0||(am==1&&base!=7)){ if((ld&&gr)||(guide&&is(id,ALLY))){base=7;am=1;pain=0;pr=4+tapUse(id);} else if(base<0&&((ash&&ld&&cr)||(cit&&cr))){base=4;am=1;pr=2;} else if(base<0&&rel&&cr&&is(id,LEG)&&!(p.fl&TOK)){base=7;am=1;pr=4;} }
  else if(cit&&cr&&base<0){base=4;am=1;}
  if(base<0||am<=0)continue; if(cr)pr+=crp?crp:0; for(int q=0;q<am;q++)add(base,pr,i,pain);if(hb&&ld&&!(id==PENTAD_PRISM&&p.aux>0))add(base,pr,i); }
 for(int q=0;q<nl;q++){int i=late[q],id=s.p[i].id; int m=id==RUGGED_PRAIRIE?3:id==MOSSFIRE_VALLEY?6:5; bool ok=id==RUGGED_PRAIRIE?(U.c[1]+U.c[2]+U.c[3]+U.c[5]+U.c[6]+U.c[7]>0):U.tot>0; if(ok){int b=-1,bs=99;for(int z=0;z<U.n;z++){int k=U.u[z].mask;if(U.u[z].idx==i||(k&m)==m||(id==RUGGED_PRAIRIE&&!(k&3)))continue;int sc=popc(k);if(sc<bs){bs=sc;b=z;}}if(b>=0){U.c[U.u[b].mask]--;U.u[b].mask|=(u8)m;U.c[U.u[b].mask]++;}add(m,2,i);} else if(id==RUGGED_PRAIRIE)add(0,0,i); }
 for(int k=0;k<s.tre;k++)add(7,14,-2);
}
static inline bool hall(const int*c,int tot,const u8*pm,int g){int pips=0;for(int S=1;S<8;S++){int need=0,av=0;for(int m=1;m<8;m++){if((m&S)==m)need+=pm[m];if(m&S)av+=c[m];}if(need>av)return false;pips+=pm[S];}return pips+g<=tot;}
static bool can(const Units&U,const Cost&c,int extra=0){int g=std::max(0,c.g+extra);if(hall(U.c,U.tot,c.pm,g))return true; if(U.filt&&c.pips()){int d[8];memcpy(d,U.c,sizeof d);if(d[0]>0&&U.tot>c.pips()+g){d[0]--;d[7]++;return hall(d,U.tot,c.pm,g+1);}} return false;}
static bool pay(State&s,const Cost&c0,int extra=0,bool chord=false){
 Cost c=c0;c.g=std::max(0,c.g+extra);if(c.tot()==0)return true;Units U;build(s,U,chord);bool filt=false;if(!hall(U.c,U.tot,c.pm,c.g)){if(!can(U,c))return false;filt=true;for(int i=0;i<U.n;i++)if(U.u[i].mask==0){U.u[i].mask=7;U.c[0]--;U.c[7]++;break;}c.g++;}
 bool used[180];memset(used,0,U.n);int cc[8];memcpy(cc,U.c,sizeof cc);int tot=U.tot; Cost r=c;
 int ord[7]={1,2,4,3,5,6,7}; // single colours first, scarcest first
 std::sort(ord,ord+3,[&](int a,int b){int x=0,y=0;for(int m=1;m<8;m++){if(m&a)x+=cc[m];if(m&b)y+=cc[m];}return x<y;});
 for(int q=0;q<7;q++){int m=ord[q];while(r.pm[m]){int b=-1,bk=1<<30;for(int i=0;i<U.n;i++){if(used[i]||!(U.u[i].mask&m))continue;int k=U.u[i].pri*10+popc(U.u[i].mask)*6;if(k>=bk)continue;cc[U.u[i].mask]--;r.pm[m]--;bool ok=hall(cc,tot-1,r.pm,r.g);cc[U.u[i].mask]++;r.pm[m]++;if(ok){bk=k;b=i;}}
   if(b<0)return false;used[b]=true;cc[U.u[b].mask]--;tot--;r.pm[m]--;if(U.u[b].pain)s.life--;}}
 for(;r.g>0;r.g--){int b=-1,bk=1<<30;for(int i=0;i<U.n;i++){if(used[i])continue;int k=U.u[i].pri*10+popc(U.u[i].mask)*2;if(k<bk){bk=k;b=i;}}if(b<0)return false;used[b]=true;}
 bool tapd[128]={0};
 for(int i=0;i<U.n;i++)if(used[i]){int x=U.u[i].idx;if(x==-2)s.tre--;else if(x>=0)tapd[x]=true;}
 u8 nf[8]={0};for(int i=0;i<U.n;i++)if(!used[i]){int x=U.u[i].idx;if(x==-1||(x>=0&&tapd[x]&&!(s.p[x].fl&GRP)&&s.p[x].id!=CRYSTALLINE_CRAWLER&&!(s.p[x].id==PENTAD_PRISM&&s.p[x].aux>0)))nf[U.u[i].mask]++;}
 memcpy(s.fl,nf,8);
 for(int i=0;i<s.np;i++)if(tapd[i]){ if(s.p[i].fl&GRP){int k=0;for(int q=0;q<U.n;q++)k+=used[q]&&U.u[q].idx==i;s.p[i].aux-=k;if(s.p[i].aux<=0)s.p[i].fl|=TAP;} else s.p[i].fl|=TAP; if(s.p[i].id==EMPOWERED_AUTOGENERATOR)s.p[i].aux++; if(s.p[i].id==CRYSTALLINE_CRAWLER||(s.p[i].id==PENTAD_PRISM&&s.p[i].aux>0)){int k=0;for(int q=0;q<U.n;q++)k+=used[q]&&U.u[q].idx==i;if(s.p[i].id==PENTAD_PRISM){s.p[i].aux-=k;s.p[i].fl&=~TAP;}else s.p[i].ctr-=std::max(0,k-1);} }
 return true;}
