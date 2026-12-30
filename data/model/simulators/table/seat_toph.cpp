#include "prelude.h"
namespace toph{ TABLE_STATE(.45,.2)
struct State;static thread_local State*OPENOUT=nullptr;
#include "gen/toph/pilot.h"
#include "seat.inc"
static u16 DECK[99];static const double WDEF[24]={5,1.1,0.4444,1,0.75,1.35,14.4,10,1.6,1,1,8,0.8889,7.65,0.5,0.8,0.9,1,0,3,0.5,0,0.4};
struct S:Seat{State s;Pre pre[3];
 S(){G.deck=DECK;Par p;p.pod=1;p.rem=REMX;G.par=p;memcpy(G.par.w,WDEF,sizeof WDEF);for(int i=0;i<NID;i++)G.nz[i]=1;}
 void on(){MAINP=&s;}
 void start(uint64_t seed,int seat)override{on();OPENOUT=&s;play(seed);OPENOUT=nullptr;s.seat=seat;s.orch=7;}
 void view(View&v)override{v=View();v.life=s.life;v.dead=s.dead;for(int i=0;i<s.np;i++){const P&p=s.p[i];if(isCr(p)){Body b;b.p=clampi((int)pw(s,p),0,99);b.t=clampi((int)tg(s,p),1,99);b.fly=kwOf(s,p)&FLY;b.tok=p.fl&TOK;b.cmd=p.id==TOPH&&!(p.fl&TOK);b.val=loseVal(s,i);b.eng=b.val>=5;b.tap=p.fl&TAP;b.sick=p.fl&SICK;b.uid=p.uid;b.mv=b.tok?0:K[p.id].mv;v.b.push_back(b);}else if(!is(p.id,LAND)){if(is(p.id,ENC))v.encs++;else if(is(p.id,ART)&&loseVal(s,i)>=2)v.arts++;}if(isTax(K[p.id].name))v.tax++;}
  sortBodies(v);v.arts=std::min(2,v.arts);v.encs=std::min(2,v.encs);for(int i=0;i<s.nh;i++){v.ctr+=isCounter(K[s.hand[i]].name);v.rem+=isInstRem(K[s.hand[i]].name);}}
 void sync(const View*v,int)override{on();for(int j=0;j<3;j++){Opp&o=s.o[j];Pre&q=pre[j];CB[j]=0;TAX[j]=TAXES?v[j].tax:0;q.dead=v[j].dead;if(v[j].dead){o.dead=true;o.n=0;o.ne=0;continue;}o.dead=false;o.life=v[j].life;o.prof=(i8)profOf(v[j]);o.n=0;o.ne=0;o.reN=0;
   for(auto&b:v[j].b){Oc c{};c.p=(i8)b.p;c.t=(i8)b.t;c.f=(u8)((b.fly?OFLY:0)|(b.tok?OTOK:0)|(b.tap?OTAP:0)|(b.sick?OSICK:0)|(b.eng?OENG:0)|(b.cmd?OCMD:0));o.c[o.n++]=c;}
   for(int i=0;i<v[j].arts;i++)o.e[o.ne++]=EART;for(int i=0;i<v[j].encs&&o.ne<4;i++)o.e[o.ne++]=EENC;q.b=v[j].b;q.life=o.life;q.arts=q.encs=0;for(int i=0;i<o.ne;i++)(o.e[i]&EART?q.arts:q.encs)++;}}
 void turn(int t)override{on();s.turn=t;ourTurn(s);if(!s.won&&!s.dead&&HAS(BENDERS_WATERSKIN))s.p[idxOf(s,BENDERS_WATERSKIN)].fl&=~TAP;}
 void other(int,int t,bool last)override{on();s.turn=t;s.tannuk=0;s.terra=false;if(last&&t>1)roundSinks(s);}
 void hits(Hit*h)override{for(int j=0;j<3;j++){Opp&o=s.o[j];std::vector<Ob> p;for(int i=0;i<o.n;i++)p.push_back({o.c[i].p,o.c[i].t,false});int a=0,e=0;for(int i=0;i<o.ne;i++)(o.e[i]&EART?a:e)++;diff(pre[j],o.life,o.dead,p,a,e,0,0,CB[j],h[j]);}}
 void suffer(const Hit&h,int,bool ans)override{on();s.life+=h.gain-h.dmg;if(h.dead||s.life<=0){s.dead=true;s.deadT=s.turn;return;}
  std::vector<int> k=h.kill;if(h.wipe&&(int)k.size()>=19){k.clear();for(int i=0;i<s.np;i++)if(isCr(s.p[i]))k.push_back(s.p[i].uid);}
  if(h.wipe&&ans){double v=0;for(int u:k){int i=idxU(s,u);if(i>=0)v+=loseVal(s,i);}if(protect(s,4,-1,v))k.clear();}int n=0;
  for(int u:k){int i=idxU(s,u);if(i<0)continue;if(ans&&!h.wipe&&n++<2&&protect(s,0,i,loseVal(s,i))){if(s.won||s.dead)return;continue;}i=idxU(s,u);if(i<0)continue;if(indes(s.p[i].id)||(s.p[i].fl&INDES))continue;leave(s,i,0);if(s.won||s.dead)return;}
  auto lose=[&](int ty){int b=-1;double v=-1;for(int i=0;i<s.np;i++){const P&p=s.p[i];if(isCr(p)||is(p.id,LAND)||!is(p.id,ty))continue;double q=loseVal(s,i);if(q>v){v=q;b=i;}}if(b<0)return;int u=s.p[b].uid;if(ans&&protect(s,3,b,v))return;b=idxU(s,u);if(b>=0)leave(s,b,0);};
  for(int i=0;i<h.arts&&!s.won;i++)lose(ART);for(int i=0;i<h.encs&&!s.won;i++)lose(ENC);}
 void draw1()override{on();draw(s,1);} bool won()override{return s.won;} bool dead()override{return s.dead;} void trace(bool b)override{VERB=b;}};
}
Seat*newToph(){return new toph::S();}
void initToph(const std::string&r){using namespace toph;initCards();std::ifstream f(r+"/table/work/toph.txt");int x,n=0;while(n<99&&f>>x)DECK[n++]=(u16)x;if(n!=99){fprintf(stderr,"toph deck %d\n",n);exit(2);}}
