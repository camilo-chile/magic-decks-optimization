#include "prelude.h"
// table.exe ROOT GAMES SEED THREADS OUT [rem taxes cap deckA deckB] | table.exe ROOT trace SEED GAME [deckA deckB]
// Four real decks at one table. Each deck is played by the pilot of its own simulator; after each action the changes that it made in the
// other three are carried over to the real players, who may answer with their own cards.
double REMX=1;bool TAXES=true;
static int PA=-1,PB=-1; // duel: only these two decks sit at the table
static const char*NM[4]={"ezio","toph","azula","kilo"};
static Seat*make(int d){return d==0?newEzio():d==1?newToph():d==2?newAzula():newKilo();}
static inline uint64_t mix(uint64_t x){x+=0x9e3779b97f4a7c15ULL;x=(x^(x>>30))*0xbf58476d1ce4e5b9ULL;x=(x^(x>>27))*0x94d049bb133111ebULL;return x^(x>>31);}
struct Game{int seatOf[4];int win=-1,turn=0,winLife=0;int outT[4]={0,0,0,0},place[4]={0,0,0,0},killer[4]={-1,-1,-1,-1},cause[4]={0,0,0,0};double dmg[4][4]={},cdm[4]={};int gone[4]={0,0,0,0};int monT[4]={0,0,0,0};int maxB[4]={0,0,0,0};};
// cause: 1 combat, 2 damage or drain without combat, 3 combo, 4 himself (empty library or his own payments)
struct Table{Seat*d[4];int at[4];int seatOf[4];bool out[4];int mon=-1;Game g;int left=4;bool tr=false;int T=0; // d by deck, at[seat]=deck, mon is a deck
 static int slot(int me,int him){return him<me?him:him-1;} static int abs_(int me,int j){return j<me?j:j+1;}
 void sync(int k){View v[3];int me=seatOf[k];for(int j=0;j<3;j++){int o=at[abs_(me,j)];if(out[o])v[j].dead=true;else d[o]->view(v[j]);v[j].dead|=out[o];}d[k]->sync(v,mon<0||out[mon]?-1:mon==k?0:slot(me,seatOf[mon])+1);}
 void die(int v,int by,int cause){if(out[v])return;out[v]=true;g.outT[v]=T;g.killer[v]=by;g.cause[v]=cause;g.place[v]=left--;if(mon==v)mon=by>=0&&!out[by]?by:-1;if(tr)printf("  ## %s is out (turn %d, by %s, cause %d)\n",NM[v],T,by>=0?NM[by]:"himself",cause);}
 void carry(int k,bool answer){ // what k did to the others
  Hit h[3];d[k]->hits(h);int me=seatOf[k];bool won=d[k]->won();
  for(int j=0;j<3;j++){int v=at[abs_(me,j)];if(out[v])continue;Hit&x=h[j];
   if(tr&&x.any())printf("  -> %s to %s: damage %d (combat %d), gain %d, creatures %d%s, artifacts %d, enchantments %d, counters %d\n",NM[k],NM[v],x.dmg,x.cdmg,x.gain,(int)x.kill.size(),x.wipe?" (wipe)":"",x.arts,x.encs,x.ctr);
   g.dmg[k][v]+=x.dmg;g.cdm[k]+=std::min(x.cdmg,x.dmg);g.gone[k]+=(int)x.kill.size();
   if(x.dead){die(v,k,x.cdmg*2>=x.dmg&&x.cdmg>0?1:x.life>0&&won?3:2);continue;} if(won){die(v,k,3);continue;}
   if(!x.any())continue;sync(v);d[v]->suffer(x,seatOf[k]<seatOf[v]?seatOf[k]:seatOf[k]-1,answer);
   if(x.cdmg>0&&mon==v)mon=k;
   if(d[v]->dead())die(v,k,2);else{Hit b[3];d[v]->hits(b);bool any=false;for(auto&q:b)any|=q.any();if(any&&answer)back(v,b);}}
  if(!out[k]&&d[k]->dead()&&!won)die(k,-1,4);}
 void back(int k,Hit*h){int me=seatOf[k];for(int j=0;j<3;j++){int v=at[abs_(me,j)];if(out[v]||!h[j].any())continue;g.dmg[k][v]+=h[j].dmg;g.gone[k]+=(int)h[j].kill.size();if(h[j].dead){die(v,k,2);continue;}sync(v);d[v]->suffer(h[j],seatOf[k]<seatOf[v]?seatOf[k]:seatOf[k]-1,false);if(d[v]->dead())die(v,k,2);}}
 int next(int s){for(int i=1;i<4;i++){int q=(s+i)%4;if(!out[at[q]])return q;}return -1;}
 void run(uint64_t seed,int perm,int cap){int p[4]={0,1,2,3};for(int i=0;i<perm;i++)std::next_permutation(p,p+4);for(int s=0;s<4;s++){at[s]=p[s];seatOf[p[s]]=s;g.seatOf[p[s]]=s;}if(PA>=0){const int q[2]={perm%2?PB:PA,perm%2?PA:PB};int s=2;for(int k=0;k<4;k++)if(k!=PA&&k!=PB)at[s++]=k;at[0]=q[0];at[1]=q[1];for(int s2=0;s2<4;s2++){seatOf[at[s2]]=s2;g.seatOf[at[s2]]=s2;}left=2;}
  for(int k=0;k<4;k++){out[k]=PA>=0&&k!=PA&&k!=PB;d[k]->trace(tr);d[k]->start(mix(seed*4+k),seatOf[k]);}
  for(T=1;T<=cap&&left>1;T++)for(int s=0;s<4&&left>1;s++){int k=at[s];if(out[k])continue;
    if(tr){printf("=== turn %d %s",T,NM[k]);for(int q=0;q<4;q++){View v;d[q]->view(v);printf(" | %s %d life %d bodies",NM[q],out[q]?0:v.life,v.bodies);}printf("\n");}
    sync(k);d[k]->turn(T);const bool mk=d[k]->monarch()>-2;{int m=d[k]->monarch();if(m>=0)mon=m==0?k:at[abs_(s,m-1)];}
    carry(k,true);if(left<=1)break;if(!out[k]){if(mon==k){g.monT[k]++;if(!mk){d[k]->draw1();if(d[k]->dead())die(k,-1,4);}}View v;d[k]->view(v);g.maxB[k]=std::max(g.maxB[k],v.bodies);}
    int nx=next(s);for(int i=1;i<4&&left>1;i++){int q=(s+i)%4,o=at[q];if(out[o])continue;sync(o);d[o]->other(slot(q,s),T,q==nx);carry(o,true);}}
  g.turn=std::min(T,cap);if(left==1)for(int k=0;k<4;k++)if(!out[k]){g.win=k;g.place[k]=1;View v;d[k]->view(v);g.winLife=v.life;}
  if(left>1)for(int k=0;k<4;k++)if(!out[k])g.place[k]=0;}};
int main(int c,char**v){if(c<5){printf("table ROOT GAMES SEED THREADS OUT [rem taxes cap] | table ROOT trace SEED GAME\n");return 1;}
 std::string root=v[1];std::string m=v[2];if(m!="trace"&&c>6){REMX=atof(v[6]);}if(c>7&&m!="trace")TAXES=atoi(v[7])!=0;int cap=c>8?atoi(v[8]):25;
{int a=m=="trace"?5:9;if(c>a+1){PA=atoi(v[a]);PB=atoi(v[a+1]);}}
 initEzio(root);initToph(root);initAzula(root);initKilo(root);
 auto one=[&](uint64_t seed0,long i,bool tr){Table t;for(int k=0;k<4;k++)t.d[k]=make(k);t.tr=tr;t.run(mix(seed0*1000003ULL)+(uint64_t)(i/24)*24+7*(uint64_t)i,(int)(i%24),cap);for(int k=0;k<4;k++)delete t.d[k];return t.g;};
 if(m=="trace"){setvbuf(stdout,nullptr,_IOFBF,1<<16);Game g=one(strtoull(v[3],0,10),atol(v[4]),true);printf("winner %s turn %d\n",g.win<0?"nobody":NM[g.win],g.turn);return 0;}
 long n=atol(v[2]);uint64_t seed=strtoull(v[3],0,10);int th=atoi(v[4]);std::atomic<long> nx{0},done{0};std::vector<Game> G(n);auto t0=std::chrono::steady_clock::now();
 std::vector<std::thread> W;for(int t=0;t<th;t++)W.emplace_back([&](){for(;;){long q=nx.fetch_add(24);if(q>=n)break;for(long i=q;i<std::min(n,q+24);i++){G[i]=one(seed,i,false);done++;}}});
 std::thread P([&](){double last=0;for(;;){std::this_thread::sleep_for(std::chrono::milliseconds(500));long k=done;double s=std::chrono::duration<double>(std::chrono::steady_clock::now()-t0).count();if(s-last>=10||k>=n){last=s;printf("%ld/%ld games, %.0f s, ETA %.0f s\n",k,n,s,k?s/k*(n-k):0);fflush(stdout);}if(k>=n)break;}});
 for(auto&x:W)x.join();P.join();
 FILE*f=fopen(v[5],"wb");fprintf(f,"game\twin\tturn\twinlife");for(int k=0;k<4;k++)fprintf(f,"\t%s_seat\t%s_place\t%s_out\t%s_killer\t%s_cause\t%s_dmg0\t%s_dmg1\t%s_dmg2\t%s_dmg3\t%s_combat\t%s_gone\t%s_mon\t%s_bodies",NM[k],NM[k],NM[k],NM[k],NM[k],NM[k],NM[k],NM[k],NM[k],NM[k],NM[k],NM[k],NM[k]);fprintf(f,"\n");
 for(long i=0;i<n;i++){Game&g=G[i];fprintf(f,"%ld\t%d\t%d\t%d",i,g.win,g.turn,g.winLife);for(int k=0;k<4;k++)fprintf(f,"\t%d\t%d\t%d\t%d\t%d\t%.0f\t%.0f\t%.0f\t%.0f\t%.0f\t%d\t%d\t%d",g.seatOf[k],g.place[k],g.outT[k],g.killer[k],g.cause[k],g.dmg[k][0],g.dmg[k][1],g.dmg[k][2],g.dmg[k][3],g.cdm[k],g.gone[k],g.monT[k],g.maxB[k]);fprintf(f,"\n");}
 fclose(f);return 0;}
