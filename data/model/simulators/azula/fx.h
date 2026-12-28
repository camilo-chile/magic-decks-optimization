#pragma once
#include "play.h"
// ---------------- library helpers
static thread_local bool TUT=false; // the pilot looked into the library: the pairing shortcut is off for this game
template<class F> static int bestLib(const State&s,F ok,double*val=nullptr){TUT=true;int b=0;double bv=-1e9;bool seen[NCARD]={0};for(int i=0;i<s.nl;i++){int id=G.deck[s.lib[i]];if(seen[id]||!ok(id))continue;seen[id]=true;double v=cv(s,id);if(v>bv){bv=v;b=id;}}if(val)*val=b?bv:0;return b;}
static bool isFin(int id){return id==COMET||id==EDOM||id==KCMD||id==LSTRIKE||id==VOLT;} // not Neonate's Rush: each point of damage draws a card
static bool isDrawI(int id){switch(id){case OPT:case CONSIDER:case BRAINST:case THIRST:case BIGSCORE:case THRILL:case FOF:case PULL:case ABANDON:case EXPEDITE:case FISTS:case CRESC:case ENERGY:case NEONATE:case AUGURY:case ESCDET:case SOLSTICE:case TEACH:case FSEARCH:case MIRRODIN:return true;}return false;}
// how many cards a spell can draw when it is cast without end: these two need a legal target for each card
static int digs(const State&s,int id){if(id!=ESCDET&&id!=NEONATE)return 99;int n=0;for(int j=0;j<3;j++)if(!s.o[j].dead)for(int i=0;i<s.o[j].n;i++)if(!(s.o[j].c[i].f&OHEX))n+=id==ESCDET?1:s.o[j].c[i].t;for(int i=0;i<s.nc;i++)if(s.c[i].id!=AZULA)n+=id==ESCDET?1:std::max(0,stats(s,i).t);return n;}
static bool digger(const State&s,int id){return isDrawI(id)&&2*digs(s,id)>=s.nl;}
static bool flashy(int id){return is(id,INS|FLASH);}
static void lookPick(State&s,int n,int take,bool toBottom,bool(*ok)(int)){int m=std::min(n,s.nl);u8 t[100];for(int i=0;i<m;i++){t[i]=s.lib[--s.nl];touch(s,t[i]);}for(int k=0;k<take;k++){int b=-1;double bv=-1e9;for(int i=0;i<m;i++){int id=G.deck[t[i]];if(!ok(id))continue;double v=cv(s,id);if(v>bv){bv=v;b=i;}}if(b<0)break;LOG("        takes %s\n",K[G.deck[t[b]]].name);toHand(s,G.deck[t[b]]);rmAt(t,m,b);}
 for(int i=0;i<m;i++){if(toBottom)putBottom(s,t[i]);else toGy(s,G.deck[t[i]]);}}
// Ponder: the three cards go back on top, best first, or the library is shuffled when they are worse than three random cards; then one card is drawn
static void ponder(State&s){int m=std::min(3,s.nl);u8 t[3];double v[3];for(int i=0;i<m;i++){t[i]=s.lib[s.nl-1-i];touch(s,t[i]);v[i]=cv(s,G.deck[t[i]]);}for(int i=0;i<m;i++)for(int j=i+1;j<m;j++)if(v[j]>v[i]){std::swap(v[i],v[j]);std::swap(t[i],t[j]);}
 TUT=true;double a=0;for(int i=0;i<s.nl;i++)a+=cv(s,G.deck[s.lib[i]]);a/=std::max(1,s.nl);if(m==3&&v[0]+.6*(v[1]+v[2])<2.2*a){shuffleLib(s);LOG("        Ponder shuffles\n");}else for(int i=0;i<m;i++)s.lib[s.nl-1-i]=t[i];draw(s,1);}
static void exilePlay(State&s,int id,int until){if(s.npl<24&&s.nh<120){s.ply[s.npl]=(cid)id;s.plyT[s.npl++]=(i8)until;s.hand[s.nh++]=(cid)id;}}
static double avgHand(const State&s){return s.nh>=9?1.6:s.nh>=7?2.4:3.0;}
static void scry1(State&s,bool gy){if(!s.nl)return;int sl=s.lib[s.nl-1];touch(s,sl);double v=cv(s,G.deck[sl]);if(gy)for(int i=0;i<s.nc;i++)if(s.c[i].id==SPYBUG)s.c[i].ctr++;if(v<2.3){s.nl--;if(gy)toGy(s,G.deck[sl]);else putBottom(s,sl);LOG("        %s %s\n",gy?"surveils away":"bottoms",K[G.deck[sl]].name);}}
static void scryN(State&s,int n,bool gy){if(gy)for(int i=0;i<s.nc;i++)if(s.c[i].id==SPYBUG)s.c[i].ctr++;u8 t[4],kp[4];int m=std::min(std::min(n,4),s.nl),k=0;for(int i=0;i<m;i++){t[i]=s.lib[--s.nl];touch(s,t[i]);}for(int i=0;i<m;i++){int id=G.deck[t[i]];if(cv(s,id)<2.3){if(gy)toGy(s,id);else putBottom(s,t[i]);LOG("        %s %s\n",gy?"surveils away":"bottoms",K[id].name);}else kp[k++]=t[i];}for(int i=0;i<k;i++)for(int j=i+1;j<k;j++)if(cv(s,G.deck[kp[j]])>cv(s,G.deck[kp[i]]))std::swap(kp[i],kp[j]);for(int i=k-1;i>=0;i--)s.lib[s.nl++]=kp[i];}
static int bodyTarget(const State&s){int b=-1;double v=0;for(int i=0;i<s.nc;i++){double x=myVal(s,i);if(x>v){v=x;b=i;}}return b;}
static bool artFodder(const State&s,int*idx=nullptr){int b=-1;double v=3.0;for(int i=0;i<s.nh;i++)if(is(s.hand[i],ART)){double x=cv(s,s.hand[i]);if(x<v){v=x;b=i;}}if(idx)*idx=b;return b>=0;}
static double drawV(const State&s){if(s.nl<8)return -2;return avgHand(s);}
// magecraft: what one more cast or copy of an instant or sorcery gives with Archmage Emeritus and Storm-Kiln Artist in play
static double mageV(const State&s){int a=crCnt(s,ARCH),k=crCnt(s,SKA);return (a?a*std::max(0.0,drawV(s)):0)+1.2*k;}
// Cursed Recording: the seventh counter costs 20 life
static double recPen(const State&s,int id,int n){if(!spellIS(id))return 0;int r=permIdx(s,RECORD);if(r<0||s.p[r].ctr+n<7)return 0;return s.life>30?8:s.life>20?14:1000;}
static bool isShield(int id);static bool shieldRes(const State&s,Cost&out);
// mana we could still use: cost of the proactive cards in hand minus what is available
static int demand(const State&s,int skip){int d=0;for(int i=0;i<s.nh;i++){int id=s.hand[i];if(id==skip||is(id,LAND))continue;if(id==SWAN||id==NEGATE||id==LEAK||id==PIERCE||id==QUENCH||id==REDIRECT||id==RLIGHT||id==SWAT||id==MISCHIEF||id==OCTO||id==NREV)continue;if(K[id].hasX)d+=6;else if(is(id,CR|ART|ENC|SOR|PW)&&!is(id,FLASH)&&!s.inCombat)d+=K[id].mv;else if(is(id,INS|FLASH))d+=K[id].mv;else d+=K[id].mv;}return std::max(0,d-manaAvail(s));}
static double tutorGain(const State&s,int mode,int k){double t=0;int first=0;auto f=[&](int id){return id!=first&&(mode==0?flashy(id):mode==1?spellIS(id):mode==2?K[id].mv==2:mode==3?is(id,ART):true);};double v;first=bestLib(s,f,&v);if(!first)return 0;t=std::max(2.5,v);if(k>1){int b=bestLib(s,f,&v);if(b)t+=std::max(2.0,v*.9);}return t;}
struct CometPlan{double v;int X,kick;};
static CometPlan cometPlan(const State&s,int k){CometPlan b{0,0,0};int al=0;int lf[3];for(int j=0;j<3;j++)if(!s.o[j].dead)lf[al++]=s.o[j].life;std::sort(lf,lf+al);for(int q=0;q<al;q++){int x=maxX(s,COMET,q);if(x<=0)continue;double v=0;int kills=0;for(int j=0;j<=q;j++){if(k*x>=lf[j]){v+=15+.1*lf[j];kills++;}else v+=.3*k*x;}if(kills==al)v+=100;if(v>b.v)b={v,x,q};}return b;}
// ---------------- enters the battlefield
static void etb(State&s,int id,int ci,bool tok){ switch(id){
 case GEARHULK:{int b=0;double bv=.8;int k=1+(s.inCombat?nAz(s):0);for(int i=0;i<s.ng;i++){int x=s.gy[i];if(!is(x,INS)||K[x].hasX||!canExtra(s,x)||locked(s))continue;double v=gain(s,x,k,0);if(v>bv){bv=v;b=x;}}if(b){LOG("      Gearhulk casts %s\n",K[b].name);gyTake(s,b);payExtra(s,b);castSpell(s,b,1,0,0,false,0);}break;}
 case RAVEN:ravenExile(s,ci);break;
 case VENSER:remBest(s,VENSER);break;
 case HERALD:{int o=s.cdef;int b=-1;double v=0;for(int j=0;j<3;j++){if(s.o[j].dead||(s.inCombat&&j!=o))continue;for(int i=0;i<s.o[j].n;i++)if(!(s.o[j].c[i].f&OTAP)&&s.o[j].c[i].p>v){v=s.o[j].c[i].p;b=i;o=j;}}if(b>=0)s.o[o].c[b].f|=OTAP;break;}
 case TYLEE:{int bo=-1,bi=-1;double v=0;for(int j=0;j<3;j++)if(!s.o[j].dead)for(int i=0;i<s.o[j].n;i++){Oc&c=s.o[j].c[i];if(c.f&(OSTUN|OHEX))continue;double x=oval(c);if(x>v){v=x;bo=j;bi=i;}}for(int j=0;j<3;j++)for(int i=0;i<s.o[j].n;i++)s.o[j].c[i].f&=~OSTUN;if(bo>=0)s.o[bo].c[bi].f|=OTAP|OSTUN;break;}
 case EVIE:if(libTake(s,JACOB)){toHand(s,JACOB);shuffleLib(s);}break;case JACOB:if(libTake(s,EVIE)){toHand(s,EVIE);shuffleLib(s);}break;
 case LOLI:{int b=bestLib(s,[](int x){return is(x,LES)||x==OZAI||x==AZHUNT||x==ZUKOX||x==ZUKOAH;});if(b){libTake(s,b);toHand(s,b);shuffleLib(s);LOG("        finds %s\n",K[b].name);}break;}
 case LINV:{int b=bestLib(s,[](int x){return is(x,ART);});if(b){bool as=crIdx(s,ROYAL)>=0||crIdx(s,THORN)>=0||crIdx(s,HARLEQ)>=0||crIdx(s,EVIE)>=0||crIdx(s,JACOB)>=0||crIdx(s,LYDIA)>=0||crIdx(s,ADEWALE)>=0||crIdx(s,RAVEN)>=0||crIdx(s,HBLADE)>=0||crIdx(s,ORVAR)>=0;libTake(s,b);shuffleLib(s);if(as)toHand(s,b);else putTop(s,b);LOG("        finds %s\n",K[b].name);}break;}
 case TROPHY:{int b=bestLib(s,[](int x){return is(x,ART)&&K[x].mv==3;});if(b){libTake(s,b);toHand(s,b);shuffleLib(s);}break;}
 case BARRIERB:scry1(s,true);break;case YARCH:{int w=worst(s);if(w>=0&&cv(s,s.hand[w])<1.6&&s.nl>4){discardWorst(s);draw(s,1);}break;}
 case SKATE:for(int i=0;i<s.np;i++){int x=s.p[i].id;if(x==CHALICE||x==TOME||x==PRISM||x==INSIGHT||x==NARSET||x==FASC||x==WASC)s.p[i].ctr=(i8)std::min(60,2*s.p[i].ctr);}for(int i=0;i<s.nc;i++)if(s.c[i].ctr>0)s.c[i].ctr=(i8)std::min(60,2*s.c[i].ctr);break;
 case SKAAB:{for(int q=0;q<2&&s.nl>6;q++){int sl=s.lib[--s.nl];touch(s,sl);toGy(s,G.deck[sl]);}int b=0;double bv=1.5;for(int g=0;g<s.ng;g++)if(spellIS(s.gy[g])){double v=cv(s,s.gy[g]);if(v>bv){bv=v;b=s.gy[g];}}if(b){gyTake(s,b);putTop(s,b);LOG("        puts %s on top\n",K[b].name);}break;}
 case HARLEQ:draw(s,1);s.life--;break;case THORN:s.monarch=0;break;
 case SOLEMN:{int bs[3]={ISLAND,SWAMP,MOUNTAIN};u8 hv=coloursHave(s);int b=0;for(int x:bs)if(inLib(s,x)&&(!b||!(hv&L[x].mask)))b=x;if(b){libTake(s,b);shuffleLib(s);if(s.ln<30)s.l[s.ln++]={(cid)b,1,L[b].mask};s.landfalls++;}break;}
 case GODO:if(!tok||true){int b=libTake(s,HELMH)?HELMH:0;if(!b&&permIdx(s,HELMH)<0)for(int x:{BOOTS,CHELM,CLOAK,GLAM})if(libTake(s,x)){b=x;break;}if(b){if(s.np<35)s.p[s.np++]={(cid)b,0,0};artIn(s,1);LOG("        Godo fetches %s\n",K[b].name);shuffleLib(s);}}break;
 case KOH:{int bo=-1,bi=-1;double v=0;for(int j=0;j<3;j++)if(!s.o[j].dead)for(int i=0;i<s.o[j].n;i++){double x=oval(s.o[j].c[i]);if(x>v&&!(s.o[j].c[i].f&OHEX)){v=x;bo=j;bi=i;}}if(bo>=0)rmOpp(s,bo,bi,2);break;}
 case ADEWALE:lookPick(s,6,1,true,[](int x){return x==EVIE||x==JACOB||x==LYDIA||x==HARLEQ||x==THORN||x==ROYAL||x==MALCOLM||x==RAVEN||x==HBLADE;});break;
 case DUAL:break;case THOUGHTM:draw(s,2);break;
 case DEADEYE:{int c=cmdIdx(s);if(c>=0&&ci>=0){s.c[c].fl|=PAIR;s.c[ci].fl|=PAIR;}break;}
 case METAMORPH:break;} }
static void enterPerm(State&s,int id,bool tok,int kick){ if(s.dead||s.won)return;if(is(id,ART))artIn(s,1);if(s.won)return;
 if(is(id,CR)){int as=id;if(id==METAMORPH){as=0;double v=2;for(int i=0;i<s.nc;i++)if(!is(s.c[i].id,LEG)&&K[s.c[i].id].val>v){v=K[s.c[i].id].val;as=s.c[i].id;}if(!as)as=T_BODY;tok=true;}
  bool dup=is(as,LEG)&&crIdx(s,as)>=0; int ci=addCr(s,as,tok); etb(s,as,ci,tok); if(dup)for(int i=s.nc-1;i>=0;i--)if(s.c[i].id==as&&!(s.c[i].fl&HERO)&&((s.c[i].fl&TOK)||!tok)){Cr c=s.c[i];rmAt(s.c,s.nc,i);if(!(c.fl&TOK))toGy(s,c.id);break;} return;}
 if(is(id,AURA)){remBest(s,id);if(!tok)toGy(s,id);return;}
 if(is(id,LEG)&&permIdx(s,id)>=0){if(!tok)toGy(s,id);return;}
 if(id==REVEZIO){for(int i=0;i<1;i++){int bo=-1,bi=-1;double v=0;for(int j=0;j<3;j++)if(!s.o[j].dead)for(int q=0;q<s.o[j].n;q++){Oc&c=s.o[j].c[q];if((c.f&OTAP)&&!(c.f&OHEX)&&oval(c)>v){v=oval(c);bo=j;bi=q;}}if(bo>=0)rmOpp(s,bo,bi,1);}int b=0;for(int g=0;g<s.ng;g++){int x=s.gy[g];if((x==EVIE||x==JACOB||x==LYDIA||x==HARLEQ||x==THORN||x==ROYAL||x==ADEWALE||x==RAVEN)&&(!b||K[x].val>K[b].val))b=x;}if(b){gyTake(s,b);int q=addCr(s,b,false);if(q>=0)s.c[q].ctr++;etb(s,b,q,false);}if(!tok)toGy(s,id);return;}
 if(s.np>=35)return; Pm p{(cid)id,0,0}; if(id==CHALICE)p.ctr=(i8)kick;if(id==PRISM)p.ctr=2;if(id==TOME)p.ctr=1;if(id==SYLEX)p.tap=1;if(id==NARSET)p.ctr=5; s.p[s.np++]=p;
 switch(id){case FOOTB:{int c=cmdIdx(s);if(c<0)c=bodyTarget(s);if(c>=0){attach(s,EF,c);s.c[c].fl|=TFS;}break;}case GLIDER:{int c=cmdIdx(s);if(c>=0)attach(s,EGL,c);break;}
  case GAUNT:{int c=cmdIdx(s);if(c>=0)attach(s,EGA,c);int o=-1;for(int j=0;j<3;j++)if(!s.o[j].dead&&(o<0||s.o[j].n>s.o[o].n))o=j;if(o>=0){for(int i=0;i<s.o[o].n;i++)s.o[o].c[i].f|=OTAP;s.cdef=o;}break;}
  case FLASK:case CRYOGEN:draw(s,1);break;case METEOR:{double e=engVal(s,true),f=engVal(s,false);Tg q[70];int n=targets(s,METEOR,0,q);if(std::max(e,f)>0&&(!n||std::max(e,f)>q[0].v)){int o=0;engVal(s,e>=f,&o);killEng(s,o,e>=f);}else if(n)remBest(s,METEOR);break;}case SKULL:break;
  case SIEGE:{int c=cmdIdx(s);bool haste=permIdx(s,BOOTS)>=0||permIdx(s,CLOAK)>=0||permIdx(s,FOOTB)>=0||inHand(s,BOOTS);s.siege=haste&&c>=0?1:2;break;}
  case FASC:addCr(s,T_SOLDIER,true);break;case SGLANT:break;
  case ACCESS:{int bo=-1,bi=-1;double v=0;for(int j=0;j<3;j++)if(!s.o[j].dead)for(int i=0;i<s.o[j].n;i++){Oc&c=s.o[j].c[i];if(c.t<=6&&!(c.f&OHEX)&&oval(c)>v){v=oval(c);bo=j;bi=i;}}if(bo>=0){s.life+=6-s.o[bo].c[bi].t;rmOpp(s,bo,bi,1);}break;}
  case REVEZIO:{int bo=-1,bi=-1;double v=0;for(int j=0;j<3;j++)if(!s.o[j].dead)for(int i=0;i<s.o[j].n;i++){Oc&c=s.o[j].c[i];if((c.f&OTAP)&&!(c.f&OHEX)&&oval(c)>v){v=oval(c);bo=j;bi=i;}}if(bo>=0)rmOpp(s,bo,bi,1);break;}
  case NARSET:s.narL=5;break;} }
// ---------------- one resolution of an instant or sorcery
static void warpIn(State&s,int o){Opp&p=s.o[o];double u=UU(s,770,s.turn,s.rc++);if(u<.30){int q=s.turn<=5?3:4;if(p.n<20)p.c[p.n++]={(i8)q,(i8)q,(i8)q,(u16)(OSICK|(u<.06?OENG:0))};LOG("        a creature comes for it\n");}else if(u<.36)p.engA++;else if(u<.40)p.engE++;} // the revealed card: a creature 30 %, another useful permanent 10 %, a land or nothing the rest
static int galeT(const State&s,Tg*q){int n=0;for(int a=0;a<3;a++){const Opp&p=s.o[a];if(p.dead)continue;for(int i=0;i<p.n;i++)if(!(p.c[i].f&(OHEX|OWARD)))q[n++]={(p.c[i].f&OTOK)?1.0:.55*oval(p.c[i])+.3,a,i,3};double l=.5*std::min(9.0,G.par.pp[23]),e=.5*(G.par.pp[20]+.15*s.turn);auto ad=[&](int c,double v,int k){for(;c>0&&n<84;c--)q[n++]={v,a,k,3};};ad(p.lkA,l,-1);ad(p.engA,e,-2);ad(p.lkE,l,-3);ad(p.engE,e,-4);}std::sort(q,q+n,[](const Tg&a,const Tg&b){return a.v>b.v||(a.v==b.v&&(a.o<b.o||(a.o==b.o&&a.i<b.i)));});return n;}
static void resolve1(State&s,int id,int X,int idx,int k){ if(s.won||s.dead)return; Tg t[70];(void)t; bool cb=s.inCombat; int ci=cmdIdx(s);
 switch(id){
 case BRAINST:draw(s,3);for(int j=0;j<2&&s.nh>0;j++){int w=worst(s);if(w<0)break;int x=s.hand[w];rmAt(s.hand,s.nh,w);putTop(s,x);}break;
 case OPT:scry1(s,false);draw(s,1);break;case CONSIDER:scry1(s,true);draw(s,1);break;case AUGURY:lookPick(s,3,1,true,[](int){return true;});break;
 case THIRST:{draw(s,3);int f;if(artFodder(s,&f)){toGy(s,s.hand[f]);rmAt(s.hand,s.nh,f);}else{discardWorst(s);discardWorst(s);}break;}
 case FSEARCH:draw(s,2);discardWorst(s);discardWorst(s);untapLands(s,3,cb||demand(s,0)>0);break;
 case SNAP:if(remBest(s,SNAP))untapLands(s,2,cb);break;
 case TURN:{bool defend=X==1;if(!defend)untapLands(s,30,cb);else{int o=s.cdef;if(idx>0&&k>1){double v=0;for(int j=0;j<3;j++)if(j!=s.cdef&&!s.o[j].dead){double x=0;for(int i=0;i<s.o[j].n;i++)x+=s.o[j].c[i].p;if(x>v){v=x;o=j;}}}if(o>=0)for(int i=0;i<s.o[o].n;i++)s.o[o].c[i].f|=OTAP;}break;}
 case THRILL:draw(s,2);break;case BIGSCORE:draw(s,2);s.treas+=2;artIn(s,2);break;
 case ABANDON:if(s.nh>0){discardWorst(s);draw(s,2);}break;
 case FOF:{int m=std::min(5,s.nl);cid c[5];double v[5];for(int i=0;i<m;i++){int sl=s.lib[--s.nl];touch(s,sl);c[i]=G.deck[sl];v[i]=std::max(.3,cv(s,c[i]));}int bm=0;double bw=1e9;for(int q=0;q<(1<<m);q++){double a=0,b=0;for(int i=0;i<m;i++)(q>>i&1?a:b)+=v[i];if(a>=b&&a<bw){bw=a;bm=q;}}for(int i=0;i<m;i++){if(bm>>i&1){toHand(s,c[i]);LOG("        takes %s\n",K[c[i]].name);}else toGy(s,c[i]);}break;}
 case PULL:draw(s,std::min(X,s.nl));discardWorst(s);break;
 case EXPEDITE:if(ci>=0)s.c[ci].fl|=THASTE;draw(s,1);break;
 case FISTS:draw(s,1);if(ci>=0){s.c[ci].pp+=(i8)std::min(100,s.nDraw);s.c[ci].fl|=TTRM;}break;
 case CRESC:if(ci>=0){s.c[ci].pp+=3;s.c[ci].pt+=1;}if(s.nl){int sl=s.lib[--s.nl];touch(s,sl);exilePlay(s,G.deck[sl],s.turn+1);LOG("        may play %s\n",K[G.deck[sl]].name);}break;
 case WRENNR:for(int j=0;j<2&&s.nl;j++){int sl=s.lib[--s.nl];touch(s,sl);exilePlay(s,G.deck[sl],s.turn+1);}break;
 case CUNNING:if(ci>=0){s.c[ci].pp+=3;s.c[ci].pt+=1;}s.clue++;break;
 case ENERGY:draw(s,1);break;case NEONATE:{Tg q[70];int n=targets(s,NEONATE,0,q);int o=-1;if(n){o=q[0].o;rmOpp(s,q[0].o,q[0].i,1);}else for(int j=0;j<3;j++)if(!s.o[j].dead)for(int i=0;i<s.o[j].n;i++)if(!(s.o[j].c[i].f&OHEX))o=j;if(o>=0)burnFace(s,o,1);if(o>=0||s.nc>0)draw(s,1);break;}
 case COMINGHOT:if(ci>=0){s.c[ci].pp+=1;s.c[ci].fl|=TFS;}scry1(s,false);break;case TINSIDE:if(ci>=0)s.c[ci].pp+=3;break;
 case MIRRODIN:{int o=-1,b=-1;for(int j=0;j<3;j++)if(!s.o[j].dead)for(int i=0;i<s.o[j].n;i++)if(!(s.o[j].c[i].f&(OHEX|OTOK))&&s.o[j].c[i].t>=4&&(o<0||oval(s.o[j].c[i])>oval(s.o[o].c[b]))){o=j;b=i;}if(o>=0&&UU(s,705,s.turn,s.rc++)<.35)rmOpp(s,o,b,1);draw(s,1);break;}
 case SOLSTICE:{int mt=0;for(int i=0;i<s.ln;i++)mt+=(L[s.l[i].id].sub&4)!=0;while(s.nl){int sl=s.lib[--s.nl];touch(s,sl);int x=G.deck[sl];if(is(x,LAND))continue;if(locked(s))toHand(s,x);else if(K[x].mv<mt&&spellIS(x)&&!K[x].hasX&&canExtra(s,x)&&gain(s,x,k,0)>3){payExtra(s,x);castSpell(s,x,2,0,0,false,0);}else if(K[x].mv<mt&&is(x,CR|ART|ENC|PW)&&!is(x,LAND|AURA)&&pvc(s,x)>2)castSpell(s,x,2,0,0,false,0);else toHand(s,x);break;}break;}
 case ESCDET:if(remBest(s,ESCDET))draw(s,1);break; // no legal target left: the copy does nothing
 case FNATTACKS:addCr(s,T_SOLDIER,true);addCr(s,T_SOLDIER,true);break;
 case AGNIKAI:{s.keepRed=true;Tg q[70];int n=targets(s,AGNIKAI,0,q),b=-1;double bv=-1;for(int i=0;i<n;i++){const Oc&c=s.o[q[i].o].c[q[i].i];double v=q[i].v+.6*(fightP(s,c.p)-c.t);if(v>bv){bv=v;b=i;}}if(b>=0){Oc c=s.o[q[b].o].c[q[b].i];if(c.f&OWARD){Cost w;w.r[0]=2;if(!pay(s,w))break;}int f=fighter(s,c.p),ex=stats(s,f).p-c.t;s.c[f].pt-=(i8)c.p;s.pool[4]=(i8)std::min(100,s.pool[4]+ex);LOG("        %s fights, %d excess red\n",K[s.c[f].id].name,ex);rmOpp(s,q[b].o,q[b].i,1);}break;}
 case FURY:if(ci>=0){int p=stats(s,ci).p;s.c[ci].pp+=(i8)std::min(60,p);}break;case AMOK:if(ci>=0){s.c[ci].pp+=3;s.c[ci].pt+=3;s.c[ci].fl|=TTRM;}break;
 case OCTO:if(ci>=0){s.c[ci].pp++;s.c[ci].pt++;s.c[ci].fl|=THEX;s.c[ci].fl&=~TAP;}break;case MALICE:break;
 case TEACH:{int b=bestLib(s,flashy);if(b){libTake(s,b);toHand(s,b);shuffleLib(s);LOG("        finds %s\n",K[b].name);}break;}
 case SOLVE:{int b=bestLib(s,spellIS);if(b){libTake(s,b);toHand(s,b);shuffleLib(s);LOG("        finds %s\n",K[b].name);}break;}
 case DTUTOR:{int b=bestLib(s,[](int){return true;});if(b){libTake(s,b);toHand(s,b);shuffleLib(s);LOG("        finds %s\n",K[b].name);}break;}
 case ENTOMB:{int b=0;if(inLib(s,TEACH))b=TEACH;else if(inLib(s,GEARHULK)==false&&inHand(s,GEARHULK)&&inLib(s,FOF))b=FOF;else if(inHand(s,KCMD))b=inLib(s,SKA)?SKA:inLib(s,ARCH)?ARCH:0;if(!b&&inLib(s,LOOTING))b=LOOTING;if(!b&&inLib(s,SOLSTICE))b=SOLSTICE;if(b){libTake(s,b);toGy(s,b);shuffleLib(s);LOG("        buries %s\n",K[b].name);}break;}
 case RHAND:{int b=bestLib(s,[](int x){return is(x,ART);});if(b){libTake(s,b);toHand(s,b);shuffleLib(s);}if(s.nh){int r=(int)(UU(s,700,s.turn,s.rc++)*s.nh);int x=s.hand[r];if(is(x,ART))pingAll(s,2);toGy(s,x);rmAt(s.hand,s.nh,r);LOG("        finds %s, discards %s\n",K[b].name,K[x].name);}break;}
 case SHRED:{int o=-1;for(int j=0;j<3;j++)if(!s.o[j].dead&&(o<0||s.o[j].life>s.o[o].life))o=j;if(o>=0)s.o[o].comboCd=std::max<i8>(s.o[o].comboCd,1);break;}
 case PONDER:ponder(s);break;case GLIMPSE:lookPick(s,3,1,true,[](int){return true;});break;case UNISURV:draw(s,std::min(X,s.nl));break;case TRANQ:remBest(s,TRANQ);break;
 case SPYNET:{int m=std::min(4,s.nl);u8*p=s.lib+s.nl-m;for(int i=0;i<m;i++)touch(s,p[i]);std::stable_sort(p,p+m,[&](u8 a,u8 b){return cv(s,G.deck[a])<cv(s,G.deck[b]);});break;}
 case RESTART:{int b=0;double bv=0;for(int g=0;g<s.ng;g++)if(is(s.gy[g],CR)&&K[s.gy[g]].val>bv){bv=K[s.gy[g]].val;b=s.gy[g];}if(b){gyTake(s,b);LOG("        returns %s to the battlefield\n",K[b].name);enterPerm(s,b,false,0);}break;}case WLESSON:draw(s,3);{Cost w;w.r[0]=2;int fr=0;for(int i=0;i<s.nc;i++)if(!(s.c[i].fl&TAP)&&!(s.c[i].id==AZULA&&!s.inCombat&&!s.post)&&K[s.c[i].id].p<=2)fr++;for(int i=0;i<s.np;i++)if(is(s.p[i].id,ART)&&!is(s.p[i].id,ROCK)&&!s.p[i].tap)fr++;w.r[0]=(i8)std::max(0,2-fr);if(!w.r[0]||pay(s,w)){}else discardWorst(s);}break;
 case EAGLE:draw(s,3);break;case REUNION:draw(s,3);break;case LOOTING:draw(s,2);discardWorst(s);discardWorst(s);break;case NOTION:scryN(s,2,true);draw(s,2);s.life-=2;break;
 case ENIGMA:if(ci>=0)s.c[ci].fl|=TEV;draw(s,1);break;
 case EIP:{int b=-1;double v=0;for(int i=0;i<s.nc;i++){int x=s.c[i].id;double w=x==AZULA?(crCnt(s,AZULA)>1?4:6.5):x==GODO?(permIdx(s,HELMH)>=0?4:6):K[x].val*.8;if(x==GEARHULK)w=8;if(is(x,TKN))w=1;if(w>v){v=w;b=i;}}bool en=false;if(v<2.6)for(int j=0;j<3;j++)if(!s.o[j].dead)for(int i=0;i<s.o[j].n;i++)en|=(s.o[j].c[i].f&OENG)&&!(s.o[j].c[i].f&(OHEX|OFROG));bool any=false;for(int j=0;j<3;j++)if(!s.o[j].dead)for(int i=0;i<s.o[j].n;i++)any|=!(s.o[j].c[i].f&OHEX);
  if(en||(b<0&&any)){addCr(s,T_BODY,true);if(en)s.clue++;LOG("        copies a creature of an opponent as a 2/2\n");} /* the engine it copies is worth one card */ else if(b>=0){int x=s.c[b].id;int q=addCr(s,x,true);if(q>=0){s.c[q].fl|=HERO;}etb(s,x,q,true);LOG("        copies %s\n",K[x].name);}break;}
 case GALE:{Tg q[84];int n=std::min(6,galeT(s,q));for(int z=0;z<n;z++)if(q[z].i<0)killEng(s,q[z].o,q[z].i>-3,true);std::sort(q,q+n,[](const Tg&a,const Tg&b){return a.i>b.i;});for(int z=0;z<n;z++)if(q[z].i>=0)rmOpp(s,q[z].o,q[z].i,3);break;}
 case SOOT:for(int a=0;a<3;a++)for(int i=s.o[a].n-1;i>=0;i--)if(s.o[a].c[i].mv<=3)rmOpp(s,a,i,1);for(int i=s.nc-1;i>=0;i--)if(((s.c[i].fl&TOK)&&is(s.c[i].id,TKN))||(K[s.c[i].id].mv<=3))loseCr(s,i,1);break;
 case BLACKSUN:for(int a=0;a<3;a++)for(int i=s.o[a].n-1;i>=0;i--)if(s.o[a].c[i].mv<=X)rmOpp(s,a,i,1);for(int i=s.nc-1;i>=0;i--)if(K[s.c[i].id].mv<=X)loseCr(s,i,1);break;
 case CHAINR:{int x=s.nc;for(int a=0;a<3;a++)x+=s.o[a].n;for(int a=0;a<3;a++)for(int i=s.o[a].n-1;i>=0;i--)if(s.o[a].c[i].t<=x)rmOpp(s,a,i,1);for(int i=s.nc-1;i>=0;i--)if(stats(s,i).t<=x)loseCr(s,i,1);break;}
 case BLASACT:for(int a=0;a<3;a++)for(int i=s.o[a].n-1;i>=0;i--)rmOpp(s,a,i,1);for(int i=s.nc-1;i>=0;i--)loseCr(s,i,1);break;
 case DECREE:{int n=s.nc;for(int a=0;a<3;a++){n+=s.o[a].n;for(int i=s.o[a].n-1;i>=0;i--)rmOpp(s,a,i,1);}NOREGEN=true;for(int i=s.nc-1;i>=0;i--)loseCr(s,i,1);NOREGEN=false;draw(s,std::min(n,std::max(0,s.nl-8)));break;}
 case INUNDATE:for(int a=0;a<3;a++)for(int i=s.o[a].n-1;i>=0;i--)if(UU(s,710+a,s.turn,i)>.2)rmOpp(s,a,i,3);for(int i=s.nc-1;i>=0;i--)if(!K[s.c[i].id].ub)loseCr(s,i,3);break;
 case RAGS:case VAPORS:{int d=id==RAGS?2:1;for(int a=0;a<3;a++)for(int i=s.o[a].n-1;i>=0;i--)if(s.o[a].c[i].t<=d)rmOpp(s,a,i,1);for(int i=s.nc-1;i>=0;i--)if(stats(s,i).t<=d)loseCr(s,i,1);if(id==VAPORS)scryN(s,2,true);break;}
 case FEED:{double e=engVal(s,false);int n=0;Tg q[70];n=targets(s,FEED,0,q);if(e>0&&(!n||e>q[0].v)){int o=0;engVal(s,false,&o);killEng(s,o,false);s.life-=3;}else if(n){s.life-=s.o[q[0].o].c[q[0].i].mv;remBest(s,FEED);}break;}
 case DRILL:case ABRADE:{double e=engVal(s,true);Tg q[70];int n=targets(s,id,0,q);if(e>0&&(!n||e>q[0].v)){int o=0;engVal(s,true,&o);killEng(s,o,true);LOG("        destroys an engine of opponent %d\n",o);}else if(n)remBest(s,id);break;}
 case WARP:case ZEXILE:case FORDING:case LOSTDAYS:{int hit=-1;double e=id==LOSTDAYS?0:engVal(s,true),f=engVal(s,false);double w=id==FORDING?.5:1;Tg q[70];int n=targets(s,id,0,q);double m=std::max(e,f)*w;if(m>0&&(!n||m>q[0].v)){int o=0;engVal(s,e>=f,&o);killEng(s,o,e>=f,id==FORDING);hit=o;LOG("        removes an engine of opponent %d\n",o);}else if(n){hit=q[0].o;if(!remBest(s,id))hit=-1;}if(id==LOSTDAYS)s.clue++;if(id==WARP&&hit>=0&&!s.o[hit].dead)warpIn(s,hit);break;}
 case KCMD:{struct M{double v;int m;};M m[4];double cb2=0;int cid=0;for(int i=0;i<s.ng;i++)if(is(s.gy[i],CR)){double v=cv(s,s.gy[i])*.9;if(v>cb2){cb2=v;cid=s.gy[i];}}m[0]={cb2,0};m[1]={1.0,1};m[2]={std::max(.9,engVal(s,true)),2};Tg q[70];int n=targets(s,id,0,q);int kl=-1;for(int j=0;j<3;j++)if(!s.o[j].dead&&s.o[j].life<=2)kl=j;m[3]={kl>=0?15:std::max(.7,n?q[0].v:0),3};std::sort(m,m+4,[](const M&a,const M&b){return a.v>b.v;});
   for(int z=0;z<2;z++)switch(m[z].m){case 0:gyTake(s,cid);toHand(s,cid);LOG("        returns %s\n",K[cid].name);break;case 1:for(int j=0;j<3;j++)if(!s.o[j].dead&&UU(s,720+j,s.turn,s.rc)<.3){if(s.o[j].nRem)s.o[j].nRem--;else if(s.o[j].nCtr)s.o[j].nCtr--;break;}break;case 2:{int o=-1;if(engVal(s,true,&o)>0&&o>=0)killEng(s,o,true);break;}case 3:if(kl>=0)burnFace(s,kl,2);else if(n)remBest(s,id);else{int o=-1;for(int j=0;j<3;j++)if(!s.o[j].dead&&(o<0||s.o[j].life<s.o[o].life))o=j;if(o>=0)burnFace(s,o,2);}break;}break;}
 case LSTRIKE:case VOLT:{Tg q[70];int n=targets(s,id,0,q);int kl=-1;for(int j=0;j<3;j++)if(!s.o[j].dead&&s.o[j].life<=3)kl=j;if(kl>=0)burnFace(s,kl,3);else if(n)remBest(s,id);else{int o=-1;for(int j=0;j<3;j++)if(!s.o[j].dead&&(o<0||s.o[j].life<s.o[o].life))o=j;if(o>=0)burnFace(s,o,3);}break;}
 case MISTHIOS:{Tg q[70];int n=targets(s,id,0,q);if(n){bool eq=false;for(int i=0;i<s.np;i++)eq|=is(s.p[i].id,EQP);int o=q[0].o;remBest(s,id);if(eq)burnFace(s,o,2);}break;}
 case TERMINATE:case BTRI:case HACT:case GRASP:case GFT:case UPRICE:case PUSH:case DOWNFALL:case MURDER:case MCUT:case SOLDOUT:case LAXE:case FBLESSON:case ROKUM:case ALWAYSLIES:remBest(s,id,X);if(id==ROKUM&&X>=4)scryN(s,2,false);if(id==GRASP)s.life-=2;if(id==ALWAYSLIES&&ci>=0&&(ci=cmdIdx(s))>=0)s.c[ci].ctr++;break;
 case DERISION:if(remBest(s,id)){s.treas++;artIn(s,1);}break;case UNEXPL:remBest(s,id);scry1(s,true);break;
 case TAKEDOWN:remBest(s,id);if(cb){int b=-1;for(int i=0;i<s.o[s.cdef].n;i++)if(!(s.o[s.cdef].c[i].f&(OTAP|OHEX))&&(b<0||s.o[s.cdef].c[i].p>s.o[s.cdef].c[b].p))b=i;if(b>=0)s.o[s.cdef].c[b].f|=OTAP;}break;
 case COMET:{int al[3],n=0;for(int j=0;j<3;j++)if(!s.o[j].dead)al[n++]=j;std::sort(al,al+n,[&](int a,int b){return s.o[a].life<s.o[b].life;});int kk=idx>>8;for(int j=0;j<n&&j<=kk;j++)burnFace(s,al[j],X);break;}
 case BANEFIRE:case EDOM:{int o=-1;for(int j=0;j<3;j++)if(!s.o[j].dead&&s.o[j].life<=X&&(o<0||s.o[j].life>s.o[o].life))o=j;Tg q[70];int n=targets(s,id,X,q);if(o>=0)burnFace(s,o,X);else if(n&&q[0].v>.3*X)rmOpp(s,q[0].o,q[0].i,1);else{for(int j=0;j<3;j++)if(!s.o[j].dead&&(o<0||s.o[j].life<s.o[o].life))o=j;if(o>=0)burnFace(s,o,X);}
   if(id==EDOM&&!s.won&&!locked(s)){int b=0;double bv=1.0;int kc=1+(s.inCombat?nAz(s):0);for(int i=0;i<s.nh;i++){int x=s.hand[i];if(is(x,LAND)||x==AZULA||K[x].hasX||K[x].mv>X||s.nh<(x==REUNION?3:x==BIGSCORE||x==THRILL||x==LAXE?2:1)||x==NREV||x==RTF||x==SWAN||x==NEGATE||x==LEAK||x==REDIRECT||x==RLIGHT||x==SWAT||x==MISCHIEF||x==PIERCE||x==QUENCH||x==GETOUT||x==DENY||x==OCTO)continue;double v=is(x,INS)?gain(s,x,kc,0):pvc(s,x)*(kc>1&&!is(x,LEG)?1.7:1);if(v>bv){bv=v;b=x;}}if(b){LOG("        casts %s free\n",K[b].name);takeHand(s,b);payExtra(s,b);castSpell(s,b,2,0,0,false,0);}}break;}
 case OVERP:s.how=s.how;break;
 } }
// ---------------- what a spell is worth to the pilot now, resolved k times
static int drawsOf(int id,int X){switch(id){case BRAINST:case THIRST:case AUGURY:case WLESSON:case EAGLE:case REUNION:case PONDER:case GLIMPSE:return 3;case UNISURV:return X;case OPT:case CONSIDER:case FSEARCH:case THRILL:case BIGSCORE:case ABANDON:case LOOTING:case WRENNR:return 2;case NOTION:return 4;case FOF:return 5;case PULL:return X;case EXPEDITE:case FISTS:case CRESC:case ENERGY:case NEONATE:case MIRRODIN:case ESCDET:case ENIGMA:case COMINGHOT:case UNEXPL:return 1;case SOLSTICE:return 3;}return 0;}
static double gain0(const State&s,int id,int k,int X);
static double gain(const State&s,int id,int k,int X){int n=drawsOf(id,X)*k;if(s.nl<40){if(spellIS(id)&&s.nl<30)n+=crCnt(s,ARCH)*(k+1);if(n>0&&s.nl-n<4)return 0;}double g=gain0(s,id,k,X);return g>0&&spellIS(id)?g+k*mageV(s):g;}
static double gain0(const State&s,int id,int k,int X){ double d=drawV(s);int nh=s.nh;double dc=nh>6?.7:1.5; // cost of a discard
 auto mana=[&](double m){double u=std::min(m,(double)demand(s,id));return .85*u+(banks(s)==2&&(s.inCombat||s.off)?.5:.15)*(m-u);};
 switch(id){
 case BRAINST:return k*(d+1.1);case OPT:return k*(d+.4);case CONSIDER:return k*(d+.5);case AUGURY:return k*(d+.8);case ENERGY:case EXPEDITE:case FISTS:return k*d;case MIRRODIN:return s.dmgCr?k*(d+.8):0;case CRESC:return k*d*.85;case WRENNR:return 1.7*d;
 case THIRST:return k*((artFodder(s)?2:1)*d+1.2);case FSEARCH:return k*(1.7+mana(3.0*k));case SNAP:{Tg q[70];int n=std::min(k,targets(s,SNAP,0,q));return n?remGain(s,SNAP,k)+mana(2*n):0;}
 case TURN:{int tl=0;for(int i=0;i<s.ln;i++)tl+=s.l[i].tap!=0;double un=mana((k-1)*s.ln+std::min(s.ln,tl+4));double tp=0;if(s.inCombat&&!s.post){for(int i=0;i<s.o[s.cdef].n;i++)if(!(s.o[s.cdef].c[i].f&OTAP)&&s.o[s.cdef].c[i].p>=2)tp+=.8;}return X==1?tp:un;}
 case THRILL:return k*2*d-dc;case BIGSCORE:return k*(2*d+2.4)-dc;case ABANDON:return k*(2*d-dc);case FOF:return k*2.7*d;case PULL:return k*X*d-1;
 case CUNNING:return k*1.6;case NEONATE:return k*(d+.3)+remGain(s,id,k);case COMINGHOT:return k*.5;case SOLSTICE:return k*1.15*d;case ESCDET:{Tg q[70];int n=std::min(k,targets(s,ESCDET,0,q));return n?n*d+remGain(s,id,k):0;}case FNATTACKS:return k*3.4;
 case TEACH:return tutorGain(s,0,k)*(s.nl<4?0:1);case SOLVE:return tutorGain(s,1,k);case DTUTOR:return tutorGain(s,4,k);case RHAND:return tutorGain(s,3,1)-1.5;
 case ENTOMB:return inLib(s,TEACH)?3.6:((inHand(s,GEARHULK)||inHand(s,KCMD))?1.5:0);case SHRED:return .1;
 case PONDER:return d+.7;case GLIMPSE:return d+.6;case SPYNET:return .9;case UNISURV:return X>1?X*d-1:0;case TRANQ:return remGain(s,id,1);case HBLADE:return k*1.8;
 case RESTART:{double b=0;for(int g=0;g<s.ng;g++)if(is(s.gy[g],CR))b=std::max(b,K[s.gy[g]].val*G.par.pp[10]);return b;}case WLESSON:return 3*d-.4;case EAGLE:return 3*d;case REUNION:return 3*d-2*dc;case LOOTING:return 1.8;case NOTION:return 2*d+.5;case ENIGMA:return d+1;
 case AGNIKAI:{Tg q[70];int n=targets(s,AGNIKAI,0,q);double v=0;for(int i=0;i<n&&i<k;i++){const Oc&c=s.o[q[i].o].c[q[i].i];v+=.9*q[i].v+.45*(fightP(s,c.p)-c.t);}return v;}
 case KCMD:{double a[4]={0,1.0,std::max(.9,engVal(s,true)),.7};for(int i=0;i<s.ng;i++)if(is(s.gy[i],CR))a[0]=std::max(a[0],cv(s,s.gy[i])*.9);double r=remGain(s,id,1);a[3]=std::max(.7,r);std::sort(a,a+4);return a[3]+a[2]+(k-1)*(a[2]+a[1]);}
 case DRILL:case ABRADE:{double e=engVal(s,true),r1=remGain(s,id,1),r=remGain(s,id,k);if(e>r1)return e+(k>1?std::max(r1,.9):0);if(e>0&&k>1)return std::max(r,r1+e);return k>1&&r<=r1?r+.9:r;}
 case WARP:case ZEXILE:case FORDING:case LOSTDAYS:{double e=id==LOSTDAYS?engVal(s,false):std::max(engVal(s,true),engVal(s,false));if(id==FORDING)e*=.5;double r1=remGain(s,id,1),r=remGain(s,id,k);double v=std::max(r,e+(k>1?r1:0));return id==LOSTDAYS?v+1.6*k:v*(id==WARP?.85:1);}
 case FEED:return std::max(remGain(s,id,1),engVal(s,false));
 case LSTRIKE:case VOLT:case TERMINATE:case BTRI:case HACT:case GRASP:case GFT:case UPRICE:case PUSH:case DOWNFALL:case MURDER:case MCUT:case SOLDOUT:case LAXE:case FBLESSON:case MISTHIOS:case ALWAYSLIES:case TAKEDOWN:{double v=remGain(s,id,k,id==FBLESSON?X:0);if(id==BTRI)v-=1.0;if(id==LAXE)v-=dc;if(id==GRASP)v-=.4;if(id==LSTRIKE||id==VOLT)for(int j=0;j<3;j++)if(!s.o[j].dead&&s.o[j].life<=3*k)v=std::max(v,15.0);return v;}
 case DERISION:return remGain(s,id,k)+1.2*k;case UNEXPL:return remGain(s,id,k)+.4*k;case ROKUM:return remGain(s,id,k,X);
 case DOWNPOUR:return remGain(s,id,k+s.nCast);case IMPRISON:case HONEST:case UNSCREAM:case SWTRAP:return remGain(s,id,1);
 case HERALD:return k*2.4+(s.inCombat?1.2:0);case TYLEE:return 2.5+k*1.5;case VENSER:return 2.4+remGain(s,VENSER,k);case DUAL:return k*1.7;case FOOTB:return .8;
 case GEARHULK:{double b=0,b2=0;for(int i=0;i<s.ng;i++)if(is(s.gy[i],INS)&&!K[s.gy[i]].hasX){double v=gain(s,s.gy[i],k,0);if(v>b){b2=b;b=v;}else if(v>b2)b2=v;}return k*4.0+b+(k>1?b2:0);}
 case COMET:{CometPlan c=cometPlan(s,k);return c.v>=15?c.v:0;}
 case EDOM:{double v=0;int kl=0;for(int j=0;j<3;j++)if(!s.o[j].dead&&s.o[j].life<=X)kl++;v+=15*std::min(kl,k);if(kl<k)v+=std::max(remGain(s,EDOM,k-kl,X)*.9,.3*X*(k-kl));double b=0;for(int i=0;i<s.nh;i++){int x=s.hand[i];if(is(x,LAND)||x==EDOM||K[x].hasX||K[x].mv>X||x==NREV||x==RTF||x==GEARHULK||x==DUAL)continue;b=std::max(b,is(x,INS)?gain(s,x,k,0):is(x,FLASH)?0:pvc(s,x)*(k>1&&!is(x,LEG)?1.7:1));}return v+b*(k>1?1.5:1);}
 case OCTO:return .2;case MALICE:case FURY:case AMOK:case TINSIDE:return 0;
 } return 0; }
// ---------------- casting
static int strionCopies(State&s,int id,double per){(void)id;int n=0;if(!s.inCombat||nAz(s)==0||per<2.4)return 0;Cost c2;c2.r[0]=2;for(int x:{STRION,LITHO}){int i=permIdx(s,x);if(i<0||s.p[i].tap||!can(s,c2))continue;
  double alt=0;for(int h=0;h<s.nh;h++){int y=s.hand[h];if(!is(y,INS|FLASH)||isShield(y)||K[y].hasX||y==NREV||y==RTF)continue;Cost c=effCost(s,y);if(!can(s,c)||can(s,c,&c2))continue;alt=std::max(alt,gain(s,y,1+nAz(s),0)-G.par.pp[1]);} // what the {2} would no longer let us cast
  Cost sh;if(shieldRes(s,sh)&&!can(s,c2,&sh))alt+=G.par.pp[3]*G.par.hold;if(per<=alt)continue;
  pay(s,c2);s.p[i].tap=1;n++;LOG("      %s copies the trigger\n",K[x].name);}return n;}
static double cntWant(const State&s,int id,int k){if(id==AZULA)return .30;double w=spellIS(id)?(K[id].mv>=3||K[id].hasX?.16:.05):(K[id].mv>=5?.4:K[id].mv>=4?.32:K[id].mv>=3?.2:.05);(void)s;(void)k;return w;}
// src 0 from hand (goes to the graveyard), 1 exiled afterwards, 2 cast free from hand. var 1 Narset's Reversal returns both, 2 Return the Favor adds copies, 3 Dualcaster Mage adds copies
static bool castSpell(State&s,int id,int src,int X,int kick,bool alt,int var){ if(s.won||s.dead)return false; int az=s.inCombat?nAz(s):0; bool IS=spellIS(id); struct Rs{bool o=RSLV;Rs(){RSLV=true;}~Rs(){RSLV=o;}}rs_;
 LOG("    cast %s%s%s (mana left %d, fire %d)\n",K[id].name,X?" X":"",var==1?" + Narset's Reversal":var==2?" + Return the Favor":var==3?" + Dualcaster Mage":"",manaAvail(s),s.fire);
 castTriggers(s,id); if(s.dead)return false; if(X&&s.nInc&&s.nInc<16&&!is(id,CR)&&crCnt(s,SEEDSHARK)&&K[id].hasX)s.inc[s.nInc-1]=(i8)std::min(60,s.inc[s.nInc-1]+X); int copies=az; s.stCopies+=az;
 double per=copies||1?gain(s,id,1,X):0; if(IS){int r=permIdx(s,RECORD);if(r>=0&&!s.p[r].tap&&per>=2.0){s.p[r].tap=1;copies++;}} if(az)copies+=strionCopies(s,id,per);else if(IS&&per>=2.4){int i=permIdx(s,LITHO);Cost c3;c3.r[0]=3;if(i>=0&&!s.p[i].tap&&can(s,c3)){pay(s,c3);s.p[i].tap=1;copies++;LOG("      Lithoform Engine copies the spell\n");}}
 if(var==1){s.revd=true; // S stays on the stack, Narset's Reversal: her copy returns the original Reversal and one more copy returns S
  castTriggers(s,NREV);for(int i=0;i<az+az;i++)mageFor(s);} // copies of the Reversal are magecraft triggers
 if(var==2){castTriggers(s,RTF);takeHand(s,RTF);toGy(s,RTF);for(int i=0;i<az;i++)mageFor(s);copies+=1+az;}
 if(var==3){castTriggers(s,DUAL);takeHand(s,DUAL);addCr(s,DUAL,false);for(int i=0;i<az;i++)addCr(s,DUAL,true);copies+=1+az;}
 int storm=id==DOWNPOUR?s.nCast-1:0; int tot=copies+storm+1; int hint=(kick<<8);
 for(int j=0;j<copies+storm;j++){ if(IS)mageFor(s); if(IS)resolve1(s,id,X,hint|(j+1),tot);else enterPerm(s,id,true,kick); if(s.won||s.dead)return true; }
 if(var==1&&oppCounters(s,id,cntWant(s,id,tot))){if(!s.won&&!s.dead)toGy(s,id);return false;}
 if(var==1){if(s.won||s.dead)return true;mageFor(s);resolve1(s,id,X,hint,tot);toHand(s,id);LOG("      %s and the Reversal return to hand\n",K[id].name);return true;}
 bool ctr=(id==BANEFIRE&&X>=5)?false:oppCounters(s,id,cntWant(s,id,tot)); if(s.won||s.dead)return true;
 if(ctr){if(id==AZULA)s.cz=true;else if(src==0||src==2)toGy(s,id);return false;}
 if(IS){resolve1(s,id,X,hint,tot);if(src!=1)toGy(s,id);} else enterPerm(s,id,false,kick);
 return true; }
// ---------------- answers
static double pLeak(const State&s,int tax){double p=.98-.075*s.turn-(tax==2?.14:0);p=std::max(.22,std::min(.9,p));if(s.inCombat&&nAz(s))p=1-(1-p)*(1-p);return p;}
static double answer(const State&s,int id,const Threat&t,int vic){ bool sp=!t.ability; bool targeted=t.kind==TH_SPOT||t.kind==TH_CTR||t.kind==TH_DIS;
 bool nonc=(t.kind==TH_SPOT||t.kind==TH_EDICT||t.kind==TH_WIPE||t.kind==TH_DIS||t.kind==TH_CTR||t.kind==TH_CS)?sp:t.kind==TH_CC?!t.crSpell:t.kind==TH_CP||t.kind==TH_ENG?true:t.kind==TH_CG?sp:false;
 bool any=t.kind==TH_CRE||(t.kind==TH_CC&&sp)||nonc;
 switch(id){
 case NEGATE:return nonc?1:0;case PIERCE:return nonc?pLeak(s,2):0;case LEAK:return any?pLeak(s,3):0;case QUENCH:return any?pLeak(s,2):0;
 case SWAN:if(t.kind==TH_CP||t.kind==TH_ENG)return t.ench?1:0;if(t.kind==TH_CC)return nonc?.7:0;return nonc?1:0;
 case GETOUT:return t.kind==TH_CRE||(t.kind==TH_CC&&t.crSpell)||((t.kind==TH_CP||t.kind==TH_ENG)&&t.ench)?1:((t.kind==TH_SPOT||t.kind==TH_WIPE)&&vic>=0?.55:0);
 case DENY:return t.kind==TH_CRE||(t.kind==TH_CC&&t.crSpell)?1:0;
 case NREV:return (t.kind==TH_SPOT||t.kind==TH_EDICT||t.kind==TH_WIPE||t.kind==TH_DIS||t.kind==TH_CTR||t.kind==TH_CS)&&sp?.9:0;
 case SWAT:case RLIGHT:case RTF:return targeted?.95:0;case REDIRECT:case MISCHIEF:return targeted&&sp?.95:0;
 case OCTO:return t.kind==TH_SPOT&&vic>=0?.97:0;case MALICE:return (t.kind==TH_SPOT||t.kind==TH_WIPE)&&vic>=0&&t.code==1?.9:0;
 case VENSER:return any?.95:0;
 case SHRED:return t.kind==TH_CG?.95:0;
 }
 if(t.kind==TH_CC&&(id==COMET||id==EDOM))return manaAvail(s)>=effCost(s,id,5).tot()?.75:0;
 if(t.kind==TH_CC&&is(id,INS)){Oc c{4,4,4,0};c.f=0;if(rmCode(s,id,c,0)||id==DOWNPOUR)return .8;}
 if((t.kind==TH_CP)&&(id==WARP||id==ZEXILE||id==FORDING||(t.ench?id==LOSTDAYS:(id==ABRADE||id==DRILL||id==KCMD))))return .85;
 return 0; }
static bool protect(State&s,Threat th,double val,bool cheap){ int vic=th.kind==TH_SPOT||th.kind==TH_WIPE?cmdIdx(s):-1; if(th.kind==TH_SPOT&&th.from>=100)vic=th.from-100; int from=th.from>=100?-1:th.from;(void)from;
 if(th.kind==TH_CG){int i=permIdx(s,SGLANT);if(i>=0){rmAt(s.p,s.np,i);LOG("      Soul-Guide Lantern exiles the graveyards\n");return true;}}
 if(th.kind==TH_SPOT&&vic>=0&&(s.c[vic].fl&PAIR)&&crIdx(s,DEADEYE)>=0){Cost c=parseCost("1U");if(can(s,c)){pay(s,c);LOG("      Deadeye blinks it\n");s.c[vic].fl=(s.c[vic].fl&(TOK|PAIR))|SICK;s.c[vic].eq=0;return true;}}
 for(int tries=0;tries<3;tries++){ int b=-1;double bs=1e9;double bp=0;bool balt=false;
  for(int i=0;i<s.nh;i++){int id=s.hand[i];if(!flashy(id))continue;double p=answer(s,id,th,vic);if(p<=0)continue;bool alt=false;Cost c=effCost(s,id,K[id].hasX?5:0);
   if(id==SWAT&&cmdIdx(s)>=0){alt=true;c=Cost();}
   if(!can(s,c)){if(id==RLIGHT&&s.life>18){alt=true;c=effCost(s,id,0,0,true);if(!can(s,c))continue;}else continue;}
   double h=cv(s,id)*.8+.25*c.tot()+(alt&&id==RLIGHT?1:0)-(spellIS(id)?mageV(s):0);if(h>val*p)continue;double sc=(h+1.5)/p;if(sc<bs){bs=sc;b=i;bp=p;balt=alt;}}
  if(b<0)return false; int id=s.hand[b];if(cheap&&K[id].mv>2&&!balt)return false;Cost c=effCost(s,id,K[id].hasX?5:0,0,balt);if(id==SWAT&&balt)c=Cost();pay(s,c);if(id==RLIGHT&&balt)s.life-=5;rmAt(s.hand,s.nh,b);if(id==BTRI)s.life-=3;
  LOG("      we answer with %s\n",K[id].name);castTriggers(s,id);int az=s.inCombat?nAz(s):0;if(spellIS(id))for(int j=0;j<az;j++)mageFor(s);if(id==VENSER)addCr(s,VENSER,false);else toGy(s,id);
  if(id==GETOUT&&bp<.6&&vic>=0){s.rc++;loseCr(s,vic,s.c[vic].id==AZULA?1:3);return true;}
  s.rc++;if(UU(s,640+tries,s.turn,s.rc)<bp){ if((th.kind==TH_SPOT)&&(id==SWAT||id==RLIGHT||id==RTF||id==REDIRECT||id==MISCHIEF||id==NREV)){Tg t[70];int n=targets(s,TERMINATE,0,t);if(n){LOG("        the removal is turned:\n");rmOpp(s,t[0].o,t[0].i,1);}if(id==MISCHIEF)s.life-=2;if(id==NREV&&th.who>=0&&!th.ability)s.o[th.who].nRem++;}
    if(id==SWAN){int w=th.who>=0?th.who:th.from>=0&&th.from<3?th.from:-1;if(w>=0&&!s.o[w].dead&&s.o[w].n<20)s.o[w].c[s.o[w].n++]={2,2,0,(u16)(OTOK|OFLY|OSICK)};} if(id==DENY){draw(s,1);discardWorst(s);}
    if(id==OCTO&&vic>=0){s.c[vic].pp++;s.c[vic].pt++;s.c[vic].fl|=THEX;s.c[vic].fl&=~TAP;} if(id==MALICE&&vic>=0&&!s.inCombat)s.c[vic].ctr++; if(id==MALICE&&vic>=0&&s.inCombat){s.c[vic].fl&=~ATT;s.c[vic].fl|=TAP;s.c[vic].ctr++;s.c[vic].eq=0;}
    return true;}
  if(val<6)return false; }
 return false; }
