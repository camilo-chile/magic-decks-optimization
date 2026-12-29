#pragma once
#include "pilot.h"
static double oppPow(const State&s,int o){double p=0;for(int i=0;i<s.o[o].n;i++)p+=s.o[o].c[i].p;return p;}
static bool hasHasteEq(const State&s){return permIdx(s,BOOTS)>=0||permIdx(s,CLOAK)>=0||permIdx(s,FOOTB)>=0||(permIdx(s,SIEGE)>=0&&s.siege==2);}
static double wipeVal(const State&s,int id,int X=0){double g=0,l=0;if(id==CHAINR){X=s.nc;for(int a=0;a<3;a++)X+=s.o[a].n;}for(int a=0;a<3;a++)if(!s.o[a].dead)for(int i=0;i<s.o[a].n;i++){const Oc&c=s.o[a].c[i];bool h=id==SOOT?c.mv<=3:id==CHAINR?c.t<=X:id==BLACKSUN?c.mv<=X:id==RAGS?c.t<=2:id==VAPORS?c.t<=1:true;if(h)g+=(id==INUNDATE?.5:.8)*oval(c)*(c.f&OCMD&&id!=INUNDATE?.8:1);}
 for(int i=0;i<s.nc;i++){int x=s.c[i].id;St st=stats(s,i);bool tk=is(x,TKN);bool h=(st.kw&INDES)&&id!=INUNDATE?false:id==SOOT?K[x].mv<=3:id==CHAINR?st.t<=X:id==BLACKSUN?K[x].mv<=X:id==RAGS?st.t<=2:id==VAPORS?st.t<=1:id==INUNDATE?!K[x].ub:true;(void)tk;if(h)l+=myVal(s,i)*1.1*(id==INUNDATE?.4:1);}return g-l+(id==VAPORS?.8:0);}
static double pvc0(const State&s,int id);
static bool ownWipe(int id){return id==GALE||id==SOOT||id==RAGS||id==VAPORS||id==BLASACT||id==INUNDATE||id==DECREE||id==CHAINR||id==EIP;}
static double pvc(const State&s,int id){double v=pvc0(s,id);if(v>0&&ownWipe(id))v+=mageV(s);return v*(is(id,ROCK)?G.par.pp[9]:is(id,CR|ART|ENC|PW)&&!is(id,AURA)?G.par.pp[10]:1);}
static double pvc0(const State&s,int id){ int M=manaTotal(s);bool az=cmdIdx(s)>=0;double v=K[id].val;
 if(is(id,ROCK)){double b=M<=2?9:M<=3?8:M<=5?5:M<=7?2.6:.7;if(id==SOL)return b+4;u8 h=coloursHave(s);int g=id==LOCKET||id==SIG_UB?3:id==SIG_UR?5:id==SIG_BR?6:id==SKULL?1:id==CHALICE||id==MINDST||id==PTALIS?0:id==FELLWAR?s.orch:7;b+=.9*std::min(2,popc(g&~h&7));if(id==SIG_UB||id==SIG_UR||id==SIG_BR)b+=.4;if(id==LANTERN)b+=.5*popc(~h&7)-.3;if(id==WATERSKIN)b+=.2;if(id==MINDST||id==SPHERE)b+=.3;if(id==RELICL)b+=.4;if(id==PTALIS)b+=.2;if(id==PRISM)b-=2.5;if(id==SKULL)b+=1.0;return b;}
 if(is(id,LEG)&&!spellIS(id)&&(is(id,CR)?crIdx(s,id)>=0:permIdx(s,id)>=0))return 0;
 switch(id){
 case FAMILIAR:return M<=4?6:3;case GOBELEC:case MENTOR:return M<=4?5.3:2.8;
 case SKA:case ARCH:return v+.4*std::min(8.0,bonus(s,id));
 case BOOTS:return v+(az?.8:0)-(permIdx(s,BOOTS)>=0?3:0);case CHELM:return az?4.3:2.6;case CLOAK:return 2.6+(hasHasteEq(s)?0:1.4);case GLAM:{double h=0;for(int i=0;i<s.nh;i++)if(spellIS(s.hand[i]))h+=K[s.hand[i]].hasX?1.2:.3*std::min<int>(3,K[s.hand[i]].cost.r[0]);return (az?2.0:1.0)+std::min(4.5,h);}
 case HELMH:return crIdx(s,GODO)>=0?14:az?5:2;case MASK:return az?3.8:2;case GLIDER:case GAUNT:return az?v:0;
 case GODO:return (inLib(s,HELMH)||permIdx(s,HELMH)>=0)?9.5:4;case HORIZON:return az||crIdx(s,OZAI)>=0?4.6:3;
 case BMC:return s.life>14?8.5:s.life>8?4:1;case PROPAGANDA:{double p=0;for(int o=0;o<3;o++)if(!s.o[o].dead)p+=oppPow(s,o);return 2.6+std::min(3.5,.16*p);}
 case SIEGE:return hasHasteEq(s)?4.6:5.8;case COVER:return az?3.4:1.8;case PIRACY:return az?3.8:2;case NARSET:return 5.6;case THEATER:return 5.4;case TOME:return s.turn<=8?4.8:3.6;
 case ALARM:return have(s,KNIGHT)?6:-2;case KNIGHT:return 3.3+(have(s,ALARM)?5:0);case BOMB:return 1.6+.4*bonus(s,BOMB);
 case UNISURV:return 0;case BSTONE:return 2.2;case CSTAR:return 2.0;case CORETAP:return v+(permIdx(s,CHALICE)>=0||have(s,CHALICE)?4:0);case SKATE:{double b=0;for(int i=0;i<s.np;i++)if(s.p[i].id==CHALICE||s.p[i].id==TOME||s.p[i].id==NARSET)b+=.8*s.p[i].ctr;return v+std::min(5.0,b);}case SKAAB:{double b=0;for(int g=0;g<s.ng;g++)if(spellIS(s.gy[g]))b=std::max(b,cv(s,s.gy[g]));return v+std::min(2.5,.5*b);}case ORVAR:{int n=0;for(int i=0;i<s.nc;i++)n+=!is(s.c[i].id,LEG|TKN)&&K[s.c[i].id].val>=4;return v+std::min(2,n);}
 case GLIMPSE:case RESTART:return gain(s,id,1,0);case TRANQ:{double g=gain(s,id,1,0);return g>=1.6?g:0;}case METEOR:{double g=std::max({remGain(s,id,1),engVal(s,true),engVal(s,false)});return g>=2.4?g:0;}
 case IMPRISON:case HONEST:case UNSCREAM:case SWTRAP:{double g=remGain(s,id,1);return g>=2.6?g-(id==HONEST?.3:0):0;}
 case SOLVE:return gain(s,id,1,0)-.8;case DTUTOR:return gain(s,id,1,0)-.8;case RHAND:return gain(s,id,1,0);case PONDER:case WLESSON:case REUNION:case NOTION:case WRENNR:case LOOTING:case ENIGMA:return gain(s,id,1,0);case EAGLE:return gain(s,id,1,0);
 case FEED:{double g=gain(s,id,1,0);return g>=2.4?g:0;}
 case EIP:{double b=0;for(int i=0;i<s.nc;i++){int x=s.c[i].id;double w=x==AZULA?6.5:x==GEARHULK?7.5:is(x,TKN)?1:x==GODO?4:K[x].val*.8;b=std::max(b,w);}for(int o=0;o<3;o++)if(!s.o[o].dead)for(int i=0;i<s.o[o].n;i++){if(s.o[o].c[i].f&(OHEX|OFROG))continue;b=std::max(b,(s.o[o].c[i].f&OENG)?2.6:1.0);}return b;}
 case SOOT:case RAGS:case VAPORS:case BLASACT:case INUNDATE:case CHAINR:{double g=wipeVal(s,id);return g>=3?g:0;}
 case DECREE:{double g=wipeVal(s,id);int n=s.nc;for(int o=0;o<3;o++)n+=s.o[o].n;return g+1.6*std::min(n,8);}
 case GALE:{Tg q[84];int n=std::min(6,galeT(s,q));double g=0;for(int i=0;i<n;i++)g+=q[i].v;return g>=5?g:0;}
 case WBAUBLE:return (M<=2?9:M<=3?8:M<=5?5:1)*.45*G.par.pp[9]/G.par.pp[10];
 case SLAVER:return M>=8?5:2;case SYLEX:{double b=0;for(int x=1;x<=std::min(5,M-3);x++)b=std::max(b,wipeVal(s,BLACKSUN,x));return b>4?b*.7:.8;}
 case SGLANT:return s.turn>=5?2.2:1.4;case ACCESS:{double b=0;for(int a=0;a<3;a++)if(!s.o[a].dead)for(int i=0;i<s.o[a].n;i++)if(s.o[a].c[i].t<=6&&!(s.o[a].c[i].f&OHEX))b=std::max(b,rmVal(s.o[a].c[i],1));return b>2.4?b+.6:0;}
 case REVEZIO:{double b=0;for(int a=0;a<3;a++)if(!s.o[a].dead)for(int i=0;i<s.o[a].n;i++)if((s.o[a].c[i].f&OTAP)&&!(s.o[a].c[i].f&OHEX))b=std::max(b,rmVal(s.o[a].c[i],1));return b>2.4?b:0;}
 case OVERP:case BANEFIRE:return 0;
 } return v; }
// ---------------- estimate of the combat window: value of the instants we can pay with M mana and F fire
struct WE{double g[40],v[40];int c[40],id[40];int n;double fire,mg;int k,cd;};
static void wePrep(const State&s,WE&w,int az){w.n=0;w.mg=mageV(s);w.k=1+az;w.fire=0;State t=s;t.inCombat=az>0;t.post=false;for(int i=0;i<t.nc;i++)if(t.c[i].id==AZULA)t.c[i].fl|=ATT;if(t.cdef<0||s.o[t.cdef].dead)for(int o=0;o<3;o++)if(!s.o[o].dead)t.cdef=o;for(int i=0;i<t.nc;i++){if(t.c[i].id==AZULA)w.fire+=2*(1+lwz(t));else if(fbOf(t.c[i].id)&&!(t.c[i].fl&TAP)&&(!(t.c[i].fl&SICK)||(stats(t,i).kw&HASTE)))w.fire+=fbOf(t.c[i].id);}if(!az)w.fire=0;w.cd=t.cdef;
 for(int i=0;i<s.nh&&w.n<38;i++){int id=s.hand[i];if(!flashy(id)||isShield(id)||id==NREV||id==RTF||id==COMET||id==EDOM||id==OCTO||id==FURY||id==AMOK)continue;Cost c=effCost(s,id,K[id].hasX?4:0);double g=gain(t,id,w.k,K[id].hasX?4:0);if(id==GEARHULK&&w.k>1)g=std::max(g,8.0);if(g<=.5)continue;w.g[w.n]=g;w.c[w.n]=c.tot();w.v[w.n]=g/(c.tot()+.7);w.id[w.n]=id;w.n++;}
 if(inGy(s,TEACH)){Cost c=effCost(s,TEACH,0,0,true);w.g[w.n]=gain(t,TEACH,w.k,0);w.c[w.n]=c.tot();w.v[w.n]=w.g[w.n]/(c.tot()+.7);w.id[w.n]=-TEACH;w.n++;}
 for(int i=0;i<w.n;i++)for(int j=i+1;j<w.n;j++)if(w.v[j]>w.v[i]){std::swap(w.v[i],w.v[j]);std::swap(w.g[i],w.g[j]);std::swap(w.c[i],w.c[j]);std::swap(w.id[i],w.id[j]);}}
static double weVal(const WE&w,double M,double*used=nullptr,int*cnt=nullptr){double m=M+w.fire,v=0;int n=0;for(int i=0;i<w.n;i++)if(w.c[i]<=m+.01){m-=w.c[i];v+=w.g[i];n++;}if(used)*used=std::max(0.0,M+w.fire-m-w.fire);if(cnt)*cnt=n;return v;}
// a winning line of tryWin that can be paid in this window: the mana for it is not spent before the attack
static double lineV(const State&t){if(!G.par.combo||t.nCast&&locked(t))return 0;const bool nr=!G.par.norev&&inHand(t,NREV),sk=crIdx(t,SKA)>=0;if(nr){Cost n=effCost(t,NREV);for(int x:{FSEARCH,TURN})if(inHand(t,x)&&t.ln>=4&&can(t,addC(n,effCost(t,x))))return G.par.pp[36];
  if(sk)for(int i=0;i<t.nh;i++){int id=t.hand[i];if(!is(id,INS)||K[id].hasX||id==NREV||id==ABANDON||id==THRILL||id==BIGSCORE||!(digger(t,id)||isFin(id)))continue;Cost c=effCost(t,id);if(c.tot()<=3&&can(t,addC(c,n)))return G.par.pp[36];}}
 if(inHand(t,RTF)&&(sk||crIdx(t,ARCH)>=0)&&can(t,effCost(t,RTF)))return .7*G.par.pp[36];if(inHand(t,SNAP)&&inHand(t,DUAL)&&t.ln>=3&&can(t,addC(effCost(t,SNAP),effCost(t,DUAL))))return .7*G.par.pp[36];return 0;}
// the same window played out on a copy of the state: colours are paid, a hasty firebender adds its fire, Electro's red and Storm-Kiln's Treasures pay for the next spell, unspent fire counts when it is kept
static double weRun(const State&s,const WE&w,State*end=nullptr,double*left=nullptr,int*cnt=nullptr){Mute mu_;State t=s;t.inCombat=false;t.pm1=false;emptyPool(t,false);t.inCombat=true;t.post=false;t.cdef=w.cd;t.fire=0;bool az=false;
 for(int i=0;i<t.nc;i++){Cr&c=t.c[i];if(c.fl&TAP)continue;if(c.id==AZULA){c.fl|=ATT;t.fire+=2*(1+lwz(t));az=true;}else if(fbOf(c.id)&&(!(c.fl&SICK)||(stats(t,i).kw&HASTE)))t.fire+=fbOf(c.id);}
 const double lv=az?lineV(t):0;const double dm=mageV(t)-w.mg;const int e=crCnt(t,ELECTRO),q=crCnt(t,SKA),k=az?w.k:1;double v=0;int n=0;const int t0=t.treas;int made=0;struct O{double g,v;int i;}o[40];int m=0;
 for(int i=0;i<w.n;i++){int id=std::abs(w.id[i]);double g=w.g[i]+(spellIS(id)?k*dm:0);Cost c=effCost(t,id,K[id].hasX?4:0,0,w.id[i]<0);o[m++]={g,g/(c.tot()+.7),i};}
 std::sort(o,o+m,[](const O&a,const O&b){return a.v>b.v||(a.v==b.v&&a.i<b.i);});
 for(int z=0;z<m;z++){int i=o[z].i,id=std::abs(w.id[i]);Cost c=effCost(t,id,K[id].hasX?4:0,0,w.id[i]<0);if(!can(t,c)||!pay(t,c))continue;v+=o[z].g;n++;if(spellIS(id)){if(e)t.pool[4]=(i8)std::min(100,t.pool[4]+e);if(q){t.treas=std::min(100,t.treas+q*k);made+=q*k;}}}
 v-=.8*std::max(0,t0+made-t.treas);if(left)*left=manaAvail(t);if(banks(t))v+=.35*std::min(6,t.fire+t.pool[4]);v+=lv;if(cnt)*cnt=n;if(end){emptyPool(t,true);t.inCombat=false;t.post=true;*end=t;}return v;}
static double blockRisk(const State&s,int o,int ci);
static double minRisk(const State&s){int c=cmdIdx(s);if(c<0)return 0;double r=1;for(int o=0;o<3;o++)if(!s.o[o].dead)r=std::min(r,blockRisk(s,o,c));return r;}
// what a card gives more when it is cast BEFORE her attack (besides its effect on the window, which weRun plays out). left: mana still there after the window; eqd: the equipment is on her
static double synOf(const State&s,int id,int nx,double left,bool eqd,double rk){const double d=std::max(0.0,drawV(s));auto dig=[&](double n){return .35*d*n*std::min(1.0,left/3);};const bool hx=cmdIdx(s)>=0&&hexed(s,cmdIdx(s));
 switch(id){case OZAI:return 1.75;case BOOTS:return !eqd||hx?0:1.4;case CHELM:return !eqd?0:hx?.3:1.6;case CLOAK:return eqd?.4:0;case MASK:return eqd?1.5:0;case HELMH:return eqd?5:0;case GLIDER:case GAUNT:return 1.5;case TOME:return 1.6;case NARSET:return dig(2);
  case RECORD:return nx>0?3:0;case STRION:case LITHO:return nx>0?1.5:0;case THERMO:return .9*nx;case SOL:return 1.5;case FAMILIAR:case GOBELEC:case MENTOR:case CLOUDKEY:return .7*nx;case PIRACY:return 1.5;case WASC:case FASC:case SIEGE:return .9;case COVER:return rk>.15?2:.9;case MVSLAYER:return .7;case LABADV:return rk>.15?.9:0;case MALCOLM:return 1.4;
  case SOOT:case RAGS:case VAPORS:case BLASACT:case GALE:case INUNDATE:case CHAINR:case BLACKSUN:case DECREE:return rk>.15?1.5:.3;case IMPRISON:case HONEST:case UNSCREAM:case FEED:case ACCESS:case REVEZIO:return rk>.15?1.0:.3;
  case SOLVE:case DTUTOR:return dig(2.5);case RHAND:case PONDER:return dig(1);case WLESSON:case EAGLE:case REUNION:return dig(3);case NOTION:return dig(2.5);case WRENNR:case LOOTING:case THOUGHTM:return dig(2);case HARLEQ:case GLIMPSE:return dig(1);case ENIGMA:return dig(1)+(rk>.15?2:.5);case RAVEN:return nx>0?.7:0;}return 0;}
// ---------------- lands
static bool entersTapped(const State&s,int id){const LandT&l=L[id];switch(l.ent){case E_UN:return false;case E_TAP:return true;case E_CHECK:for(int i=0;i<s.ln;i++)if(L[s.l[i].id].sub&l.chk)return false;return true;case E_BATTLE:{int n=0;for(int i=0;i<s.ln;i++)n+=is(s.l[i].id,BASIC);return n<2;}
  case E_SHOW:for(int i=0;i<s.nh;i++)if(s.hand[i]!=id&&is(s.hand[i],LAND)&&(L[s.hand[i]].sub&l.chk))return false;return true;case E_PAL:for(int i=0;i<s.ln;i++)if(is(s.l[i].id,BASIC))return false;return true;}return false;}
static void playLand(State&s){ if(s.landPlayed)return; struct LF{State&s;int l;~LF(){if(s.landfalls>l&&!s.won){if(int q=crCnt(s,SABOT))pingAll(s,q*(s.landfalls-l));if(s.ln&&is(s.l[s.ln-1].id,ART))artIn(s,1);}if(s.landfalls>l&&!s.post&&crIdx(s,EMBFURY)>=0)for(int q=crCnt(s,EMBFURY);q>0;q--){int c=addCr(s,T_ELEM,true);if(c>=0)s.c[c].fl&=~SICK;}}}lf_{s,s.landfalls}; int b=-1;double bv=-1e9;u8 hv=coloursHave(s);int M=manaTotal(s);int nl=0;for(int i=0;i<s.nh;i++)nl+=is(s.hand[i],LAND);
 // does an extra untapped mana matter this turn?
 double need=0;{int av=manaAvail(s);if(s.cz&&av<4+2*s.casts&&av+1>=4+2*s.casts)need=6;for(int i=0;i<s.nh;i++){int id=s.hand[i];if(is(id,LAND))continue;int c=effCost(s,id,K[id].hasX?3:0,id==CHALICE?1:0).tot();if(c==av+1)need=std::max(need,3.0);else if(c<=av+1)need=std::max(need,1.2);}if(s.turn>=5)need=std::max(need,1.5);}
 bool seen[NCARD]={0};for(int i=0;i<s.nh;i++){int id=s.hand[i];if(!is(id,LAND)||seen[id])continue;seen[id]=true;int m=id==ORCHARD?s.orch:id==CBLUFFS?5:id==SRUINS?3:id==DCATA?3:id==SBRIDGE?6:(id==RUMBLE||id==ABSTERGO||id==HIDEOUT||id==GARDENS)?7:id==TBLUFF?(4|1):id==TISLE?(1|2):id==TMOOR?(2|4):(id==WILDS||id==EXPANSE||id==CITYSCAPE)?7:L[id].mask;
  double v=2.2*popc(m&~hv)+.5*popc(m);bool tp=entersTapped(s,id);if(!tp)v+=need;if(m==0)v-=s.ln<4?4:1;if((id==CBLUFFS||id==SRUINS||id==DCATA||id==SBRIDGE)&&s.ln==0)v-=2.5;if(id==DCATA||id==SBRIDGE||id==RUMBLE||id==ABSTERGO||id==HIDEOUT||id==GARDENS)v-=.6;if(is(id,BASIC)&&s.ln<3)v+=.5;if(id==CBRIDGE){bool fr=false,ld=false;for(int q=0;q<s.np;q++)fr|=!s.p[q].tap&&!is(s.p[q].id,ROCK);for(int q=0;q<s.nc;q++)fr|=!(s.c[q].fl&TAP)&&(s.c[q].fl&SICK);for(int q=0;q<s.ln;q++)ld|=!s.l[q].tap;if(!fr&&!ld)continue;v-=fr?.5:1+need;}if(v>bv){bv=v;b=i;}}
 if(b<0)return;(void)M;(void)nl;int id=s.hand[b];bool tp=entersTapped(s,id);rmAt(s.hand,s.nh,b);s.landPlayed=true;s.landfalls++;int mask=L[id].mask;hv=coloursHave(s);
 if(id==WILDS||id==EXPANSE||id==CITYSCAPE){toGy(s,id);s.revolt=true;int f=0;for(int x:{ISLAND,SWAMP,MOUNTAIN})if(inLib(s,x)&&(!f||!(hv&L[x].mask)))f=x;if(f){libTake(s,f);shuffleLib(s);s.l[s.ln++]={(cid)f,1,L[f].mask};s.landfalls++;}LOG("  land %s -> %s\n",K[id].name,f?K[f].name:"-");return;}
 if(id==TBLUFF||id==TISLE||id==TMOOR){for(int c:{1,4,2})if(!(mask&c)&&!(hv&c)){mask|=c;break;}if(popc(mask)<2)mask|=id==TISLE?4:1;}
 if(id==CBRIDGE){bool ok=false;for(int i=0;i<s.nc&&!ok;i++)if(!(s.c[i].fl&TAP)&&(s.c[i].fl&SICK)){s.c[i].fl|=TAP;ok=true;}for(int i=0;i<s.np&&!ok;i++)if(!s.p[i].tap&&!is(s.p[i].id,ROCK)){s.p[i].tap=1;ok=true;}for(int i=0;i<s.ln&&!ok;i++)if(!s.l[i].tap){s.l[i].tap=1;ok=true;}if(!ok){toGy(s,id);return;}}
 if(id==TDECEIT||id==TEPIPHANY||id==TMALICE||id==RUMBLE)scry1(s,false);if(id==BACKWATER)s.life++;
 if(s.ln<30)s.l[s.ln++]={(cid)id,(u8)(tp?1:0),(u8)mask};LOG("  land %s%s\n",K[id].name,tp?" (tapped)":"");}
// ---------------- main phase: buy the best thing, one at a time
static bool azReady(const State&s,bool&sick){int c=cmdIdx(s);sick=false;if(c<0)return false;if(s.c[c].fl&TAP)return false;St st=stats(s,c);sick=(s.c[c].fl&SICK)&&!(st.kw&HASTE);return true;}
static bool castCmd(State&s){Cost c=effCost(s,AZULA);c.r[0]=(i8)(c.r[0]+2*s.casts);if(!can(s,c))return false;pay(s,c);s.cz=false;s.casts++;LOG("  cast Azula (tax %d)\n",2*(s.casts-1));s.nCast++;if(historic(AZULA)&&crIdx(s,JHOIRA)>=0)draw(s,1);
 if(oppCounters(s,AZULA,.22)){s.cz=true;return true;} addCr(s,AZULA,false);int t=permIdx(s,TOME);if(t>=0)s.p[t].ctr++;return true;}
static bool buyOne(State&s,bool pre,bool willAtk){ if(s.won||s.dead)return false; const bool free1=mayCast(s); int avail=manaAvail(s); if(avail==0&&!inHand(s,CHALICE)&&!inHand(s,BAUBLE)){} openThx(s);WE w;State e0;int az=0;for(int i=0;i<s.nc;i++)az+=s.c[i].id==AZULA;if(az)az+=lwz(s);double base=0,rk=0; bool sick;bool rdy=azReady(s,sick); if(willAtk){wePrep(s,w,std::max(1,az));base=weRun(s,w,&e0);rk=minRisk(s);} Cost sh;bool hs=shieldRes(s,sh);
 struct B{double net;int kind,id,X;Cost c;bool alt;}b{.6,-1,0,0,ZERO,false}; double mc=pre?0.0:G.par.pp[12];const int bk_=banks(s);if(bk_==2)mc=std::max(mc,G.par.pp[31]);int nonred=0;if(!pre&&bk_==1){Un u[160];Fil f[8];int nf;int n=buildUnits(s,u,f,nf);for(int i=0;i<n;i++)nonred+=u[i].kind!=2&&!(u[i].mask&4);nonred+=nf;}auto price=[&](int ct){return mc*ct+(!pre&&bk_==1?std::max(0.0,G.par.pp[31]-mc)*std::max(0,ct-nonred):0.0);};
 // the window after paying c, with the new permanent in play (an equipment on her when its equip cost is there too)
 auto after=[&](int kind,int id,const Cost&c,int X,double&left,int&nx,bool&eqd){Mute mu_;State t=s;eqd=false;left=0;nx=0;if(!pay(t,c))return -1e9;if(kind==0){if(is(id,CR)){if(addCr(t,id,false)>=0&&id==GODO&&manaAvail(t)>=5)eqd=true;}else if(is(id,ART|ENC|PW)&&!is(id,AURA)&&t.np<35&&!(is(id,LEG)&&permIdx(t,id)>=0)){t.p[t.np++]={(cid)id,0,(i8)(id==CHALICE?X:id==PRISM?2:0)};if(is(id,EQP)&&cmdIdx(t)>=0){Cost q;q.r[0]=(i8)(id==GLIDER||id==GAUNT?0:eqCost(id));if(can(t,q)&&pay(t,q)){attach(t,eqBit(id),cmdIdx(t));eqd=true;}}}}return weRun(t,w,nullptr,&left,&nx);};
 auto cons=[&](int kind,int id,double v,const Cost&c,int X,bool alt,double syn=0){ if(v+syn<=0)return; if((kind==0||kind==5)&&!free1)return; if(!can(s,c))return;if(kind!=2)v-=recPen(s,id,1);if(v+syn<=0)return; double n;int ct=c.tot(); double tuned=v; if(kind!=2)tuned*=G.sc[id]*G.tune[id];
  if(willAtk){double left;int nx;bool eqd;const double E1=after(kind,id,c,X,left,nx,eqd);if(pre&&kind!=2)syn+=synOf(s,id,nx,left,eqd,rk);if(id==GODO&&eqd)syn+=10;n=tuned+syn+E1-base-(can(e0,c)&&id!=LWAX?tuned:0);}
  else n=tuned+syn-price(ct); if(!pre&&hs&&!can(s,c,&sh)&&id!=AZULA&&s.turn>=3)n-=G.par.pp[7]*G.par.hold; if(n>b.net)b={n,kind,id,X,c,alt}; };
 auto hasteV=[&](const Cost&c){if(!(pre&&rdy&&sick)||!can(s,c))return 0.0;const int ct=c.tot();WE h;wePrep(s,h,1+lwz(s));State t=s;if(!pay(t,c))return 0.0;double x=weRun(t,h);if(!G.par.norev&&inHand(s,NREV)&&(inHand(s,TURN)||inHand(s,FSEARCH))&&avail-ct>=5)x+=8;return std::min(9.0,G.par.pp[26]+G.par.pp[27]*x+(permIdx(s,TOME)>=0?1.2:0));};
 // commander
 if(s.cz&&free1){Cost c=effCost(s,AZULA);c.r[0]=(i8)(c.r[0]+2*s.casts);if(can(s,c)){double v=11-.5*s.casts;if(s.casts>0&&(permIdx(s,BOOTS)>=0||permIdx(s,CHELM)>=0||permIdx(s,CLOAK)>=0)){Cost c1=c;c1.r[0]++;if(!can(s,c1))v-=G.par.pp[16]*4;}if(v>b.net)b={v,3,AZULA,0,c,false};}}
 double later=willAtk?1:0;(void)later;
 bool seen[NCARD]={0};
 for(int i=0;i<s.nh;i++){int id=s.hand[i];if(seen[id]||is(id,LAND|INS)||(id==REUNION&&s.nh<3))continue;if(is(id,FLASH)&&!(id==FOOTB)&&!(id==DUAL&&false)){ if(id==DOWNPOUR||id==DUAL||id==GEARHULK||id==VENSER)continue; if(rdy||s.cz)continue; }seen[id]=true;
  if(id==CHALICE){for(int q:{2,1}){Cost c=effCost(s,id,0,q);if(can(s,c)){cons(0,id,pvc(s,id)+(q-1)*2.0-(q==2&&s.cz?3:0),c,q,false,pre&&willAtk?0:0);break;}}continue;}
  if(id==BLACKSUN){int mx=maxX(s,id);double bv=2.9;int bx=-1;for(int x=0;x<=mx;x++){double v=wipeVal(s,id,x)-.2*x;if(v>bv){bv=v;bx=x;}}if(bx>=0)cons(0,id,bv,effCost(s,id,bx),bx,false,.1);continue;}
  if(id==BANEFIRE){int x=maxX(s,id);for(int o=0;o<3;o++)if(!s.o[o].dead&&s.o[o].life<=x)cons(0,id,15,effCost(s,id,s.o[o].life),s.o[o].life,false,.1);if(x>=3){double g=remGain(s,id,1,std::min(x,6));if(g>4)cons(0,id,g-1.5,effCost(s,id,std::min(x,6)),std::min(x,6),false,.1);}continue;}
  if(id==FOOTB){if(rdy&&sick)cons(0,id,hasteV(effCost(s,id))+.8,effCost(s,id),0,false,.1);continue;} // only for a commander that needs haste
  if(id==UNISURV){int x=std::min(std::min(maxX(s,id),9),s.nl-8);if(x>=2)cons(0,id,gain(s,id,1,x),effCost(s,id,x),x,false,pre&&willAtk?.3:0);continue;}
  if(id==OVERP)continue; bool alt=false;Cost c=effCost(s,id); if((id==EAGLE||id==HARLEQ||id==RESTART)&&s.cmdHit){alt=true;c=effCost(s,id,0,0,true);} double v=pvc(s,id); if(v<=0)continue; if(id==EAGLE&&!alt&&pre)continue;
  if(id==GODO&&!willAtk&&pre&&manaAvail(s)>=11)v+=10; cons(0,id,v,c,0,alt,0);}
 if(inGy(s,LOOTING)&&s.nh>=2)cons(5,LOOTING,gain(s,LOOTING,1,0),effCost(s,LOOTING,0,0,true),0,true,pre&&willAtk?.4:0);
 // equip
 int ca=cmdIdx(s),cg=crIdx(s,GODO); for(int i=0;i<s.np;i++){int id=s.p[i].id;if(!is(id,EQP))continue;int bit=eqBit(id);Cost c;c.r[0]=(i8)eqCost(id);double v=0;int tgt=ca;bool on=ca>=0&&(s.c[ca].eq&bit);
  if(id==HELMH){if(cg>=0&&!(s.c[cg].fl&TOK)){tgt=cg;on=s.c[cg].eq&bit;v=30;}else v=ca>=0?6:0;}
  else if(ca<0){continue;} else {bool ns=rdy&&sick&&!hasHasteEq(s)==false&&sick;(void)ns;switch(id){case BOOTS:v=hasteV(c)+(hexed(s,ca)?.4:3.4);break;case CHELM:v=2.2+(hexed(s,ca)?0:2.0);break;case CLOAK:v=hasteV(c)+.2;break;case FOOTB:v=hasteV(c)+.1;break;case GLAM:{double h=0;for(int q=0;q<s.nh;q++)if(spellIS(s.hand[q]))h+=K[s.hand[q]].hasX?2:.8*std::min<int>(4,K[s.hand[q]].cost.r[0]);v=h>=2?h*.6+1.0:.8;break;}case MASK:v=3;break;case GLIDER:v=2;break;case GAUNT:v=1.6;break;}}
  if(on||v<=0||tgt<0)continue; double syn=pre&&willAtk?.6:0; if(!pre&&(id==CLOAK||id==GLIDER||id==FOOTB))continue; if(willAtk||true){Cost cc=c;if(can(s,cc)){int ct=cc.tot();double n=v;if(willAtk){State t=s;double E1=-1e9;if(pay(t,cc)){attach(t,bit,tgt);E1=weRun(t,w);}n=v+syn+E1-base;}else n-=price(ct);n-=G.par.pp[28]*ct;if(n>b.net)b={n,1,id,tgt,cc,false};}} }
 // haste from Expedite for a commander that cannot attack yet
 if(free1&&pre&&rdy&&sick&&!hasHasteEq(s)&&inHand(s,EXPEDITE)){Cost c=effCost(s,EXPEDITE);double hv=hasteV(c)+1.5;if(can(s,c)&&hv>b.net)b={hv,4,EXPEDITE,0,c,false};}
 // abilities and cycling
 // digging abilities before the attack, when mana is left for what they find
 if(pre&&willAtk){auto dg=[&](int id,double v,const Cost&c,double cards){if(v<=0||!can(s,c))return;double left;int nx;bool eqd;double E1=after(2,id,c,0,left,nx,eqd);double n=v*(id==SHRED?G.sc[id]*G.tune[id]:1)+.35*std::max(0.0,drawV(s))*cards*std::min(1.0,left/3)+E1-base-(can(e0,c)?v:0);if(n>b.net)b={n,2,id,0,c,false};};
  if(inHand(s,GLAM)&&s.nl>14){int n=0;for(int i=0;i<s.nl;i++)n+=spellIS(G.deck[s.lib[i]]);double e=6.0*n/s.nl;dg(GLAM,e*std::min(drawV(s),2.6)*.92-.4,parseCost("3U"),e);}
  if(inHand(s,SHRED))dg(SHRED,tutorGain(s,2,1)-.6,parseCost("1BB"),1.5);
  if(s.nt>0&&!s.lostLife&&permIdx(s,THEATER)>=0){double v=0,v2=0,q=0;for(int i=0;i<s.nt;i++){double x=is(s.thx[i],LAND)?(s.landPlayed?.3:2.0):cv(s,s.thx[i])*.75;q+=flashy(s.thx[i]);if(x>v){v2=v;v=x;}else if(x>v2)v2=x;}dg(THEATER,v+.4*v2-1.0,parseCost("3R"),std::min(3.0,q));}
  if(inHand(s,DECREE)){double v=wipeVal(s,RAGS)+drawV(s)*.9-.8;if(wipeVal(s,DECREE)<4||avail<8)dg(DECREE,v+(rk>.15?.8:0),parseCost("3BB"),1);}}
 {int i=crIdx(s,LWAX);if(i>=0&&cmdIdx(s)>=0&&!(s.c[i].fl&(TAP|SICK))){Cost c;c.r[0]=2;cons(2,LWAX,8.0,c,0,false);}}
 if(!pre||!willAtk){ double d=drawV(s);Cost c2;c2.r[0]=2; for(int id:{SLOUGH,SANDBAR})if(inHand(s,id)&&(s.landPlayed||s.ln>=6)&&s.ln>=4)cons(2,id,d*.55,id==SLOUGH?c2:parseCost("U"),0,false);
  {int i=permIdx(s,TOME);if(i>=0&&!s.p[i].tap&&s.p[i].ctr>0){Cost c;c.r[0]=1;cons(2,TOME,d,c,0,false);}} {int i=permIdx(s,INSIGHT);if(i>=0&&!s.p[i].tap&&s.nl>s.p[i].ctr+8)cons(2,INSIGHT,d*(s.p[i].ctr+1),c2,0,false);} if(s.clue>0)cons(2,NONE,d*.9,c2,0,false);
  {int i=crIdx(s,EVIE);if(i>=0&&!(s.c[i].fl&(TAP|SICK))){Cost c;c.r[0]=1;cons(2,EVIE,1.3,c,0,false);}} {int i=crIdx(s,ZEI);if(i>=0&&!(s.c[i].fl&(TAP|SICK))&&s.nh>2)cons(2,ZEI,1.3,ZERO,0,false);} {int i=crIdx(s,ZUKOX);if(i>=0&&!pre){Cost c;c.r[0]=3;cons(2,ZUKOX,d*.8,c,0,false);}}
  if(manaTotal(s)>=8){{int i=permIdx(s,MINDST);if(i>=0&&!s.p[i].tap){Cost c;c.r[0]=1;s.p[i].tap=1;cons(2,MINDST,d-2.0,c,0,false);s.p[i].tap=0;}}if(permIdx(s,SPHERE)>=0)cons(2,SPHERE,d-2.0,ZERO,0,false);}
  if(s.nt>0&&!s.lostLife&&permIdx(s,THEATER)>=0){double v=0,v2=0;for(int i=0;i<s.nt;i++){double x=is(s.thx[i],LAND)?(s.landPlayed?.3:2.0):cv(s,s.thx[i])*.75;if(x>v){v2=v;v=x;}else if(x>v2)v2=x;}cons(2,THEATER,v+.4*v2-1.0,parseCost("3R"),0,false);}
  if(inHand(s,SHRED)){double v=tutorGain(s,2,1);cons(2,SHRED,(v-.6)*G.sc[SHRED]*G.tune[SHRED],parseCost("1BB"),0,false);}
  if(permIdx(s,SOL)>=0&&manaTotal(s)<=9)for(int i=0;i<s.ln;i++)if(s.l[i].id==GARDENS&&!s.l[i].tap){Cost c;c.r[0]=1;s.l[i].tap=1;cons(2,GARDENS,5,c,i,false);s.l[i].tap=0;break;}
  {int i=permIdx(s,BSTONE);if(i>=0&&!s.p[i].tap&&s.nl>6)cons(2,BSTONE,d+1.1,c2,0,false);}{int i=permIdx(s,CSTAR);if(i>=0&&!s.p[i].tap&&s.nl>4){Cost c;c.r[0]=1;cons(2,CSTAR,d+.2,c,0,false);}}
  {int i=permIdx(s,CRYOGEN);if(i>=0)cons(2,CRYOGEN,d*.9,parseCost("1U"),0,false);}
  if(inHand(s,DECREE)){double v=wipeVal(s,RAGS)+d*.9;if(wipeVal(s,DECREE)<4||avail<8)cons(2,DECREE,v-.8,parseCost("3BB"),0,false);}
  if(inHand(s,GLAM)&&s.nl>14){int n=0;for(int i=0;i<s.nl;i++)n+=spellIS(G.deck[s.lib[i]]);double e=6.0*n/s.nl;cons(2,GLAM,e*std::min(d,2.6)*.92-.4,parseCost("3U"),0,false);}
  if(s.ln>=8)for(int i=0;i<s.ln;i++)if((s.l[i].id==AENGINE||s.l[i].id==SPASS)&&!s.l[i].tap){cons(2,AENGINE,d-1.8,parseCost("5"),i,false);break;}
  if(s.ln>=7)for(int i=0;i<s.ln;i++)if(s.l[i].id==ABSTERGO&&!s.l[i].tap){double v=0;for(int g=0;g<s.ng;g++)if(historic(s.gy[g]))v=std::max(v,cv(s,s.gy[g]));cons(2,ABSTERGO,v*.8-1.6,parseCost("4"),i,false);break;}
  {int i=permIdx(s,LOCKET);if(i>=0&&!s.p[i].tap&&manaTotal(s)>=8){s.p[i].tap=1;cons(2,LOCKET,2*d-2,parseCost("ZZZZ"),0,false);s.p[i].tap=0;}}
  {int i=permIdx(s,SGLANT);if(i>=0&&!s.p[i].tap){Cost c;c.r[0]=1;cons(2,SGLANT,d-1.4,c,0,false);}} {int i=permIdx(s,WBAUBLE);if(i>=0&&!s.p[i].tap&&(inLib(s,ISLAND)||inLib(s,SWAMP)||inLib(s,MOUNTAIN)))cons(2,WBAUBLE,(manaTotal(s)<=5?9:manaTotal(s)<=7?4:1.5),c2,0,false);} if(s.nInc){int q2=0;for(int q=1;q<s.nInc;q++)if(s.inc[q]>s.inc[q2])q2=q;if(s.inc[q2]>0)cons(2,SEEDSHARK,.55*s.inc[q2]+.2,c2,q2,false);}
  {int i=permIdx(s,SLAVER);if(i>=0&&!s.p[i].tap){Cost c;c.r[0]=4;cons(2,SLAVER,7,c,0,false);}} {int i=permIdx(s,SYLEX);if(i>=0&&!s.p[i].tap){double bv=4;int bx=-1;for(int x=1;x<=std::min(6,avail);x++){double v=wipeVal(s,BLACKSUN,x);if(v>bv){bv=v;bx=x;}}if(bx>0){Cost c;c.r[0]=(i8)bx;cons(2,SYLEX,bv,c,bx,false);}}} }
 if(b.kind<0)return false;
 if(b.kind==3)return castCmd(s);
 if(b.kind==2&&b.id==GARDENS)s.l[b.X].tap=1;if(b.kind==2&&(b.id==MINDST||b.id==LOCKET))s.p[permIdx(s,b.id)].tap=1; // they cannot pay for themselves
 pay(s,b.c,(!pre&&hs&&can(s,b.c,&sh))?&sh:nullptr);
 if(b.kind==5){gyTake(s,b.id);castSpell(s,b.id,1,0,0,true,0);return true;}
 if(b.kind==1){LOG("  equip %s to %s\n",K[b.id].name,K[s.c[b.X].id].name);attach(s,eqBit(b.id),b.X);return true;}
 if(b.kind==4){takeHand(s,EXPEDITE);castSpell(s,EXPEDITE,0,0,0,false,0);return true;}
 if(b.kind==2){LOG("  ability %s\n",b.id?K[b.id].name:"Clue");switch(b.id){case LWAX:{int i=crIdx(s,LWAX);if(i>=0){s.c[i].fl|=TAP;s.c[i].ctr=1;}break;}case NONE:s.clue--;s.revolt=true;draw(s,1);break;case SEEDSHARK:hatch(s,b.X);break;case SGLANT:{int i=permIdx(s,SGLANT);rmAt(s.p,s.np,i);toGy(s,SGLANT);s.revolt=true;draw(s,1);break;}
   case WBAUBLE:{int i=permIdx(s,WBAUBLE);rmAt(s.p,s.np,i);toGy(s,WBAUBLE);s.revolt=true;u8 hv=coloursHave(s);int f=0;for(int x:{ISLAND,SWAMP,MOUNTAIN})if(inLib(s,x)&&(!f||!(hv&L[x].mask)))f=x;if(f&&s.ln<30){libTake(s,f);shuffleLib(s);s.l[s.ln++]={(cid)f,1,L[f].mask};s.landfalls++;}break;}case SLOUGH:case SANDBAR:takeHand(s,b.id);toGy(s,b.id);draw(s,1);break;case TOME:{int i=permIdx(s,TOME);s.p[i].tap=1;s.p[i].ctr--;draw(s,1);break;}case INSIGHT:{int i=permIdx(s,INSIGHT);s.p[i].tap=1;s.p[i].ctr++;draw(s,s.p[i].ctr);break;}
   case THEATER:{int o=-1;for(int j=0;j<3;j++)if(!s.o[j].dead&&(o<0||s.o[j].life<s.o[o].life))o=j;if(o>=0)burnFace(s,o,1);if(!s.won&&!s.thxOpen){s.thxOpen=true;for(int i=0;i<s.nt&&s.nh<120;i++)s.hand[s.nh++]=s.thx[i];}break;}
   case SHRED:{takeHand(s,SHRED);toGy(s,SHRED);int f=bestLib(s,[](int x){return K[x].mv==2&&x!=AZULA&&!is(x,LAND);});if(f){libTake(s,f);toHand(s,f);shuffleLib(s);LOG("        transmute finds %s\n",K[f].name);}break;}
   case DECREE:{takeHand(s,DECREE);toGy(s,DECREE);resolve1(s,RAGS,0,0,1);draw(s,1);break;}
   case GLAM:{takeHand(s,GLAM);s.nCast++;castTriggers(s,LOOTING);s.nCast--;for(int i=0;i<6&&s.nl;i++){int sl=s.lib[--s.nl];touch(s,sl);int x=G.deck[sl];if(spellIS(x)){toHand(s,x);LOG("        Gleam of Death takes %s\n",K[x].name);}else toGy(s,x);}exilePlay(s,GLAM,99);break;}
   case BSTONE:{int i=permIdx(s,BSTONE);rmAt(s.p,s.np,i);toGy(s,BSTONE);s.revolt=true;resolve1(s,BRAINST,0,0,1);break;}case CSTAR:{int i=permIdx(s,CSTAR);rmAt(s.p,s.np,i);toGy(s,CSTAR);s.revolt=true;s.pool[7]++;draw(s,1);break;}
   case CRYOGEN:{int i=permIdx(s,CRYOGEN);rmAt(s.p,s.np,i);toGy(s,CRYOGEN);s.revolt=true;draw(s,1);break;}
   case GARDENS:{rmAt(s.l,s.ln,b.X);if(s.np<35)s.p[s.np++]={SOL,1,0};LOG("        becomes a Sol Ring\n");break;}
   case AENGINE:{toGy(s,s.l[b.X].id);rmAt(s.l,s.ln,b.X);draw(s,1);break;}
   case ABSTERGO:{int g=-1;double v=0;for(int i=0;i<s.ng;i++)if(historic(s.gy[i])&&cv(s,s.gy[i])>v){v=cv(s,s.gy[i]);g=s.gy[i];}rmAt(s.l,s.ln,b.X);if(g>=0){gyTake(s,g);toHand(s,g);LOG("        Abstergo returns %s\n",K[g].name);}s.ng=0;break;}
   case EVIE:{int i=crIdx(s,EVIE);s.c[i].fl|=TAP;draw(s,1);int w2=worst(s);bool cr=w2>=0&&is(s.hand[w2],CR);discardWorst(s);if(cr&&cmdIdx(s)>=0)s.c[cmdIdx(s)].fl|=TEV;break;}case ZEI:{int i=crIdx(s,ZEI);s.c[i].fl|=TAP;discardWorst(s);draw(s,1);break;}case ZUKOX:{if(s.nl){int sl=s.lib[--s.nl];touch(s,sl);exilePlay(s,G.deck[sl],s.turn);}break;}
   case MINDST:case SPHERE:{int i=permIdx(s,b.id);rmAt(s.p,s.np,i);toGy(s,b.id);s.revolt=true;draw(s,1);break;}case LOCKET:{int i=permIdx(s,LOCKET);rmAt(s.p,s.np,i);toGy(s,LOCKET);draw(s,2);break;}
   case SLAVER:{int i=permIdx(s,SLAVER);rmAt(s.p,s.np,i);toGy(s,SLAVER);int o=-1;double v=-1;for(int j=0;j<3;j++)if(!s.o[j].dead){double x=oppPow(s,j)+3*(s.o[j].engA+s.o[j].engE)+s.o[j].life*.1;if(x>v){v=x;o=j;}}if(o>=0){Opp&p=s.o[o];p.skip=true;p.nRem=p.nCtr=p.nWipe=0;for(int i2=p.n-1;i2>=0;i2--)if((p.c[i2].f&OTOK)==0&&UU(s,760,s.turn,i2)<.5){int q=o;for(int j=0;j<3;j++)if(j!=o&&!s.o[j].dead)q=j;if(q!=o){s.o[q].life-=p.c[i2].p;s.o[q].hitMe=true;}rmOpp(s,o,i2,1);}for(int j=0;j<3;j++)oppCheck(s,j);}break;}
   case SYLEX:{int i=permIdx(s,SYLEX);rmAt(s.p,s.np,i);for(int j=0;j<3;j++){for(int q=s.o[j].n-1;q>=0;q--)if(s.o[j].c[q].mv<=b.X)rmOpp(s,j,q,1);if(b.X>=3){s.o[j].engA=s.o[j].engE=s.o[j].lkA=s.o[j].lkE=0;}}for(int q=s.nc-1;q>=0;q--)if(K[s.c[q].id].mv<=b.X)loseCr(s,q,1);for(int q=s.np-1;q>=0;q--)if(K[s.p[q].id].mv<=b.X&&s.p[q].id!=NONE){toGy(s,s.p[q].id);rmAt(s.p,s.np,q);}s.treas=0;break;}}return true;}
 takeHand(s,b.id); if(is(b.id,CR|ART|ENC|PW)&&!is(b.id,AURA)){LOG("  cast %s\n",K[b.id].name);}
 if(b.id==REUNION){discardWorst(s);discardWorst(s);} castSpell(s,b.id,0,b.X,b.id==CHALICE?b.X:0,b.alt,0); return true; }
static void mainCombos(State&s){ if(s.won||s.dead||!G.par.combo||locked(s))return;
 if(inHand(s,EIP)&&inHand(s,DUAL)){Cost c=addC(effCost(s,EIP),effCost(s,DUAL));bool body=s.nc>0;for(int o=0;o<3;o++)body|=!s.o[o].dead&&s.o[o].n>0;if(body&&can(s,c)){LOG("  COMBO Ember Island Production + Dualcaster Mage\n");pay(s,c);takeHand(s,EIP);takeHand(s,DUAL);toGy(s,EIP);addCr(s,DUAL,false);if(resist(s,false,DUAL))return; /* a counterspell, or removal on the Mage while her trigger waits */if(crIdx(s,SKA)>=0)s.treas=90;s.infTok=true;s.how=17;if(permIdx(s,SIEGE)>=0&&s.siege==2)winNow(s,17,"hasty Dualcaster army");else if(crIdx(s,ARCH)>=0&&finIn(s,true)&&s.treas>50)winNow(s,17,"Production + Dualcaster + engines");return;}}
 if(permIdx(s,ALARM)>=0&&s.nCast>=2&&!s.infTok){int k=crIdx(s,KNIGHT);if(k>=0&&(!(s.c[k].fl&SICK))){LOG("  COMBO Intruder Alarm + Strobe-Knight\n");if(!resist(s,false,KNIGHT)){s.infTok=true;s.how=18;}}}
 if(inHand(s,MALICE)&&inHand(s,DUAL)&&permIdx(s,BOMB)>=0)tryWin(s); if((inHand(s,COMET)||inHand(s,EDOM)))tryWin(s); }
// ---------------- combat
static double blockRisk(const State&s,int o,int ci){ // chance-like score that the attacked player can kill her with blocks
 St st=stats(s,ci);double ps[22];int n=0;for(int i=0;i<s.o[o].n;i++){const Oc&c=s.o[o].c[i];if(canBlk(c,st.kw))ps[n++]=c.p;}if(!n)return 0;std::sort(ps,ps+n,[](double a,double b){return a>b;});if(ps[0]>=st.t)return .52;if(n>1&&ps[0]+ps[1]>=st.t)return .36;if(n>2&&ps[0]+ps[1]+ps[2]>=st.t)return .22;return .02;}
static bool trickReady(const State&s){for(int i=0;i<s.nh;i++){int id=s.hand[i];if(id==OCTO||id==TERMINATE||id==BTRI||id==HACT||id==GRASP||id==GFT||id==AMOK||id==SNAP||id==CRESC||id==CUNNING||id==MURDER||id==DOWNFALL||id==WARP||id==FOOTB||id==UPRICE||id==DOWNPOUR||id==FORDING||id==UNEXPL||id==COMINGHOT||id==ABRADE){if(can(s,effCost(s,id)))return true;}}return false;}
static void saveFromBlock(State&s,int uid){ (void)uid;if(!mayCast(s))return; for(int it=0;it<4;it++){int c=cmdIdx(s);if(c<0)return;Cr&a=s.c[c];if(!a.nb)return;St st=stats(s,c);int d=a.def;int dmg=0;int tmin=99;for(int j=0;j<a.nb;j++){Oc&b=s.o[d].c[a.b[j]];dmg+=b.p;tmin=std::min<int>(tmin,b.t);}if((st.kw&FS)&&a.nb==1&&st.p>=tmin)return;if(dmg<st.t)return;int k=1+nAz(s);
  int bi=-1;double bs=1e9;for(int i=0;i<s.nh;i++){int id=s.hand[i];if(!flashy(id))continue;bool ok=false;int nt=st.t,np=st.p;switch(id){case OCTO:nt+=k;ok=dmg<nt;break;case AMOK:nt+=3*k;ok=dmg<nt;break;case CRESC:case CUNNING:nt+=k;ok=dmg<nt;break;case COMINGHOT:np+=k;ok=a.nb==1&&np>=tmin;break;case FOOTB:np+=k;ok=a.nb==1&&np>=tmin;break;
     default:{if(is(id,CR)&&id!=VENSER)break;int left=dmg;std::vector<int> ps;for(int j=0;j<a.nb;j++){Oc&b=s.o[d].c[a.b[j]];if(rmCode(s,id,b,0))ps.push_back(rmCode(s,id,b,0)==4?b.p-1:b.p);}std::sort(ps.rbegin(),ps.rend());int kk=k+(id==DOWNPOUR?s.nCast:0);for(int j=0;j<(int)ps.size()&&j<kk;j++)left-=ps[j];ok=!ps.empty()&&left<nt;}}
    if(!ok)continue;Cost c=effCost(s,id);if(!can(s,c))continue;double sc=cv(s,id)+.3*c.tot()-(is(id,INS)&&!isPump(id)?1.5:0);if(sc<bs){bs=sc;bi=i;}}
  if(bi<0||bs>9)return; int id=s.hand[bi];pay(s,effCost(s,id));takeHand(s,id);LOG("      she is blocked; we save her with %s\n",K[id].name);if(id==BTRI)s.life-=3;
  // aim removal at the blockers
  bool rem=!(id==OCTO||id==AMOK||id==CRESC||id==CUNNING||id==COMINGHOT||id==FOOTB); if(rem){castTriggers(s,id);int az=nAz(s);for(int j=0;j<az;j++)if(spellIS(id))mageFor(s);int tot=k+(id==DOWNPOUR?s.nCast-1:0);for(int j=0;j<tot&&cmdIdx(s)>=0&&s.c[cmdIdx(s)].nb>0;j++){Cr&q=s.c[cmdIdx(s)];int best=-1;for(int z=0;z<q.nb;z++)if(rmCode(s,id,s.o[d].c[q.b[z]],0)&&(best<0||s.o[d].c[q.b[z]].p>s.o[d].c[q.b[best]].p))best=z;if(best<0)break;int x=q.b[best];int code=rmCode(s,id,s.o[d].c[x],0);if(code==4&&s.o[d].c[x].p<=1)break;rmOpp(s,d,x,code);if(cmdIdx(s)<0)break;}
     if(id==SNAP)untapLands(s,2*k,true);if(id==DERISION)s.treas+=k;if(id==VENSER)addCr(s,VENSER,false);else toGy(s,id);}
  else castSpell(s,id,0,0,0,false,0);} }
static void combat(State&s,int extra){ if(s.won||s.dead)return; emptyPool(s,false);s.inCombat=true;s.post=false;s.fire=0;for(int i=0;i<s.nc;i++){s.c[i].fl&=~(ATT|USED);s.c[i].nb=0;s.c[i].def=-1;}
 struct Clr{State&s;~Clr(){for(int i=0;i<s.nc;i++)s.c[i].nb=0;}}clr{s};
 // Helm of the Host
 for(int i=0;i<s.nc;i++)if(s.c[i].eq&EHH){int id=s.c[i].id;if(id==GODO){LOG("  COMBO Godo + Helm of the Host\n");int r=resist(s,false,GODO);if(!r){winNow(s,19,"Godo + Helm of the Host");s.inCombat=false;return;}if(r==1){int h=permIdx(s,HELMH);if(h>=0){rmAt(s.p,s.np,h);attach(s,EHH,-1);toGy(s,HELMH);}}break;}int q=addCr(s,id,true);if(q>=0){s.c[q].fl|=THASTE;etb(s,id,q,true);LOG("  Helm makes a hasty %s\n",K[id].name);}break;}
 if(s.infTok&&permIdx(s,BOMB)>=0){winNow(s,14,"unbounded army with Goblin Bombardment");s.inCombat=false;return;}
 if(s.infTok){int n=nAlive(s);double p=.95;(void)n;if(UU(s,590,s.turn,extra)<p){winNow(s,s.how?s.how:14,"unbounded army");s.inCombat=false;return;}}
 int c=cmdIdx(s); bool can0=c>=0&&!(s.c[c].fl&TAP)&&(!(s.c[c].fl&SICK)||(stats(s,c).kw&HASTE)); int bo=-1;double bs=-1e9;
 const bool hp=can0&&hasPump(s);State tp;if(hp){tp=s;tp.inCombat=true;tp.fire=2*(1+lwz(s));tp.c[c].fl|=ATT;} // a kill with pumps is part of the choice of the defender
 for(int o=0;o<3;o++){if(s.o[o].dead)continue;double v=0;if(can0){double r=blockRisk(s,o,c);if(trickReady(s))r*=G.par.pp[14]*.35;St st=stats(s,c);bool ub=r<.01;v=-r*(G.par.pp[6]+1.3*s.casts)+(ub?.35*st.p:.1*st.p);if(s.o[o].cmdDmg+st.p>=21||s.o[o].life<=st.p)v+=ub?12:3;else if(hp){tp.c[c].def=(i8)o;tp.cdef=o;PumpPlan P;if(pumpPlan(tp,o,P))v+=G.par.pp[33]*pUnblocked(s,o);}v+=.02*(40-s.o[o].life);}else v=-.3*s.o[o].n-.02*s.o[o].life;if(v>bs){bs=v;bo=o;}}
 if(bo<0){s.inCombat=false;return;} s.cdef=bo; bool go=false; if(can0){WE w;wePrep(s,w,1+lwz(s));double W=weRun(s,w);double val=G.par.pp[5]+G.par.pp[15]*W+bs;if(permIdx(s,TOME)>=0)val+=2;if(crIdx(s,GODO)>=0)val+=0;go=val>0;}
 if(go){ c=cmdIdx(s); double r=blockRisk(s,bo,c); // Rogue's Passage, Waterbender Ascension, Fire Nation Palace
  for(int i=0;i<s.ln;i++)if(s.l[i].id==PASSAGE&&!s.l[i].tap&&(r>.3||hp||s.o[bo].cmdDmg+4>=21||s.o[bo].life<=stats(s,c).p)){s.l[i].tap=1;Cost q;q.r[0]=4;WE w;wePrep(s,w,1+lwz(s));double u=0;weVal(w,manaAvail(s),&u);bool kp=false;if(hp&&can(s,q)){State t2=tp;t2.l[i].tap=1;t2.c[c].def=(i8)bo;t2.cdef=bo;t2.fire=0;PumpPlan P;if(pay(t2,q)){t2.fire=2*(1+lwz(s));kp=pumpPlan(t2,bo,P);}}if(can(s,q)&&(kp||manaAvail(s)-u>=3)){pay(s,q);s.c[c].fl|=TEV;LOG("  Rogue's Passage\n");}else s.l[i].tap=0;break;}
  if(permIdx(s,WASC)>=0&&r>.3&&!(s.c[c].fl&TEV)){int fr=0;for(int i=0;i<s.nc;i++)fr+=i!=c&&!(s.c[i].fl&TAP);for(int i=0;i<s.np;i++)fr+=is(s.p[i].id,ART)&&!is(s.p[i].id,ROCK)&&!s.p[i].tap;Cost q;q.r[0]=(i8)std::max(0,4-fr);if(can(s,q)&&manaAvail(s)-q.tot()>=2){pay(s,q);s.c[c].fl|=TEV;}}
  bool pal=false;for(int i=0;i<s.ln;i++)if(s.l[i].id==FNPALACE&&!s.l[i].tap&&demand(s,0)>=3){s.l[i].tap=1;Cost q=parseCost("1R");if(can(s,q)){pay(s,q);pal=true;LOG("  Fire Nation Palace: firebending 4\n");}else s.l[i].tap=0;break;}
  Cr&a=s.c[c];a.fl|=ATT;a.def=(i8)bo;if(!(stats(s,c).kw&VIG))a.fl|=TAP;s.stAtt++;int f=2+(pal?4:0);int fa=permIdx(s,FASC);if(fa>=0){s.p[fa].ctr++;if(s.p[fa].ctr>=4)f+=2;}f*=1+lwz(s);s.fire+=f;int t=permIdx(s,TOME);if(t>=0)s.p[t].ctr++;
  int rs=permIdx(s,STRION);if(rs<0)rs=permIdx(s,LITHO);(void)rs; LOG("  >> Azula attacks opponent %d (life %d, %d creatures), fire %d, mana %d\n",bo,s.o[bo].life,s.o[bo].n,s.fire,manaAvail(s)); }
 if(go&&crIdx(s,MVSLAYER)>=0){int q=cmdIdx(s);s.c[q].pp+=(i8)crCnt(s,MVSLAYER);s.c[q].fl|=TFS;}
 if(go&&crIdx(s,LABADV)>=0){int q=cmdIdx(s),z=-1;const int kw=stats(s,q).kw;for(int i=0;i<s.o[bo].n;i++)if(canBlk(s.o[bo].c[i],kw)&&!(s.o[bo].c[i].f&OHEX)&&(z<0||s.o[bo].c[i].p>s.o[bo].c[z].p))z=i;Cost m=parseCost("1R");if(z>=0&&blockRisk(s,bo,q)>.2&&can(s,m)){pay(s,m);s.o[bo].c[z].f|=OTAP;LOG("      Labyrinth Adversary: a creature cannot block\n");}}
 // the others
 for(int i=0;i<s.nc;i++){Cr&a=s.c[i];if(a.fl&(ATT|TAP))continue;int id=a.id;if(id==AZULA&&!(a.fl&TOK))continue;St st=stats(s,i);if(st.p<=0||(st.kw&DEFN))continue;if((a.fl&SICK)&&!(st.kw&HASTE))continue;if(id==ARCH||id==FWEAVER||id==SKA&&st.p<4||id==ROYAL||id==THERMO||id==CORETAP||id==OVERSEER||id==FAMILIAR||id==EVIE||id==GOBELEC||id==MENTOR||id==THORN||id==JHOIRA||id==YUE||id==ZEI||id==KNIGHT||id==CRAWLER||id==LINV||id==LOLI||id==DEADEYE||id==NPATROL||id==LWAX)continue;
  int o2=-1;double v2=-1e9;for(int o=0;o<3;o++){if(s.o[o].dead)continue;double mxp=0;int nb=0;for(int q=0;q<s.o[o].n;q++)if(canBlk(s.o[o].c[q],st.kw)&&!(id==LYDIA&&s.o[o].c[q].p>=3)){nb++;mxp=std::max<double>(mxp,s.o[o].c[q].p);}double v=nb==0?.4*st.p+1:mxp>=st.t&&!(st.kw&INDES)?-.55*myVal(s,i):(st.kw&TRM?.25*st.p:.1);v+=fbOf(id)*.7+(id==AZHUNT?1.5:id==CRUEL?1.4:id==RAVEN?1.2:0);if(o==bo&&go)v+=.3;if(id==GODO&&!extra&&go&&cmdIdx(s)>=0&&!(s.c[cmdIdx(s)].fl&TAP))v+=4;if(s.o[o].life<=st.p&&nb==0)v+=12;if(v>v2){v2=v;o2=o;}}
  double need=s.life<14?2.0:.8;if(st.kw&VIG)need=0;if(is(id,TKN)&&(a.fl&TOK)&&(a.fl&THASTE))need=-9; if(v2<need)continue; a.fl|=ATT;a.def=(i8)o2;if(!(st.kw&VIG))a.fl|=TAP;s.fire+=fbOf(id);int fa=permIdx(s,FASC);if(fa>=0&&fbOf(id)){s.p[fa].ctr++;if(s.p[fa].ctr>=4)s.fire+=fbOf(id);}LOG("  >> %s attacks opponent %d\n",K[id].name,o2);
  if(id==AZHUNT){s.life--;s.clue++;}if(id==RAVEN)ravenExile(s,40+i);if(id==CRUEL&&s.nc<34)addCr(s,T_SOLDIER,true);if(id==GODO&&!extra)s.combats+=0;if(id==COMBMAN){if(UU(s,595,s.turn,i)<.5)burnFace(s,o2,4);else if(s.o[o2].n){int q=0;for(int z=0;z<s.o[o2].n;z++)if((s.o[o2].c[q].f&OHEX)||(!(s.o[o2].c[z].f&OHEX)&&oval(s.o[o2].c[z])>oval(s.o[o2].c[q])))q=z;if(!(s.o[o2].c[q].f&OHEX))rmOpp(s,o2,q,1);}}}
 bool any=false;for(int i=0;i<s.nc;i++)any|=(s.c[i].fl&ATT)!=0;if(!any){s.inCombat=false;s.fire=0;return;}
 // removal in response to the attack: the window still happens
 int hitBy=-1,victim=-1;bool abil=false;int code=1; for(int o=0;o<3&&hitBy<0;o++){Opp&p=s.o[o];if(p.dead||p.nRem<=0)continue;if(UU(s,600+o,s.turn,extra)<(o==s.cdef?.30:.16)*1.0){int v=cmdIdx(s);if(v<0||!(s.c[v].fl&ATT)||hexed(s,v)){v=-1;double x=4;for(int i=0;i<s.nc;i++)if(!hexed(s,i)&&myVal(s,i)>x){x=myVal(s,i);v=i;}}if(v<0)continue;p.nRem--;hitBy=o;victim=v;abil=UU(s,610,s.turn,extra)<.12;double z=UU(s,611,s.turn,extra);code=z<.62?1:z<.9?2:3;}}
 int vid=victim>=0?s.c[victim].id:0;bool vtok=victim>=0&&(s.c[victim].fl&TOK); if(hitBy>=0)LOG("    opponent %d aims removal at %s\n",hitBy,K[vid].name);
 if(cmdIdx(s)>=0||s.fire>0)window(s,false); if(s.won||s.dead){s.inCombat=false;return;}
 if(hitBy>=0){int v=-1;for(int i=0;i<s.nc;i++)if(s.c[i].id==vid&&((s.c[i].fl&TOK)!=0)==vtok)v=i;if(v>=0&&!hexed(s,v)){Threat t{TH_SPOT,abil,false,false,code,100+v,hitBy};if(!protect(s,t,myVal(s,v))){for(int it=0;it<30&&!s.won&&!s.dead;it++){if(tryWin(s))continue;if(!step(s,.05,true))break;}if(s.won||s.dead){s.inCombat=false;return;}v=-1;for(int i=0;i<s.nc;i++)if(s.c[i].id==vid&&((s.c[i].fl&TOK)!=0)==vtok)v=i;if(v>=0&&!hexed(s,v))loseCr(s,v,code);}}}
 // blocks
 emptyPool(s,false);
 for(int o=0;o<3;o++){Opp&p=s.o[o];if(p.dead)continue;bool used[22]={0};int tot=0;for(int i=0;i<s.nc;i++)if((s.c[i].fl&ATT)&&s.c[i].def==o)tot+=std::max(0,stats(s,i).p);bool danger=tot>=p.life;
  for(int i=0;i<s.nc;i++){Cr&a=s.c[i];if(!(a.fl&ATT)||a.def!=o||a.nb)continue;St st=stats(s,i);if(st.p<=0)continue;bool cm=a.id==AZULA&&!(a.fl&TOK);bool dg=danger||(cm&&p.cmdDmg+st.p>=21);int cand[22],n=0;for(int q=0;q<p.n;q++)if(!used[q]&&canBlk(p.c[q],st.kw)&&!(a.id==LYDIA&&p.c[q].p>=3))cand[n++]=q;if(!n)continue;std::sort(cand,cand+n,[&](int x,int y){return p.c[x].p>p.c[y].p;});
   double will=UU(s,620+o,s.turn,extra*40+i); if(!dg&&will>p.blockP)continue; int bl[3],nb=0;
   int safe=-1;for(int q=0;q<n;q++){Oc&b=p.c[cand[q]];if(b.t>st.p&&(b.p>=st.t||safe<0||b.p>p.c[safe].p))safe=cand[q];} if(safe>=0){bl[nb++]=safe;if(p.c[safe].p<st.t&&n>1)for(int q=0;q<n&&nb<3;q++)if(cand[q]!=safe&&p.c[cand[q]].p+p.c[safe].p>=st.t&&oval(p.c[cand[q]])<myVal(s,i)){bl[nb++]=cand[q];break;}}
   else{int sum=0;for(int q=0;q<n&&nb<3&&sum<st.t;q++){bl[nb++]=cand[q];sum+=p.c[cand[q]].p;}if(sum<st.t||(nb==1&&oval(p.c[bl[0]])>myVal(s,i)+1)){nb=0;if(dg)bl[nb++]=cand[n-1];else if((p.c[cand[n-1]].f&OTOK)&&n>=4&&will<p.blockP*.4)bl[nb++]=cand[n-1];}}
   for(int q=0;q<nb;q++){a.b[q]=(i8)bl[q];used[bl[q]]=true;}a.nb=(i8)nb;if(nb)LOG("    %s is blocked by %d\n",K[a.id].name,nb);}}
 if(cmdIdx(s)>=0&&(s.c[cmdIdx(s)].fl&ATT))saveFromBlock(s,0);
 // the kill with pumps, when it is there after blocks
 {int o=cmdIdx(s)>=0&&(s.c[cmdIdx(s)].fl&ATT)?s.c[cmdIdx(s)].def:-1;for(int it=0;it<8&&o>=0&&!s.won&&!s.dead;it++){PumpPlan P;if(cmdIdx(s)<0||!hasPump(s)||!pumpPlan(s,o,P)||!P.n)break;if(!it)LOG("    lethal pump on opponent %d\n",o);int x=P.seq[0];pay(s,effCost(s,x));takeHand(s,x);castSpell(s,x,0,0,0,false,0);}
  // no kill: Unleash Fury with firebending mana only when the damage is worth the card (the scale of Comet Storm; more when the next hit then kills)
  int v=cmdIdx(s);if(o>=0&&v>=0&&!s.won&&!s.dead&&!s.o[o].dead&&inHand(s,FURY)&&mayCast(s)&&!s.c[v].nb&&!(s.c[v].fl&USED)){Cost c=effCost(s,FURY);int k=1+nAz(s),pw=stats(s,v).p,f=std::min(120,pw<<k);if(f<std::min<int>(21-s.o[o].cmdDmg,s.o[o].life)&&can(s,c)&&fireUse(s,c)>=c.tot()-.01){bool nx=s.o[o].cmdDmg+f+pw>=21||s.o[o].life-f<=pw;double g=(nx?.45:.3)*(f-pw)+k*mageV(s);if(g*G.sc[FURY]*G.tune[FURY]>cv(s,FURY)+G.par.pp[1]){pay(s,c);takeHand(s,FURY);castSpell(s,FURY,0,0,0,false,0);}}}}
 if(!s.won&&!s.dead)window(s,true); if(s.won||s.dead){s.inCombat=false;return;}
 // damage
 emptyPool(s,false);
 bool hitP[3]={0,0,0};bool cmdHit=false;int nh=0;
 for(int i=s.nc-1;i>=0;i--){if(i>=s.nc)continue;Cr a=s.c[i];if(!(a.fl&ATT))continue;St st=stats(s,i);Opp&p=s.o[a.def];if(p.dead||st.p<=0)continue;int dm=0;bool blocked=a.nb>0||(a.fl&USED);bool died=false;if(a.nb)s.dmgCr=true;
  if(!blocked)dm=st.p;else{int rem=st.p;int in=0;bool fsKill=false;int ks[3],nk=0;for(int q=0;q<a.nb;q++){Oc&b=p.c[a.b[q]];int l=(st.kw&DT)?1:b.t;if(rem>=l){rem-=l;ks[nk++]=a.b[q];}}for(int q=0;q<a.nb;q++){bool k2=false;for(int z=0;z<nk;z++)k2|=ks[z]==a.b[q];if((st.kw&FS)&&k2){fsKill=true;continue;}in+=p.c[a.b[q]].p;}(void)fsKill;if(st.kw&TRM)dm=rem;if(in>=st.t)died=true;std::sort(ks,ks+nk,[](int x,int y){return x>y;});
    for(int z=0;z<nk;z++)rmOpp(s,a.def,ks[z],1);}
  if(st.kw&LL)s.life+=st.p;
  if(dm>0){p.life-=dm;s.lostLife=true;hitP[a.def]=true;nh++;bool cm=a.id==AZULA&&!(a.fl&TOK);if(cm){p.cmdDmg+=dm;cmdHit=true;}LOG("    %s deals %d to opponent %d (life %d)\n",K[a.id].name,dm,a.def,p.life);if(permIdx(s,PIRACY)>=0)draw(s,1);{int q=permIdx(s,WASC);if(q>=0){s.p[q].ctr++;if(s.p[q].ctr>=4)draw(s,1);}}if(a.eq&EGA){draw(s,1);discardWorst(s);}if(s.monarch==a.def+1)s.monarch=0;oppCheck(s,a.def);if(s.won){s.inCombat=false;return;}}
  if(died){int v=-1;for(int q=0;q<s.nc;q++)if(s.c[q].id==a.id&&s.c[q].fl==s.c[i].fl&&q==i)v=q;if(v>=0){if(v==cmdIdx(s)&&inHand(s,MALICE)&&can(s,effCost(s,MALICE))){pay(s,effCost(s,MALICE));takeHand(s,MALICE);toGy(s,MALICE);s.c[v].fl=(s.c[v].fl&~ATT)|TAP;s.c[v].ctr++;s.c[v].eq=0;s.c[v].nb=0;LOG("    Undying Malice returns her\n");}else loseCr(s,v,1);}} if(s.dead)return; }
 for(int o=0;o<3;o++)if(hitP[o]&&permIdx(s,SIEGE)>=0&&s.siege==1)draw(s,1); s.cmdHit|=cmdHit;(void)nh;
 if(s.lostLife&&s.nt>0&&!s.thxOpen){s.thxOpen=true;for(int i=0;i<s.nt&&s.nh<120;i++)s.hand[s.nh++]=s.thx[i];if(cmdIdx(s)>=0&&(s.c[cmdIdx(s)].fl&ATT))window(s,true);}
 if(s.won||s.dead){s.inCombat=false;return;}
 for(int i=0;i<s.nc;i++)s.c[i].fl&=~ATT; emptyPool(s,true); s.inCombat=false;s.combats++; }
// ---------------- our turn
static void myTurn(State&s){ if(s.dead||s.won)return; LOG("--- turn %d  life %d  hand %d  lands %d  opponents %d/%d/%d\n",s.turn,s.life,s.nh,s.ln,s.o[0].life,s.o[1].life,s.o[2].life);if(VERB&&TRACEOK){printf("    hand:");for(int i=0;i<s.nh;i++)printf(" %s;",K[s.hand[i]].name);printf("\n    board:");for(int i=0;i<s.nc;i++)printf(" %s%s;",K[s.c[i].id].name,(s.c[i].fl&TOK)?"*":"");for(int i=0;i<s.np;i++)printf(" %s;",K[s.p[i].id].name);printf(" treasures %d\n",s.treas);}
 eot(s);for(int i=0;i<s.ln;i++)s.l[i].tap=0;for(int i=0;i<s.np;i++)s.p[i].tap=0;bool alarm=permIdx(s,ALARM)>=0;for(int i=0;i<s.nc;i++){Cr&c=s.c[i];if(!alarm&&!(c.id==LWAX&&c.ctr==1&&cmdIdx(s)>=0))c.fl&=~TAP;c.fl&=~(SICK|ATT|USED);c.pp=c.pt=0;if(c.id==CRAWLER&&c.ctr<20){if(manaTotal(s)<12)c.ctr++;}}
 s.dmgCr=false;s.revd=false;s.landPlayed=false;s.landfalls=0;s.lostLife=false;s.cmdHit=false;s.nCast=0;s.nDraw=0;s.nDt=0;s.revolt=false;s.keepRed=false;s.combats=0;s.fire=0;s.inCombat=false;s.post=false;s.cdef=-1;
 if(permIdx(s,THEATER)>=0&&s.nl){int sl=s.lib[--s.nl];touch(s,sl);if(s.nt<58)s.thx[s.nt++]=G.deck[sl];LOG("  Theater exiles %s\n",K[G.deck[sl]].name);}
 draw(s,1);if(s.dead)return;auto skull=[&](){if(permIdx(s,SKULL)>=0&&s.nl&&historic(G.deck[s.lib[s.nl-1]])&&!is(G.deck[s.lib[s.nl-1]],LAND)&&effCost(s,G.deck[s.lib[s.nl-1]]).tot()<=manaAvail(s)){int sl=s.lib[--s.nl];touch(s,sl);toHand(s,G.deck[sl]);LOG("  Crystal Skull offers %s\n",K[G.deck[sl]].name);}};skull(); if(permIdx(s,BAUBLE)>=0){int i=permIdx(s,BAUBLE);rmAt(s.p,s.np,i);toGy(s,BAUBLE);draw(s,1);s.revolt=true;}
 if(permIdx(s,PTALIS)>=0)s.life++;
 if(int q=crCnt(s,CORETAP)){int i=permIdx(s,CHALICE);if(i>=0)s.p[i].ctr=(i8)std::min(12,s.p[i].ctr+q);}
 if(int q=crCnt(s,OVERSEER))for(int i=0;i<s.nc;i++)if(is(s.c[i].id,ART))s.c[i].ctr=(i8)std::min(60,s.c[i].ctr+q);
 if(permIdx(s,BMC)>=0){if(s.life>8){s.treas++;s.life--;artIn(s,1);if(s.won)return;}if(s.life>12){draw(s,1);s.life-=2;}if(s.life>27){addCr(s,T_MERC,true);s.life-=3;}}
 for(int i=0;i<s.nc;i++)if(s.c[i].id==THERMO&&!(s.c[i].fl&TAP)){} // it pings with every spell (castTriggers) and once more here
 for(int i=0;i<s.nc;i++)if(s.c[i].id==THERMO)pingAll(s,1); if(s.won)return;
 {int i=permIdx(s,NARSET);if(i>=0&&s.p[i].ctr>=2){s.p[i].ctr-=2;lookPick(s,4,1,true,[](int x){return !is(x,CR|LAND);});if(s.p[i].ctr<=0){rmAt(s.p,s.np,i);toGy(s,NARSET);}}}
 if(s.lostLife&&s.nt>0&&!s.thxOpen){s.thxOpen=true;for(int i=0;i<s.nt&&s.nh<120;i++)s.hand[s.nh++]=s.thx[i];}
 playLand(s); mainCombos(s); if(s.won||s.dead)return; s.pm1=cmdIdx(s)>=0;
 for(int it=0;it<25&&!s.won&&!s.dead;it++){if(it)skull();bool sick;bool r=azReady(s,sick);bool wa=r&&!sick;if(!s.landPlayed)playLand(s);int nar0=permIdx(s,NARSET);if(!buyOne(s,true,wa))break;if(nar0<0&&permIdx(s,NARSET)>=0){int i=permIdx(s,NARSET);s.p[i].ctr-=2;lookPick(s,4,1,true,[](int x){return !is(x,CR|LAND);});}mainCombos(s);} if(s.won||s.dead)return; if(!s.landPlayed)playLand(s);
 s.pm1=false; int lf=s.landfalls; combat(s,0); if(s.won||s.dead)return;
 // extra combats
 int ex=0,god=0; {int g=crIdx(s,GODO);if(g>=0&&(s.c[g].fl&TAP)&&s.combats>0)god=ex=1;} if(crIdx(s,MORAUG)>=0)ex+=lf; for(int e=0;e<ex&&e<3&&!s.won&&!s.dead;e++){for(int i=0;i<s.nc;i++)if(e>=god||s.c[i].id==GODO)s.c[i].fl&=~TAP;combat(s,1+e);} // Godo untaps only himself, Moraug everything
 if(s.won||s.dead)return; emptyPool(s,false); if(!s.landPlayed)playLand(s); mainCombos(s); if(s.won||s.dead)return;
 if(inHand(s,OVERP)&&s.combats>0){bool alt=s.cmdHit;Cost c=effCost(s,OVERP,0,0,alt);int a=cmdIdx(s);double x=0;if(a>=0&&can(s,c)){Mute mu_;State t=s;if(pay(t,c)){for(int i=0;i<t.nc;i++)t.c[i].fl&=~TAP;WE w;wePrep(t,w,1+lwz(t));x=weRun(t,w);for(int j=0;j<3;j++)if(!t.o[j].dead&&(t.o[j].cmdDmg+stats(t,a).p>=21||t.o[j].life<=stats(t,a).p))x+=4;}}if(a>=0&&(s.c[a].fl&TAP)&&can(s,c)&&x*G.sc[OVERP]*G.tune[OVERP]>5){pay(s,c);takeHand(s,OVERP);if(castSpell(s,OVERP,0,0,0,alt,0)){for(int i=0;i<s.nc;i++)s.c[i].fl&=~TAP;combat(s,4);if(s.won||s.dead)return;emptyPool(s,false);}}}
 for(int it=0;it<25&&!s.won&&!s.dead;it++){int nar0=permIdx(s,NARSET);if(!buyOne(s,false,false))break;if(!s.landPlayed)playLand(s);if(nar0<0&&permIdx(s,NARSET)>=0){int i=permIdx(s,NARSET);s.p[i].ctr-=2;lookPick(s,4,1,true,[](int x){return !is(x,CR|LAND);});}mainCombos(s);} if(s.won||s.dead)return;
 if(s.thxOpen){for(int i=s.nt-1;i>=0;i--){int id=s.thx[i];if(inHand(s,id))takeHand(s,id);else rmAt(s.thx,s.nt,i);}s.thxOpen=false;}
 for(int i=s.npl-1;i>=0;i--){int id=s.ply[i];if(!inHand(s,id)){rmAt(s.ply,s.npl,i);continue;}if(s.plyT[i]<=s.turn){takeHand(s,id);LOG("  the chance to play %s ends\n",K[id].name);rmAt(s.ply,s.npl,i);}}
 emptyPool(s,false); {int k=crIdx(s,KNIGHT);if(k>=0&&!(s.c[k].fl&(TAP|SICK))&&s.nCast>=2){s.c[k].fl|=TAP;addCr(s,T_BODY,true);}}
 if(s.lostLife)for(int i=0;i<s.nc;i++)if(s.c[i].id==LION){s.c[i].ctr++;draw(s,1);} if(s.monarch==0)draw(s,1); if(crIdx(s,LYDIA)>=0&&(s.c[crIdx(s,LYDIA)].fl&TAP))scry1(s,true);
 for(;;){int h=s.nh;if(s.npl)for(int i=0;i<s.nh;i++)h-=exiled(s,s.hand[i]);if(h<=7)break;discardWorst(s);} eot(s); }
