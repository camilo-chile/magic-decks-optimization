// Shared by the four adapters, included inside the namespace of each engine after its headers.
static bool nameIs(const char*n,std::initializer_list<const char*> l){for(const char*x:l)if(!strcmp(n,x))return true;return false;}
static bool isCounter(const char*n){return nameIs(n,{"Mana Leak","Negate","Swan Song","Narset's Reversal"});}
static bool isInstRem(const char*n){return nameIs(n,{"Swords to Plowshares","Path to Exile","Go for the Throat","Infernal Grasp","Terminate","Assassin's Trophy","Mortify","Stroke of Midnight","Fateful Absence","Beast Within","Chaos Warp","Dispatch","Airbending Lesson","Bitter Triumph","Kolaghan's Command","Snap"});}
static bool isTax(const char*n){return nameIs(n,{"Propaganda","Ghostly Prison"});}
static int profOf(const View&v){int k=v.ctr+v.rem;return k>=2?2:k==1?1:0;} // how reactive the shadow is: what the real player holds
struct Pre{std::vector<Body> b;int life=0,arts=0,encs=0,ctr=0,rem=0;bool dead=false;};
struct Ob{int p,t;bool gone;};
static int clampi(int x,int a,int b){return x<a?a:x>b?b:x;}
static void sortBodies(View&v){v.bodies=(int)v.b.size();std::stable_sort(v.b.begin(),v.b.end(),[](const Body&x,const Body&y){return x.val>y.val;});if(v.b.size()>19)v.b.resize(19);}
// creatures of the shadow that are gone; the engines keep no identity, so bodies are matched by size and then by order
static void diff(const Pre&pre,int life,bool dead,const std::vector<Ob>&post,int arts,int encs,int ctr,int rem,int comb,Hit&h){h=Hit();h.life=life;if(pre.dead)return;
 h.dead=dead;if(life<pre.life)h.dmg=pre.life-life;else h.gain=life-pre.life;h.cdmg=comb;h.arts=std::max(0,pre.arts-arts);h.encs=std::max(0,pre.encs-encs);h.ctr=std::max(0,pre.ctr-ctr);h.rem=std::max(0,pre.rem-rem);
 if(dead||life<=0){h.dead=true;return;}
 std::vector<char> u(pre.b.size(),0);std::vector<int> rest;
 for(size_t i=0;i<post.size();i++){if(post[i].gone)continue;bool f=false;for(size_t k=0;k<pre.b.size()&&!f;k++)if(!u[k]&&pre.b[k].p==post[i].p&&pre.b[k].t==post[i].t){u[k]=1;f=true;}if(!f)rest.push_back((int)i);}
 for(size_t r=0;r<rest.size();r++)for(size_t k=0;k<pre.b.size();k++)if(!u[k]){u[k]=1;break;}
 for(size_t k=0;k<pre.b.size();k++)if(!u[k])h.kill.push_back(pre.b[k].uid);
 h.wipe=h.kill.size()>=3&&h.kill.size()*10>=pre.b.size()*7;}
