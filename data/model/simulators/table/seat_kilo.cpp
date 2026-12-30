#include "prelude.h"
namespace kilo{ TABLE_STATE(.45,.2)
#include "gen/kilo/sim.inc"
#include "seat.inc"
static u8 DECK[99];
struct S:Seat{State s;Pre pre[3];
 S(){G.deck=DECK;Par p;p.rem=REMX;G.par=p;setNoise();}
 void on(){MAINP=&s;}
 void start(uint64_t seed,int seat)override{on();memset(&s,0,sizeof s);s.seed=seed;s.life=40;s.real=true;s.cz=true;s.seat=(u8)seat;initOpp(s,1);s.orch=ANY;openHand(s);}
 static bool body(const State&s,const Perm&p){return on1(p)&&isCr(p);} static bool on1(const Perm&p){return !(p.fl&PPHASE);}
 void view(View&v)override{v=View();v.life=s.life;v.dead=s.dead;Glob g=globs(s);for(int i=0;i<s.np;i++){const Perm&p=s.p[i];int id=p.id;if(!on1(p))continue;if(isCr(p)){St st=stats(s,g,i);Body b;b.p=clampi(st.p,0,99);b.t=clampi(st.t,1,99);b.fly=st.kw&FLY;b.tok=p.fl&PTOK;b.cmd=id==KILO&&!b.tok;b.val=pval(s,i);b.eng=b.val>=4.5;b.tap=p.fl&PTAP;b.sick=p.fl&PSICK;b.uid=p.uid;b.mv=b.tok?0:K[id].mv;v.b.push_back(b);}else if(!is(id,LAND|ROCK)){if(is(id,ENC))v.encs++;else if(is(id,ART))v.arts++;}}
  sortBodies(v);v.arts=std::min(3,v.arts);v.encs=std::min(2,v.encs);for(int i=0;i<s.nh;i++){v.ctr+=isCounter(K[s.hand[i]].name);v.rem+=isInstRem(K[s.hand[i]].name);}}
 int ea[3],ee[3];
 void sync(const View*v,int)override{on();for(int j=0;j<3;j++){Opp&o=s.o[j];Pre&q=pre[j];CB[j]=0;TAX[j]=TAXES?v[j].tax:0;q.dead=v[j].dead;if(v[j].dead){o.dead=true;o.n=0;continue;}o.dead=false;o.life=v[j].life;o.prof=(i8)profOf(v[j]);o.n=0;o.reN=o.retN=0;o.retEng=0;o.gift=o.ramp=o.owe=0;
   for(auto&b:v[j].b){Oc c{};c.p=(i8)b.p;c.t=(i8)b.t;c.f=(u16)((b.fly?OFLY:0)|(b.tok?OTOK:0)|(b.tap?OTAP:0)|(b.sick?OSICK:0)|(b.eng?OENG:0)|(b.cmd?OCMD:0));o.c[o.n++]=c;}
   ea[j]=v[j].arts;ee[j]=v[j].encs;o.eng=(i8)(ea[j]+ee[j]);o.ct=(i8)std::min(3,v[j].ctr);o.rc=(i8)std::min(3,v[j].rem);o.ra=0;o.sw=o.as=0;q.b=v[j].b;q.life=o.life;q.arts=o.eng;q.encs=0;q.ctr=o.ct;q.rem=o.rc;}}
 void turn(int t)override{on();s.turn=t;myTurn(s);s.inOpp=true;}
 void other(int,int t,bool last)override{on();s.turn=t;s.inOpp=true;s.planet=false;s.drawn=0;if(last)endInst(s);}
 void hits(Hit*h)override{for(int j=0;j<3;j++){Opp&o=s.o[j];std::vector<Ob> p;for(int i=0;i<o.n;i++)p.push_back({o.c[i].p,o.c[i].t,(o.c[i].f&(OAUR|OAIR|OEXI))!=0});diff(pre[j],o.life,o.dead,p,o.eng,0,o.ct,o.rc,CB[j],h[j]);int k=h[j].arts;h[j].encs=std::min(k,ee[j]);h[j].arts=k-h[j].encs;}}
 void suffer(const Hit&h,int,bool ans)override{on();s.inOpp=true;s.life+=h.gain-h.dmg;if(h.dead||s.life<=0){s.dead=true;s.deadT=s.turn;return;}
  std::vector<int> k=h.kill;if(h.wipe&&(int)k.size()>=19){k.clear();for(int i=0;i<s.np;i++)if(on1(s.p[i])&&isCr(s.p[i]))k.push_back(s.p[i].uid);}int n=0;
  for(int u:k){int i=findUid(s,(u16)u);if(i<0)continue;if(ans&&n++<2&&protectOne(s,i,0,true)){if(s.won||s.dead)return;continue;}i=findUid(s,(u16)u);if(i<0||indes(s,i))continue;killMine(s,i,0);if(s.won||s.dead)return;}
  auto lose=[&](int ty){int b=-1;double v=-1;for(int i=0;i<s.np;i++){const Perm&p=s.p[i];if(!on1(p)||isCr(p)||!is(p.id,ty)||is(p.id,LAND|ROCK))continue;double q=threat(s,i);if(q>v){v=q;b=i;}}if(b<0||(ans&&protectOne(s,b,0,true))||indes(s,b))return;killMine(s,b,0);};
  for(int i=0;i<h.arts&&!s.won;i++)lose(ART);for(int i=0;i<h.encs&&!s.won;i++)lose(ENC);
  for(int q=0;q<h.ctr+h.rem;q++)for(int i=0;i<s.nh;i++)if(q<h.ctr?isCounter(K[s.hand[i]].name):isInstRem(K[s.hand[i]].name)){int id=s.hand[i];rmAt(s.hand,s.nh,i);toGy(s,id);break;}}
 void draw1()override{on();draw(s,1);} bool won()override{return s.won;} bool dead()override{return s.dead;} void trace(bool b)override{VERB=b;}};
}
Seat*newKilo(){return new kilo::S();}
void initKilo(const std::string&r){using namespace kilo;initCards();loadWeights((r+"/kilo/weights.txt").c_str());if(!loadDeck((r+"/table/work/kilo.txt").c_str(),DECK))exit(2);}
