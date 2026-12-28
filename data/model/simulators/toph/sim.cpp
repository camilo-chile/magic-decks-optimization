#include "pilot.h"
#include <atomic>
// sim.exe <jobs file> <out.bin> [threads]   jobs: one per line: seed0 games pod rem blk thr noise nseed deck(99 ids by index in cards.h, comma separated)
// out: for each job, <games> records of sizeof(Rec). "trace <job line file> <game index>" prints one game.
static const double WDEF[24]={5,1.1,0.4444,1,0.75,1.35,14.4,10,1.6,1,1,8,0.8889,7.65,0.5,0.8,0.9,1,0,3,0.5,0,0.4};
static bool readJob(const std::string&l,u64&seed,int&n,Par&p,std::vector<u16>&d){char b[4096];double r,k,t,no;int pod,ns;if(sscanf(l.c_str(),"%llu %d %d %lf %lf %lf %lf %d %4095s",&seed,&n,&pod,&r,&k,&t,&no,&ns,b)!=9)return false;p.pod=pod;p.rem=r;p.blk=k;p.thr=t;p.noise=no;p.nseed=ns;d.clear();for(char*q=strtok(b,",");q;q=strtok(0,","))d.push_back((u16)atoi(q));return d.size()==99;}
static void setup(const std::vector<u16>&d,const Par&p,const double*w){G.deck=d.data();G.par=p;memcpy(G.par.w,w,sizeof(double)*24);for(int i=0;i<NID;i++){double u=(H4(777+p.nseed,i,5,9)>>11)*(1.0/9007199254740992.0);G.nz[i]=p.noise>0?1+p.noise*(2*u-1):1;}}
int main(int c,char**v){initCards();double w[24];memcpy(w,WDEF,sizeof w);std::vector<std::string> jobs;{std::ifstream f(v[1]);std::string l;while(std::getline(f,l)){if(l.empty())continue;if(l[0]=='W'){int i;double x;if(sscanf(l.c_str()+1,"%d %lf",&i,&x)==2)w[i]=x;continue;}jobs.push_back(l);}}
 if(c>3&&std::string(v[2])=="trace"){u64 sd;int n;Par p;std::vector<u16> d;if(!readJob(jobs[0],sd,n,p,d)){printf("bad job\n");return 1;}setup(d,p,w);VERB=true;play(mix(sd*1000003ULL)+atoi(v[3]));return 0;}
 int thr=c>3?atoi(v[3]):2;struct J{u64 seed;int n;Par p;std::vector<u16> d;size_t off;};std::vector<J> J_;size_t tot=0;for(auto&l:jobs){J j;if(!readJob(l,j.seed,j.n,j.p,j.d)){printf("bad job: %.80s\n",l.c_str());return 1;}j.off=tot;tot+=j.n;J_.push_back(j);}
 std::vector<Rec> R(tot);std::atomic<size_t> next(0);const int CH=200;std::vector<std::pair<int,int>> ch;for(size_t k=0;k<J_.size();k++)for(int a=0;a<J_[k].n;a+=CH)ch.push_back({(int)k,a});
 std::vector<std::thread> T;for(int t=0;t<thr;t++)T.emplace_back([&](){size_t q;while((q=next++)<ch.size()){J&j=J_[ch[q].first];setup(j.d,j.p,w);u64 b=mix(j.seed*1000003ULL);for(int i=ch[q].second;i<std::min(j.n,ch[q].second+CH);i++)R[j.off+i]=play(b+i);}});for(auto&x:T)x.join();
 FILE*f=fopen(v[2],"wb");fwrite(R.data(),sizeof(Rec),tot,f);fclose(f);return 0;}
