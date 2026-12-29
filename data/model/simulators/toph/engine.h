#pragma once
#include "core.h"
// Rules events: entering, leaving, landfall, counters, earthbend, fetching, damage.
static int arrive(State&s,int id,int fl,int ctr=0,bool cast=false);
static thread_local bool NOSHOOT=false; // our triggers may not take opponents' creatures now (their combat holds indices)
static void leave(State&s,int i,int how); // 0 destroyed/died, 1 exiled, 2 bounced, 3 sacrificed
static void counters(State&s,int i,int n);
static void landfall(State&s,int idx);
static int alive(const State&s){return !s.o[0].dead+!s.o[1].dead+!s.o[2].dead;}
static void win(State&s,int how){if(!s.won&&!s.dead){s.won=true;s.winT=s.turn;s.how=(u8)how;LOG("   *** WE WIN (route %d)\n",how);}}
static void oppDies(State&s,int o,bool byMe){Opp&p=s.o[o];if(p.dead)return;p.dead=true;p.n=0;p.ne=0;LOG("   *** opponent %d dead (%s)\n",o,byMe?"us":"others");if(!alive(s))win(s,s.drainD>=s.combD?1:2);}
static void hit(State&s,int o,double n,bool comb){Opp&p=s.o[o];if(p.dead||n<=0)return;p.life-=(int)n;if(comb)s.combD+=(float)n;else s.drainD+=(float)n;if(p.life<=0)oppDies(s,o,true);}
static void drainAll(State&s,int n){for(int j=0;j<3;j++)hit(s,j,n,false);}
static int aimPlayer(const State&s){int b=-1;for(int j=0;j<3;j++)if(!s.o[j].dead&&(b<0||s.o[j].life<s.o[b].life))b=j;return b;}
static void gainLife(State&s,int n){s.life+=n;s.gained=true;}
static void artTok(State&s,int n){for(int k=0;k<n;k++)if(HAS(RECKLESS_FIREWEAVER))drainAll(s,s.cnt[RECKLESS_FIREWEAVER]);}
static void treasure(State&s,int n){s.tre=std::min(60,s.tre+n);artTok(s,n);}
static void clueTok(State&s,int n){s.clue=std::min(60,s.clue+n);artTok(s,n);}
static void foodTok(State&s,int n){s.food+=n;artTok(s,n);}
static u8 colourSrc(const State&s,int*cnt=nullptr){int c[3]={0,0,0};bool gr=HAS(GREAT_DIVIDE_GUIDE)||HAS(CHROMATIC_LANTERN);for(int i=0;i<s.np;i++){int id=s.p[i].id,m=is(id,LAND)?(id==EXOTIC_ORCHARD?s.orch:id==RUGGED_PRAIRIE?3:L[id].mask):id==ARCANE_SIGNET||id==CHROMATIC_LANTERN||id==RELIC_OF_LEGENDS?7:id==TALISMAN_OF_IMPULSE?6:id==TALISMAN_OF_CONVICTION||id==BOROS_LOCKET?3:0;if(gr&&is(id,LAND))m=7;for(int k=0;k<3;k++)c[k]+=m>>k&1;} if(cnt)memcpy(cnt,c,sizeof c);return (u8)((c[0]>0)|(c[1]>0)<<1|(c[2]>0)<<2);}
static int basicWanted(const State&s,int only=7){ static const int B[3]={PLAINS,MOUNTAIN,FOREST};int c[3];colourSrc(s,c);int left[3];for(int k=0;k<3;k++)left[k]=(only>>k&1)&&libFind(s,B[k])>=0;double need[3]={1.0,1.0,2.0};int b=-1;double bv=-1e9;for(int k=0;k<3;k++)if(left[k]){double v=need[k]/(c[k]+.35);if(v>bv){bv=v;b=k;}}return b<0?0:B[b];}
static int landEntersTapped(const State&s,int id,bool fromHand){switch(L[id].ent){case E_TAP:return 1;case E_CHECK:for(int i=0;i<s.np;i++)if(LT[s.p[i].id]&L[id].chk)return 0;return 1;case E_SNARL:for(int i=0;i<s.nh;i++)if(LT[s.hand[i]]&L[id].chk)return 0;return 1;
  case E_BASIC1:case E_BASIC2:{int n=0;for(int i=0;i<s.np;i++)n+=is(s.p[i].id,BASIC);return n<(L[id].ent==E_BASIC1?1:2);}}return 0;}
static bool fetchBasic(State&s,bool tapped,int only=7){int b=basicWanted(s,only);if(!b)return false;libRm(s,libFind(s,b));shuffleLib(s);LOG("      fetch %s\n",K[b].name);arrive(s,b,tapped?TAP:0);return true;}
static bool basicToHand(State&s,int only=7){int b=basicWanted(s,only);if(!b)return false;libRm(s,libFind(s,b));shuffleLib(s);toHand(s,b);return true;}
// ---- what an effect may do for the table: opponents' permanents
static int stax(const State&s){int n=0;for(int j=0;j<3;j++)if(!s.o[j].dead){for(int i=0;i<s.o[j].ne;i++)n+=(s.o[j].e[i]&ESTX)!=0;for(int i=0;i<s.o[j].n;i++)n+=(s.o[j].c[i].f&OSTX)!=0;}return std::min(n,2);}
static double engStr(const Opp&p){double e=0;for(int i=0;i<p.ne;i++)e+=(p.e[i]&ESTX)?0:1;for(int i=0;i<p.n;i++){if(p.c[i].f&OENG)e+=1;if(p.c[i].f&OCMD)e+=1.5;}return e;}
static int anthem(const Opp&p){int a=0;for(int i=0;i<p.ne;i++)a+=(p.e[i]&EANT)!=0;if(p.prof==KRENKO){int l=0;for(int i=0;i<p.n;i++)l+=(p.c[i].f&OENG)&&!(p.c[i].f&OCMD);return std::min(1,a)+std::min(3,l);}return a;}
static double tv(const State&s,int o,const Oc&c){const Opp&p=s.o[o];double v=.55*c.p+.12*c.t+((c.f&OFLY)?.8:0)+((c.f&OTRM)?.4:0);if(c.f&OTOK)v=.5+.25*anthem(p);if(c.f&OENG)v+=4.5;if(c.f&OCMD){v+=p.prof==KRENKO||p.prof==GHYRSON?6.7:4.2;if(p.prof==KRENKO)v+=G.par.w[18]*std::min(20,(int)p.n)*(.5+.25*anthem(p));else if(p.prof==GHYRSON){int g=0;for(int i=0;i<p.n;i++)g+=(p.c[i].f&OENG)!=0;v+=G.par.w[18]*std::min(4,g)*1.4;}} // Krenko: the Goblins of his next activation; Ghyrson: the pings he multiplies
 if(c.f&OSTX)v+=7;return v*G.par.w[4];}
static double ev_(const State&s,int o,int e){return ((s.o[o].e[e]&ESTX)?7.5:(s.o[o].e[e]&EANT)?4.2+.35*s.o[o].n:4.6)*G.par.w[4];}
static void oppLose(State&s,int o,int i){Opp&p=s.o[o];if(p.prof==TEVAL&&!(p.c[i].f&(OTOK|OCMD))&&!EXL&&p.gyT<s.turn){p.lc++;if(p.reN<4&&U(s,400+p.lc%40,s.turn,o)<.5)p.re[p.reN++]=p.c[i];}if(p.c[i].f&OCMD){p.cmdIn=false;p.cmdWait=2;}for(int k=i;k+1<p.n;k++)p.c[k]=p.c[k+1];p.n--;}
static void oppLoseE(State&s,int o,int i){Opp&p=s.o[o];for(int k=i;k+1<p.ne;k++)p.e[k]=p.e[k+1];p.ne--;}
enum {tC=1,tA=2,tE=4};
struct Tgt{int o=-1,i=-1;bool eng=false;double v=0;int src=0;};
static bool multi(int id){int m=0;for(int k=1;k<8;k++)if(K[id].c.pm[k])m|=k;return id&&((m&(m-1))!=0);}
static bool exiles(int id){return id==SWORDS_TO_PLOWSHARES||id==PATH_TO_EXILE||id==AANGS_ICEBERG||id==EARTH_KINGDOM_JAILER||id==TRAPPED_IN_THE_SCREEN||id==DISPATCH||id==METEOR_SWORD&&0;}
// Ghyrson has ward {2}; Niv-Mizzet has hexproof from multicolored
static bool reach(const State&s,int o,const Oc&c){if(!(c.f&OCMD))return true;int pr=s.o[o].prof;if(pr==NIV)return !multi(SRC);if(pr==GHYRSON){Units U;build(s,U);return U.tot>=2+(SRC&&is(SRC,INS|SOR)?K[SRC].mv:0);}return true;}
static Tgt bestTarget(const State&s,int types,int maxT=99,int minP=-99,bool pge=false,bool noTok=false){Tgt b;for(int o=0;o<3;o++){const Opp&p=s.o[o];if(p.dead)continue;if(types&tC)for(int i=0;i<p.n;i++){const Oc&c=p.c[i];int an=(c.f&OTOK)?anthem(p):0;if(c.t+an>maxT||c.p<minP||(pge&&c.p<c.t)||(noTok&&(c.f&OTOK)))continue;double v=tv(s,o,c);if(v>b.v&&reach(s,o,c)){b.o=o;b.i=i;b.eng=false;b.v=v;b.src=SRC;}}
  for(int e=0;e<p.ne;e++){if(!(((p.e[e]&EART)&&(types&tA))||((p.e[e]&EENC)&&(types&tE))))continue;double v=ev_(s,o,e);if(v>b.v){b.o=o;b.i=e;b.eng=true;b.v=v;}}}return b;}
static bool wardPay(State&s,int o,int i){if(s.o[o].prof!=GHYRSON||!(s.o[o].c[i].f&OCMD))return true;Units U;build(s,U);Cost c=pc("2");if(can(U,c)&&pay(s,c))return true;LOG("      ward 2 stops it\n");return false;}
static bool kill(State&s,const Tgt&t){if(t.o<0)return false;if(!t.eng&&!wardPay(s,t.o,t.i))return false;LOG("      removes %s of opp %d (value %.1f)\n",t.eng?"an engine":"a creature",t.o,t.v);if(t.eng)oppLoseE(s,t.o,t.i);else{EXL=exiles(t.src);oppLose(s,t.o,t.i);EXL=false;}return true;}
static int tgtPow(const State&s,const Tgt&t){return t.o<0||t.eng?0:s.o[t.o].c[t.i].p+((s.o[t.o].c[t.i].f&OTOK)?anthem(s.o[t.o]):0);}
static void giveBody(State&s,int o,int p,int t){Opp&q=s.o[o];if(!q.dead&&q.n<20)q.c[q.n++]={(i8)p,(i8)t,(u8)(OSICK|(p<=1?OTOK:0)),0};}
// what our removal gives its victim: life (Swords), a card for later (the Clue of Fateful Absence; half a card for the land of Path), the top card of the library (Chaos Warp: 35 % land, 33 % creature, 17 % engine, 15 % nothing), a body
static void drawback(State&s,int id,int o,int pow_){Opp&q=s.o[o];if(q.dead)return;switch(id){case SWORDS_TO_PLOWSHARES:q.life+=pow_;break;case FATEFUL_ABSENCE:q.xc++;break;case PATH_TO_EXILE:if(U(s,1211,s.turn,s.casts)<.5)q.xc++;break;
 case CHAOS_WARP:{double u=U(s,1210,s.turn,s.casts);if(u<.33){int z=std::min(5,2+s.turn/3);giveBody(s,o,z,z);}else if(u<.50&&q.ne<3)q.e[q.ne++]=u<.415?EART:EENC;break;}
 case BEAST_WITHIN:giveBody(s,o,3,3);break;case STROKE_OF_MIDNIGHT:giveBody(s,o,1,1);break;}}
// ---- our permanents
static int addP(State&s,int id,int fl,int ctr){if(s.np>=126)return -1;P x{};x.id=(u16)id;x.fl=(u16)(fl|SICK);x.ctr=(i16)ctr;x.uid=++s.uidc;s.p[s.np]=x;s.cnt[id]++;return s.np++;}
static void proliferate(State&s){for(int i=0;i<s.np;i++){P&p=s.p[i];if(p.ctr>0&&isCr(p))counters(s,i,1);if(p.aux>0&&(p.id==PENTAD_PRISM||p.id==EVERFLOWING_CHALICE||p.id==ASTRAL_CORNUCOPIA||p.id==EARTHBENDER_ASCENSION||p.id==STOCKING_THE_PANTRY||p.id==WRENN_AND_REALMBREAKER||p.id==TOME_OF_LEGENDS))p.aux++;}}
static int terraUp(const State&s){if(!s.ourTurn||s.inEnd)return 0;int S_=s.cnt[HARDENED_SCALES],b=HAS(TOPH)?2+S_:0;if(HAS(SEISMIC_TUTELAGE)&&s.inMain&&!s.main2)for(int k=0;k<s.np;k++)if(s.p[k].id==SEISMIC_TUTELAGE&&s.p[k].host)for(int i=0;i<s.np;i++){const P&p=s.p[i];if(p.uid==s.p[k].host&&isCr(p)&&!(p.fl&TAP)&&(!(p.fl&SICK)||hasHaste(s,p))&&!(kwOf(s,p)&DEFN))b=std::max(b,p.ctr+S_);}return b;}
static void counters(State&s,int i,int n){ if(i<0||i>=s.np||n<=0)return; if(isCr(s.p[i]))n+=s.cnt[HARDENED_SCALES]; s.p[i].ctr+=(i16)n; if(!isCr(s.p[i]))return;
 if(HAS(TERRASYMBIOSIS)&&!s.terra&&n>=terraUp(s)){s.terra=true;LOG("      Terrasymbiosis draws %d\n",n);draw(s,n);} for(int k=0;k<s.np;k++)if(s.p[k].id==STOCKING_THE_PANTRY)s.p[k].aux++; if(HAS(EARTH_KINGDOM_GENERAL)&&!s.gen){s.gen=true;gainLife(s,n);} }
static void ebend(State&s,int i,int n){if(i<0)return;P&p=s.p[i];if(is(p.id,CR)&&!is(p.id,TKN)&&!(p.fl&EB)){}p.fl|=EB;LOG("      earthbend %d on %s\n",n,K[p.id].name);counters(s,i,n);}
static int bestAttacker(const State&s,bool needEvasion=false){int b=-1;double v=-1;for(int i=0;i<s.np;i++){const P&p=s.p[i];if(!isCr(p)||(p.fl&TAP))continue;if((p.fl&SICK)&&!hasHaste(s,p))continue;int k=kwOf(s,p);if(k&DEFN)continue;double x=pw(s,p)+((k&UNB)?6:(k&(TRM|FLY))?3:0)+p.ctr*.5;if(x>v){v=x;b=i;}}return b;}
static void infinite(State&s,bool lf,bool tokArt,bool art,bool bomb,int crit);
static bool untappedLandSource(const State&s,int id){if(!is(id,LAND)||isFetch(id))return false;if(L[id].mask==0&&id!=EXOTIC_ORCHARD&&!HAS(GREAT_DIVIDE_GUIDE))return id==SECRET_TUNNEL||id==URZAS_CAVE||id==DARKSTEEL_CITADEL;return !landEntersTapped(s,id,false);}
static int returnLand(State&s,bool any=true);
static void landfall(State&s,int idx){ s.entN++; int id=idx>=0?s.p[idx].id:0;
 if(s.won||s.dead)return;
 if(HAS(LOTUS_COBRA)&&s.ourTurn&&s.inMain)s.fl[7]=(u8)std::min(100,s.fl[7]+s.cnt[LOTUS_COBRA]);
 if(HAS(DAL_REL)&&s.ourTurn&&s.inMain)s.fl[6]=(u8)std::min(100,s.fl[6]+s.cnt[DAL_REL]*(dbl(s)+lwx(s,DAL_REL)));
 if(HAS(TIRELESS_PROVISIONER))treasure(s,s.cnt[TIRELESS_PROVISIONER]+lwx(s,TIRELESS_PROVISIONER)); if(HAS(TIRELESS_TRACKER))clueTok(s,s.cnt[TIRELESS_TRACKER]+lwx(s,TIRELESS_TRACKER));
 if(HAS(SABOTENDER))drainAll(s,s.cnt[SABOTENDER]+lwx(s,SABOTENDER));
 if(HAS(TANNUK_MEMORIAL_ENSIGN))for(int k=0,kn=dbl(s)+lwx(s,TANNUK_MEMORIAL_ENSIGN);k<kn;k++){drainAll(s,1);if(++s.tannuk==2)draw(s,1);}
 if(HAS(VALAKUT_EXPLORATION)&&s.nl>0&&s.nex<58){int c=G.deck[s.lib[--s.nl]];s.ex[s.nex]=(u16)c;s.exT[s.nex++]=0;LOG("      Valakut exiles %s\n",K[c].name);}
 if(HAS(DRUID_CLASS))gainLife(s,1);
 if(HAS(EARTHBENDER_ASCENSION))for(int i=0;i<s.np;i++)if(s.p[i].id==EARTHBENDER_ASCENSION){if(++s.p[i].aux>=4){int b=bestAttacker(s);if(b<0)for(int k=0;k<s.np;k++)if(isCr(s.p[k])&&(b<0||s.p[k].ctr>s.p[b].ctr))b=k;if(b>=0){s.p[b].fl|=TTR;counters(s,b,1);}}}
 auto tok=[&](int t,int n){for(int k=0;k<n;k++){int g=-1,c=0;for(int i=0;i<s.np;i++)if(s.p[i].id==t)c++;if(c<14)arrive(s,t,TOK);else s.unlim=std::max(s.unlim,0);}};
 if(HAS(RAMPAGING_BALOTHS))tok(T_BEAST,s.cnt[RAMPAGING_BALOTHS]+lwx(s,RAMPAGING_BALOTHS)); if(HAS(OMNATH_LOCUS_OF_RAGE))tok(T_ELEM55,dbl(s)*s.cnt[OMNATH_LOCUS_OF_RAGE]+lwx(s,OMNATH_LOCUS_OF_RAGE)); if(id==FOREST||(HAS(ASHAYA_SOUL_OF_THE_WILD)&&idx>=0&&is(id,CR)&&!(s.p[idx].fl&TOK)))if(HAS(TITANIA_NATURES_FORCE))tok(T_ELEM53,dbl(s));
 if(HAS(MORAUG_FURY_OF_AKOUM)&&s.ourTurn&&s.inMain)s.xc+=dbl(s)*s.cnt[MORAUG_FURY_OF_AKOUM]+lwx(s,MORAUG_FURY_OF_AKOUM);
 if((HAS(EMBODIMENT_OF_FURY)||HAS(EMBODIMENT_OF_INSIGHT))&&s.ourTurn&&s.preC)for(int r=0;r<s.cnt[EMBODIMENT_OF_FURY]+s.cnt[EMBODIMENT_OF_INSIGHT];r++){int b=-1;double v=-1;for(int i=0;i<s.np;i++){P&p=s.p[i];if(!isLand(s,p)||(p.fl&(TAP|T33)))continue;if(is(p.id,CR)&&!(p.fl&EB))continue;double x=(p.fl&EB?5+p.ctr:0)+(p.id==SECRET_TUNNEL?4:0)+(isArt(p)&&!is(p.id,LAND)?1:0)-(is(p.id,BASIC)?0:.5);if(x>v){v=x;b=i;}}if(b>=0)s.p[b].fl|=T33;}
 if(HAS(SPRINGHEART_NANTUKO))for(int i=0;i<s.np;i++){ if(s.p[i].id!=SPRINGHEART_NANTUKO)continue; int h=s.p[i].host?idxU(s,s.p[i].host):-1; bool made=false;
   if(h>=0&&s.ourTurn&&s.inMain){ Cost c=pc("1G"); Units U;build(s,U); int hid=s.p[h].id; bool loop=untappedLandSource(s,hid)&&(HAS(LOTUS_COBRA)||HAS(DAL_REL)||HAS(TIRELESS_PROVISIONER)||HAS(HEARTBEAT_OF_SPRING)); if(loop&&!s.infDone&&can(U,c)&&!s.noNew){int u=s.p[i].host;infinite(s,true,HAS(TIRELESS_PROVISIONER)||HAS(TIRELESS_TRACKER),false,false,u);if(s.won||s.dead)return;i=idxOf(s,SPRINGHEART_NANTUKO);if(i<0)return;h=s.p[i].host?idxU(s,s.p[i].host):-1;if(h<0)break;}
     build(s,U); if(s.np<100&&s.recur<12&&can(U,c)&&U.tot>=2+s.want&&!(is(hid,LEG))){pay(s,c);made=true;s.recur++;LOG("      Nantuko copies %s\n",K[hid].name);int tf=TOK;if(is(hid,LAND)&&landEntersTapped(s,hid,false))tf|=TAP;arrive(s,hid,tf);s.recur--;} }
   if(!made)tok(T_INSECT,1); if(!HAS(SPRINGHEART_NANTUKO))break; }
}
static int cardForMode(State&s,int mode);static void takeLib(State&s,int id){int k=libFind(s,id);if(k>=0){libRm(s,k);shuffleLib(s);}}
static void scry1(State&s){if(s.nl<2)return;int id=G.deck[s.lib[s.nl-1]];int hl=0;for(int i=0;i<s.nh;i++)hl+=is(s.hand[i],LAND);int rl=realLands(s);bool keep=is(id,LAND)?(hl<2&&rl+hl<6):(rl+hl>=3||K[id].mv<=2)&&K[id].mv<=rl+3;if(keep)return;LOG("      scry: %s to the bottom\n",K[id].name);u8 sl=s.lib[--s.nl];memmove(s.lib+1,s.lib,s.nl);s.lib[0]=sl;s.nl++;s.bottomed=true;}
static void returnLandEtb(State&s,bool tapped=true){int b=-1;double v=-1;for(int i=0;i<s.ng;i++){int id=s.gy[i];bool ok=is(id,LAND);if(!ok)continue;double x=isFetch(id)?5:id==GRUUL_TURF?4:popc(L[id].mask)*1.0+1;if(x>v){v=x;b=i;}}if(b>=0){int id=s.gy[b];gyRm(s,b);LOG("      returns %s from the graveyard\n",K[id].name);arrive(s,id,tapped||landEntersTapped(s,id,false)?TAP:0);}}
static void millN(State&s,int n){for(int k=0;k<n&&s.nl>0;k++){int id=G.deck[s.lib[--s.nl]];toGy(s,id);}}
static int ebTarget(State&s,int n,bool endStep);
static double loseVal(const State&s,int i);

static int bounceChoice(const State&s,int self){int b=-1;double v=1e9;for(int i=0;i<s.np;i++){const P&p=s.p[i];if(i==self||!isLand(s,p)||(p.fl&TOK))continue;double x;int id=p.id;if(id==MISHRAS_BAUBLE||id==ZURAN_ORB)x=-2;else if(id==ICHOR_WELLSPRING||id==ELSEWHERE_FLASK)x=-1.5;else if(isArt(p)&&K[id].mv<=1&&!is(id,CR))x=id==SOL_RING?6:-.5;else if(is(id,LAND)){x=(p.fl&TAP)?0:2;if(isFetch(id)&&!(p.fl&TAP))x=3;if(p.fl&EB)x+=p.ctr;x+=popc(L[id].mask)*.1;}else x=5+K[id].mv;if(p.aux>0&&(id==EVERFLOWING_CHALICE||id==ASTRAL_CORNUCOPIA||id==PENTAD_PRISM))x+=3*p.aux;if(x<v){v=x;b=i;}}return b;}
static void tutorTwo(State&s); static void meteor(State&s); static void returnHistoric(State&s);
static void etb(State&s,int idx,bool cast){ int id=s.p[idx].id;SRC=id;int uid=s.p[idx].uid;int D=is(id,LEG)&&is(id,CR)?dbl(s):1; bool ld;
 switch(id){
  case ICHOR_WELLSPRING:case ELSEWHERE_FLASK:draw(s,1);break; case MYCOSYNTH_WELLSPRING:basicToHand(s);break;
  case HEAPED_HARVEST:case SOLEMN_SIMULACRUM:fetchBasic(s,true);break; case WOOD_ELVES:fetchBasic(s,false,4);break;
  case EARTHBENDER_ASCENSION:ebend(s,ebTarget(s,2,false),2);fetchBasic(s,true);break;
  case THE_EARTH_KING:for(int k=0;k<D;k++)arrive(s,T_BEAR,TOK);break;
  case BLOSSOMING_TORTOISE:millN(s,3);returnLandEtb(s);break;
  case TITANIA_PROTECTOR_OF_ARGOTH:for(int k=0;k<D;k++)returnLandEtb(s,false);break;
  case BUMI_UNLEASHED:for(int k=0;k<D;k++)ebend(s,ebTarget(s,4,false),4);break;
  case TOPH_THE_BLIND_BANDIT:for(int k=0;k<D;k++)ebend(s,ebTarget(s,2,false),2);break;
  case BADGERMOLE:case EARTH_KINGDOM_GENERAL:ebend(s,ebTarget(s,2,false),2);break;
  case BUMI_ECLECTIC_EARTHBENDER:for(int k=0;k<D;k++)ebend(s,ebTarget(s,1,false),1);break;
  case BRIGHTGLASS_GEARHULK:tutorTwo(s);break;
  case METEOR_SWORD:kill(s,bestTarget(s,tC|tA|tE));break;
  case ANNIE_JOINS_UP:kill(s,bestTarget(s,tC,5));break;
  case KYOSHI_ISLAND_PLAZA:fetchBasic(s,true);break;
  case WRENN_AND_REALMBREAKER:s.p[idx].aux=4;break; case TOME_OF_LEGENDS:s.p[idx].aux=1;break;
  case GARRUKS_UPRISING:for(int i=0;i<s.np;i++)if(isCr(s.p[i])&&pw(s,s.p[i])>=4){draw(s,1);break;}break;
  case ABUNDANT_GROWTH:draw(s,1);break; case SOUL_GUIDE_LANTERN:for(int o=0;o<3;o++)if(!s.o[o].dead&&s.o[o].reN>0){s.o[o].reN--;break;}break;
  case EARTH_KINGDOM_JAILER:case TRAPPED_IN_THE_SCREEN:kill(s,bestTarget(s,tC|tA|tE,99,id==EARTH_KINGDOM_JAILER?2:-99,false,true));break;
  case THE_CAVE_OF_TWO_LOVERS:arrive(s,T_ALLY,TOK);arrive(s,T_ALLY,TOK);s.p[idxU(s,uid)].aux=1;break;
  case FALL_OF_THE_FIRST_CIVILIZATION:draw(s,2);{int w=-1;for(int o=0;o<3;o++)if(!s.o[o].dead&&(w<0||s.o[o].n+2*s.o[o].ne<s.o[w].n+2*s.o[w].ne))w=o;if(w>=0)s.o[w].xc+=2;}{int k=idxU(s,uid);if(k>=0)s.p[k].aux=1;}break;
  case BITTER_WORK:break;
  case ORCHARD_STRIDER:foodTok(s,2);break;
  case ANGEL_OF_THE_RUINS:kill(s,bestTarget(s,tA|tE));kill(s,bestTarget(s,tA|tE));break;
  case HUNTERS_BOW:{double m=0;for(int i=0;i<s.np;i++)if(isCr(s.p[i])&&i!=idx)m=std::max(m,pw(s,s.p[i]));if(m>0)kill(s,bestTarget(s,tC,(int)m));break;}
  case GRUUL_TURF:{int b=bounceChoice(s,idx);if(b<0)b=idx;LOG("      Turf bounces %s\n",K[s.p[b].id].name);leave(s,b,2);break;}
  case CABARETTI_COURTYARD:leave(s,idx,3);fetchBasic(s,true);gainLife(s,1);break;
  case GODO_BANDIT_WARLORD:{int w=0;for(int q:{HELM_OF_THE_HOST,METEOR_SWORD,SWIFTFOOT_BOOTS,HAUNTED_CLOAK,HUNTERS_BOW,HOOKBLADE})if(libFind(s,q)>=0){w=q;break;}if(w){takeLib(s,w);LOG("      Godo fetches %s\n",K[w].name);arrive(s,w,0);}break;}
  case RUMBLE_ARENA:case TEMPLE_OF_TRIUMPH:scry1(s);break;
  case BLOSSOMING_SANDS:gainLife(s,1);break;
  case HOOKBLADE:{int b=-1;double v=-1;for(int i=0;i<s.np;i++)if(isCr(s.p[i])&&!(kwOf(s,s.p[i])&(DEFN|FLY))){bool sk=(s.p[i].fl&SICK)&&!hasHaste(s,s.p[i]);double x=pw(s,s.p[i])+1-(sk?2.5:0)-(s.p[i].fl&TAP?2:0);if(x>v){v=x;b=i;}}if(b>=0)s.p[idx].host=s.p[b].uid;break;}
  case KINDLY_CUSTOMER:draw(s,1);break;
  case INSPIRING_OVERSEER:draw(s,1);gainLife(s,1);break;
  case FIREBENDER_ASCENSION:arrive(s,T_SOLDIER,TOK);break;
  case IT_OF_THE_HORRID_SWARM:if(cast){arrive(s,T_INSECT,TOK);arrive(s,T_INSECT,TOK);}break;
  case MINDLESS_AUTOMATON:counters(s,idx,2);break;
  case ETCHED_ORACLE:if(cast)counters(s,idx,3);else leave(s,idx,0);break;
  case LAYLA_HASSAN:for(int k=0;k<D;k++)returnHistoric(s);break; case EMPOWERED_AUTOGENERATOR:s.p[idx].fl|=TAP;break;
  case CLOUD_KEY:{int n[5]={0,0,0,0,0};static const int TY_[5]={ART,CR,ENC,INS,SOR};for(int i=0;i<s.nh;i++)for(int k=0;k<5;k++)n[k]+=is(s.hand[i],TY_[k]);n[1]++;int b=1;for(int k=0;k<5;k++)if(n[k]>n[b])b=k;s.p[idx].aux=(i16)(b+1);break;}
  case HIDDEN_FOOTBLADE:case MECHANICAL_GLIDER:{int b=-1;double v=0;for(int i=0;i<s.np;i++)if(isCr(s.p[i])&&!(kwOf(s,s.p[i])&(DEFN|(id==MECHANICAL_GLIDER?FLY:0)))&&!(s.p[i].fl&TAP)){double x=pw(s,s.p[i])+((s.p[i].fl&SICK)&&!hasHaste(s,s.p[i])?(id==HIDDEN_FOOTBLADE?1:-2.5):0);if(x>v){v=x;b=i;}}if(b>=0)s.p[idx].host=s.p[b].uid;break;}
 } (void)ld;(void)cast; }
static int arrive(State&s,int id,int fl,int ctr,bool cast){
 CHK(s,K[id].name); int i=addP(s,id,fl,ctr); if(i<0)return -1; int uid=s.p[i].uid; bool tok=fl&TOK;
 if(id==HANGARBACK_WALKER&&!cast&&!ctr&&!tok){ // 0/0: an entry, then it dies
  if(HAS(RECKLESS_FIREWEAVER))drainAll(s,s.cnt[RECKLESS_FIREWEAVER]);if(HAS(ARBAAZ_MIR))for(int k=0;k<dbl(s);k++){drainAll(s,1);gainLife(s,1);}if(HAS(TOPH))landfall(s,-1);int j=idxU(s,uid);if(j>=0)leave(s,j,0);return -1;}
 bool art=isArt(s.p[i]); bool land=isLand(s,s.p[i]);
 if(art&&HAS(RECKLESS_FIREWEAVER)&&!(id==T_GODO))drainAll(s,s.cnt[RECKLESS_FIREWEAVER]);
 if(!tok&&(is(id,ART|LEG|SAGA)||art)&&HAS(ARBAAZ_MIR))for(int k=0;k<dbl(s);k++){drainAll(s,1);gainLife(s,1);}
 if(!tok&&art&&HAS(SURGE_CONDUCTOR)&&id!=SURGE_CONDUCTOR)proliferate(s);
 if(is(id,ALLY)&&HAS(HARU_HIDDEN_TALENT)&&id!=HARU_HIDDEN_TALENT)for(int k=0;k<dbl(s);k++)ebend(s,ebTarget(s,1,false),1);
 if(is(id,CR)&&HAS(GARRUKS_UPRISING)&&idxU(s,uid)>=0&&pw(s,s.p[idxU(s,uid)])>=4)draw(s,1);
 if(id==TOPH&&HAS(TOME_OF_LEGENDS))s.p[idxOf(s,TOME_OF_LEGENDS)].aux++;
 int j=idxU(s,uid);if(j<0)return -1;
 etb(s,j,cast);
 if(land){j=idxU(s,uid);landfall(s,j);}
 return idxU(s,uid);
}
static void leave(State&s,int i,int how){
 P x=s.p[i];int id=x.id;bool land=isLand(s,x),cr=isCr(s.p[i]),art=isArt(x);bool tok=(x.fl&TOK)!=0;double lastP=cr?pw(s,x):0;(void)lastP;
 for(int k=i;k+1<s.np;k++)s.p[k]=s.p[k+1];s.np--;s.cnt[id]--;
 LOG("      leaves: %s (%s)%s\n",K[id].name,how==0?"dies":how==1?"exiled":how==2?"bounced":"sacrificed",(x.fl&EB)&&how!=2?" and comes back":"");
 for(int k=s.np-1;k>=0;k--)if(s.p[k].host==x.uid){int h=s.p[k].id;if(h==SPRINGHEART_NANTUKO||is(h,EQP))s.p[k].host=0;else{s.p[k].host=0;leave(s,k,0);}}
 if(how==0||how==3){ switch(id){case ICHOR_WELLSPRING:case CHROMATIC_STAR:case NUTRIENT_BLOCK:case SOLEMN_SIMULACRUM:if(!tok||id==SOLEMN_SIMULACRUM)draw(s,1);break;case MYCOSYNTH_WELLSPRING:basicToHand(s);break;case HAYWIRE_MITE:gainLife(s,2);break;case HEAPED_HARVEST:if(how==3)fetchBasic(s,true);break;
   case HANGARBACK_WALKER:for(int k=0;k<x.ctr&&k<10;k++)arrive(s,T_THOPTER,TOK);break;}
  if(land&&HAS(TITANIA_PROTECTOR_OF_ARGOTH))for(int k=0;k<dbl(s);k++)arrive(s,T_ELEM53,TOK);
  if(((id==T_ELEM55||id==T_ELEM53||id==TITANIA_PROTECTOR_OF_ARGOTH||id==TITANIA_NATURES_FORCE||id==ASHAYA_SOUL_OF_THE_WILD||id==EMBODIMENT_OF_FURY||id==EMBODIMENT_OF_INSIGHT)&&HAS(OMNATH_LOCUS_OF_RAGE))||id==OMNATH_LOCUS_OF_RAGE){for(int q=0;q<dbl(s)&&!s.won;q++){int o=aimPlayer(s);SRC=OMNATH_LOCUS_OF_RAGE;Tgt t;if(!NOSHOOT&&o>=0&&s.o[o].life>3)t=bestTarget(s,tC,3);if(t.o>=0&&t.v>4.2)kill(s,t);else if(o>=0)hit(s,o,3,false);}}
  if(cr&&!tok&&HAS(ULVENWALD_MYSTERIES))clueTok(s,1); }
 if(x.ctr>0&&HAS(RESOURCEFUL_DEFENSE)){int b=-1;for(int k=0;k<s.np;k++)if(isCr(s.p[k])&&(s.p[k].fl&EB)&&(b<0||s.p[k].ctr>s.p[b].ctr))b=k;if(b<0)b=bestAttacker(s);if(b>=0)counters(s,b,x.ctr);}
 (void)art; if(tok)return;
 if(id==TOPH&&(!(x.fl&EB)||how==2)){s.cz=true;return;}
 if((x.fl&EB)&&how!=2){ if(is(id,EQP)||is(id,AURA)){} arrive(s,id,TAP); return; }
 if(how==2){toHand(s,id);return;} if(how==1)return; toGy(s,id);
}
