#include "prelude.h"
namespace azula{ TABLE_STATE(.8,.6)
#include "gen/azula/sim.inc"
#include "seat.inc"
static Deck DECK;
struct S:Seat{State s;Pre pre[3];Var var;
 S(){var.d=DECK;var.par.rem=REMX;var.par.pod=1;var.diff[0]=var.diff[1]=0;G.deck=DECK.c;setPar(var,1);TUT=false;}
 void on(){MAINP=&s;}
 void start(uint64_t seed,int seat)override{on();s=startGame(seed);s.seat=seat;s.orch=7;}
 void view(View&v)override{v=View();v.life=s.life;v.dead=s.dead;for(int i=0;i<s.nc;i++){St st=stats(s,i);Body b;b.p=clampi(st.p,0,99);b.t=clampi(st.t,1,99);b.fly=st.kw&FLY;b.tok=s.c[i].fl&TOK;b.cmd=s.c[i].id==AZULA&&!b.tok;b.val=myVal(s,i);b.eng=b.val>=5;b.tap=s.c[i].fl&TAP;b.sick=s.c[i].fl&SICK;b.uid=i;b.mv=b.tok?0:K[s.c[i].id].mv;v.b.push_back(b);}sortBodies(v);
  for(int i=0;i<s.np;i++){int id=s.p[i].id;if(isTax(K[id].name))v.tax++;if(is(id,ROCK))continue;if(is(id,ENC|PW))v.encs++;else if(is(id,ART))v.arts++;}v.arts=std::min(2,v.arts);v.encs=std::min(2,v.encs);
  for(int i=0;i<s.nh;i++){v.ctr+=isCounter(K[s.hand[i]].name);v.rem+=isInstRem(K[s.hand[i]].name);}}
 void sync(const View*v,int mon)override{on();for(int j=0;j<3;j++){Opp&o=s.o[j];Pre&q=pre[j];CB[j]=0;TAX[j]=TAXES?v[j].tax:0;q.dead=v[j].dead;if(v[j].dead){o.dead=true;o.n=0;continue;}o.dead=false;o.life=v[j].life;o.prof=(i8)profOf(v[j]);o.blockP=.5;o.n=0;o.nb=0;o.nWipe=o.nDis=0;o.lkA=o.lkE=0;o.nAsw=0;o.bcmd=false;memset(o.bk,0,sizeof o.bk);
   for(auto&b:v[j].b){Oc c{};c.p=(i8)b.p;c.t=(i8)b.t;c.mv=(i8)clampi(b.mv,0,12);c.f=(u16)((b.fly?OFLY:0)|(b.tok?OTOK:0)|(b.tap?OTAP:0)|(b.sick?OSICK:0)|(b.eng?OENG:0)|(b.cmd?OCMD:0));o.c[o.n++]=c;}
   o.engA=(i8)v[j].arts;o.engE=(i8)v[j].encs;o.nCtr=(i8)std::min(3,v[j].ctr);o.nRem=(i8)(REMX>0?std::min(3,v[j].rem):0);q.b=v[j].b;q.life=o.life;q.arts=o.engA;q.encs=o.engE;q.ctr=o.nCtr;q.rem=o.nRem;}
  s.monarch=mon;}
 void turn(int t)override{on();s.turn=t;NOWT=t;myTurn(s);}
 void other(int,int t,bool last)override{on();s.turn=t;NOWT=t;s.nDt=0;s.nCast=0;eot(s);emptyPool(s,false);if(last)endStep(s);}
 void hits(Hit*h)override{for(int j=0;j<3;j++){Opp&o=s.o[j];std::vector<Ob> p;for(int i=0;i<o.n;i++)p.push_back({o.c[i].p,o.c[i].t,(o.c[i].f&OFROG)!=0});diff(pre[j],o.life,o.dead,p,o.engA,o.engE,o.nCtr,o.nRem,CB[j],h[j]);}}
 void suffer(const Hit&h,int j,bool ans)override{on();s.life+=h.gain-h.dmg;if(h.dead||s.life<=0){s.dead=true;s.deadT=s.turn;return;}
  std::vector<int> k=h.kill;if(h.wipe&&(int)k.size()>=19)for(int i=0;i<s.nc;i++)if(std::find(k.begin(),k.end(),i)==k.end())k.push_back(i);std::sort(k.rbegin(),k.rend());int n=0;
  if(h.wipe&&ans){double v=0;for(int i:k)if(i<s.nc)v+=myVal(s,i);Threat t{TH_WIPE,false,false,false,1,j};if(v>4&&protect(s,t,v))k.clear();}
  for(int i:k){if(i>=s.nc)continue;if(ans&&!h.wipe&&n++<2&&!hexed(s,i)){Threat t{TH_SPOT,false,false,false,1,100+i,j};if(protect(s,t,myVal(s,i))){if(s.won||s.dead)return;continue;}}if(i<s.nc)loseCr(s,i,1);if(s.won||s.dead)return;}
  auto lose=[&](int ty){int b=-1;double v=-1;for(int i=0;i<s.np;i++){int id=s.p[i].id;if(!is(id,ty)||is(id,ROCK))continue;double q=pmVal(s,i);if(q>v){v=q;b=i;}}if(b>=0)losePm(s,b);};
  for(int i=0;i<h.arts;i++)lose(ART);for(int i=0;i<h.encs;i++)lose(ENC|PW);
  for(int q=0;q<h.ctr+h.rem;q++)for(int i=0;i<s.nh;i++)if(q<h.ctr?isCounter(K[s.hand[i]].name):isInstRem(K[s.hand[i]].name)){int id=s.hand[i];rmAt(s.hand,s.nh,i);toGy(s,id);break;}eot(s);}
 void draw1()override{on();draw(s,1);} int monarch()override{return s.monarch;} bool won()override{return s.won;} bool dead()override{return s.dead;} void trace(bool b)override{VERB=b;}};
}
Seat*newAzula(){return new azula::S();}
void initAzula(const std::string&r){using namespace azula;initCards();initLands();initHold();initNames();loadTune(r+"/azula/tune.txt");DECK=loadDeck(r+"/table/work/azula.txt");}
