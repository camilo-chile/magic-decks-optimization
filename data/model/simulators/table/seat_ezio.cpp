#include "prelude.h"
namespace ezio{ TABLE_STATE(.45,.2)
#include "gen/ezio/eng3.h"
#include "seat.inc"
static u16 DECK[100];
struct S:Seat{State s;Pre pre[3];
 S(){G.deck=DECK;Par p;p.pod[0]=p.pod[1]=p.pod[2]=1;p.rem=REMX;G.par=p;setNoise();memset(G.slotOf,0,sizeof G.slotOf);for(int i=0;i<99;i++)G.slotOf[DECK[i]]=(u8)i;}
 void on(){MAINP=&s;}
 void start(uint64_t seed,int seat)override{on();initGame(s,seed);s.seat=seat;s.orch=31;}
 void view(View&v)override{v=View();v.life=s.life;v.dead=s.dead;Glob g=globs(s);for(int i=0;i<s.nc;i++){St st=stats(s,g,i,false);Body b;b.p=clampi(st.p,0,99);b.t=clampi(st.t,1,99);b.fly=st.kw&FLY;b.tok=s.c[i].fl&TOK;b.cmd=s.c[i].id==EZIO&&!b.tok;b.val=cval(s,i);b.eng=b.val>=5;b.tap=s.c[i].fl&TAP;b.sick=s.c[i].fl&SICK;b.uid=i;b.mv=b.tok?0:K[s.c[i].id].mv;v.b.push_back(b);}sortBodies(v);
  for(int i=0;i<s.np;i++){int id=s.p[i].id;if(isTax(K[id].name))v.tax++;if(is(id,ROCK))continue;if(is(id,ENC))v.encs++;else if(is(id,ART))v.arts++;}v.arts=std::min(2,v.arts);v.encs=std::min(2,v.encs);
  for(int i=0;i<s.nh;i++){v.ctr+=isCounter(K[s.hand[i]].name);v.rem+=isInstRem(K[s.hand[i]].name);}}
 void sync(const View*v,int mon)override{on();for(int j=0;j<3;j++){Opp&o=s.o[j];Pre&q=pre[j];CB[j]=0;TAX[j]=TAXES?v[j].tax:0;q.dead=v[j].dead;if(v[j].dead){o.dead=true;o.n=0;continue;}o.dead=false;o.life=v[j].life;o.prof=(i8)profOf(v[j]);o.lands=(i8)clampi(s.turn+1,1,12);o.n=0;o.cmdOut=false;o.debt=0;o.reN=o.bkN=0;o.mute=false;
   for(auto&b:v[j].b){Oc c{};c.p=(i8)b.p;c.t=(i8)b.t;c.mv=(i8)clampi(b.mv,0,12);c.f=(u16)((b.fly?OFLY:0)|(b.tok?OTOK:0)|(b.tap?OTAP:0)|(b.sick?OSICK:0)|(b.eng?OENG:0)|(b.cmd?OCMD:0));o.cmdOut|=b.cmd;o.c[o.n++]=c;}
   o.na=(i8)v[j].arts;o.ne=(i8)v[j].encs;q.b=v[j].b;q.life=o.life;q.arts=o.na;q.encs=o.ne;}
  s.monarch=(i8)mon;}
 void turn(int t)override{on();s.turn=t;myTurn(s);}
 void other(int j,int t,bool)override{on();s.turn=t;s.dct=0;s.died=s.nsp=0;s.rkU=false;int w=permIdx(s,WATERSKIN);if(w>=0)s.p[w].tap=0;if(!s.o[j].dead)window(s,j);if(!s.won&&!s.dead)ravFlush(s);endOfTurn(s);}
 void hits(Hit*h)override{for(int j=0;j<3;j++){Opp&o=s.o[j];std::vector<Ob> p;for(int i=0;i<o.n;i++)p.push_back({o.c[i].p,o.c[i].t,(o.c[i].f&ONEUT)!=0});diff(pre[j],o.life,o.dead,p,o.na,o.ne,0,0,CB[j],h[j]);}}
 void suffer(const Hit&h,int j,bool ans)override{on();s.life+=h.gain-h.dmg;if(h.cdmg>0&&s.initv==0)s.initv=(i8)(j+1);if(h.dead||s.life<=0){s.dead=true;s.deadT=s.turn;return;}
  std::vector<int> k=h.kill;std::sort(k.rbegin(),k.rend());if(h.wipe&&(int)k.size()>=19)for(int i=s.nc-1;i>=0;i--)if(std::find(k.begin(),k.end(),i)==k.end())k.push_back(i);std::sort(k.rbegin(),k.rend());int n=0;
  for(int i:k){if(i>=s.nc)continue;if(ans&&!h.wipe&&n++<2&&protect(s,i,0,j,false,false)){if(s.won||s.dead)return;continue;}if(i<s.nc)killMine(s,i,0);if(s.won||s.dead)return;}
  auto lose=[&](int ty){int b=-1;double v=-1;for(int i=0;i<s.np;i++){int id=s.p[i].id;if(!is(id,ty)||is(id,ROCK))continue;double q=pv(s,id);if(q>v){v=q;b=i;}}if(b<0)return;int id=s.p[b].id;if(eqBit(id))attach(s,eqBit(id),-1);if(id==SIEGE)s.siege=0;rmAt(s.p,s.np,b);toGy(s,id);};
  for(int i=0;i<h.arts;i++)lose(ART);for(int i=0;i<h.encs;i++)lose(ENC);endOfTurn(s);}
 void draw1()override{on();draw(s,1);} int monarch()override{return s.monarch;} bool won()override{return s.won;} bool dead()override{return s.dead;} void trace(bool b)override{VERB=b;}};
}
Seat*newEzio(){return new ezio::S();}
void initEzio(const std::string&r){using namespace ezio;initCards();initLands();initRs();if(!loadDeck((r+"/table/work/ezio.txt").c_str(),DECK))exit(2);}
