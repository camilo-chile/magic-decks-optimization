#pragma once
#include "eng1.h"
static double pv(const State&s,int id);
static double etb(State&s,int id,int ci,bool tok,int tgtO=-1);
static Oc oc(int p,int t,int mv,int f){ return Oc{(i8)p,(i8)t,(i8)mv,0,(u16)f}; }
static int alive(const State&s){int n=0;for(int j=0;j<3;j++)n+=!s.o[j].dead;return n;}
static double oppCheck(State&s,int o,bool byMe=true){ Opp&p=s.o[o]; if(p.dead||(p.life>0&&!p.lost))return 0; p.dead=true;p.n=0;p.ne=p.na=0; if(s.monarch==o+1)s.monarch=byMe?0:-1; if(s.initv==o+1)s.initv=byMe?0:-1;
 double r=40; if(byMe){s.elims++; if(!s.firstElim)s.firstElim=s.turn;} LOG("   *** opponent %d eliminated (%s)\n",o,byMe?"by us":"by others");
 if(byMe&&p.attA&&crIdx(s,RAMSES)>=0&&!s.won){s.won=true;s.winT=s.turn;s.ramWin=1;r+=160;LOG("   *** RAMSES WIN\n");}
 if(!alive(s)&&!s.won){s.won=true;s.winT=s.turn;r+=160;} return r; }
static double drain(State&s,int o,int n){ Opp&p=s.o[o]; if(p.dead)return 0; p.life-=n; s.lostLife=true; return 1.2*n+oppCheck(s,o); }
static bool isRemX(int id); static void bestTgtX(const State&s,int id,int&o,int&t); static double castFree(State&s,int id,int o,int t); static void takeHand(State&s,int id); static double engVal(const State&s,int o); static double ocv(const Oc&c);
static double drainAll(State&s,int n){double r=0;for(int j=0;j<3;j++)r+=drain(s,j,n);return r;}
static void artIn(State&s,int n){ int k=crIdx(s,KAPPA); if(k>=0){addCtr(s,k,n);s.c[k].fl|=TUNB;} int f=0;for(int i=0;i<s.nc;i++)f+=s.c[i].id==FIREW; if(f){LOG("   Reckless Fireweaver: %d\n",n*f);drainAll(s,n*f);} }
static void mkT(State&s,int n){ s.treas+=(i8)n; artIn(s,n); }
static int addCr(State&s,int id,bool tok,int ctr);
static void ravFlush(State&s){ while(s.spk>0){s.spk--;if(s.nc<30){addCr(s,T_SPIR,true,0);LOG("   Spirit Keeper: a Spirit\n");}}  while(s.rav>0){s.rav--;LOG("   Raven Eagle: each opponent loses 1\n");drainAll(s,1);} }
// a creature card in some graveyard for Raven Eagle: Teval's own first (it stops his recursion), else by the turn of the game (opponents' graveyards are not lists here)
static double ravenExile(State&s){ bool ok=false; for(int j=0;j<3&&!ok;j++)if(!s.o[j].dead&&s.o[j].prof==6&&s.o[j].reN>0){s.o[j].reN--;ok=true;} static const double P[8]={0,.05,.1,.3,.5,.7,.8,.9}; if(!ok)ok=UU(s,870,s.turn,s.natt)<P[std::min(7,s.turn)]; if(!ok)return .1; s.clue++; artIn(s,1); LOG("   Raven Eagle: a Clue\n"); return 1.3; }
static bool multiCol(int id){int n=0;for(int i=0;i<5;i++)n+=K[id].cost.c[i]>0;return n>=2;}
static int hx(const State&s,int id); // what our triggers cannot target
static void wpay(State&s,const Oc&c){ if(c.f&OWARD){Cost t;t.g=2;pay(s,&t,1,true);} } // ward {2}; hx() already excludes the target when we cannot pay
static int bestOc(const Opp&p,int req=0,int forb=0){int b=-1;double v=-1;for(int i=0;i<p.n;i++){if((p.c[i].f&req)!=req||(p.c[i].f&forb))continue;double x=ocv(p.c[i]);if(x>v){v=x;b=i;}}return b;}
// a creature leaves the battlefield: a commander comes back after 1 + (times it left) of its owner's turns
static void leaveOpp(State&s,int o,int i,bool forGood=false){ Opp&p=s.o[o]; if(p.c[i].f&OCMD){ p.cmdOut=false; if(forGood)p.cmdGone=true; else {p.cmdD++; p.cmdT=(i8)(s.turn+1+p.cmdD);} } else if(!(p.c[i].f&OTOK))p.debt++; rmAt(p.c,p.n,i); }
static void bncOpp(State&s,int o,int i){ Opp&p=s.o[o]; const Oc c=p.c[i]; leaveOpp(s,o,i); if(!(c.f&(OTOK|OCMD))&&p.bkN<6)p.bk[p.bkN++]=c; }
static double exOpp(State&s,int o,int i,bool forGood=false){ double v=ocv(s.o[o].c[i]); leaveOpp(s,o,i,forGood); return v; }
static double rmOpp(State&s,int o,int i){ Opp&p=s.o[o]; double v=ocv(p.c[i]); if(p.c[i].f&ORES)return .15*v; s.died+=!(p.c[i].f&OTOK); if(!(p.c[i].f&(OTOK|OCMD))&&crIdx(s,RAVENLOFT)>=0)p.hitc++; const Oc dc=p.c[i]; leaveOpp(s,o,i); if(p.prof==6&&!(dc.f&(OTOK|OCMD))&&crIdx(s,RAVENLOFT)<0&&p.reN<4&&UU(s,800+o,s.turn,p.n)<.5)p.re[p.reN++]=dc; return v; }
static double engVal(const State&s,int o){ const Opp&p=s.o[o]; return 3.6+((p.wt==1&&s.turn>=6)?1.5:0); }
static double rmEng(State&s,int o,int kind){ Opp&p=s.o[o]; double v=engVal(s,o); if(kind==0){if(p.ne<=0)return 0;p.ne--;}else{if(p.na<=0)return 0;p.na--;} return v; }
static void addOpp(State&s,int o,Oc c){Opp&p=s.o[o]; if(!p.dead&&p.n<20){p.c[p.n++]=c;if(c.f&OCMD){p.cmdOut=true;p.mute=false;}unAlarm(s);}}
static int addCr(State&s,int id,bool tok,int ctr=0){ if(s.nc>=31)return -1; Cr c{}; c.id=(u16)id;c.ctr=(i8)ctr;c.fl=SICK|(tok?TOK:0); s.c[s.nc++]=c; unAlarm(s); return s.nc-1;}
static int basicFor(const State&s,bool&any); static bool tapsIn(const State&s,int id,int t);
static double draw(State&s,int n);
static void setTap(State&s){}
static double landEnters(State&s,int id,bool tapped,int m=0); // landfall
static bool fetchBasic(State&s,bool tapped){ bool an;int b=basicFor(s,an);if(!b||s.ln>=24)return false;libTake(s,b);landEnters(s,b,tapped);return true; }
static void hayBack(State&s){ for(int j=0;j<3;j++)if(s.hayN>>j&1){Oc c=s.hay[j];c.f&=~OTAP;addOpp(s,j,c);} s.hayN=0; }
static void dropAura(State&s,const Cr&c){ if(c.eq&EQ_TUT){int k=permIdx(s,TUTEL);if(k>=0){rmAt(s.p,s.np,k);toGy(s,TUTEL);}} }
// how: 0 destroyed, 1 exiled, 2 to hand, 3 sacrificed
static void killMine(State&s,int i,int how){ Cr c=s.c[i]; St st0{0,0,0}; if(c.eq&EQ_MASK){Glob g=globs(s);st0=stats(s,g,i,false);} rmAt(s.c,s.nc,i); LOG("      we lose %s (%s)\n",K[c.id].name,how==0?"destroyed":how==1?"exiled":how==2?"to hand":"sacrificed");
 s.revolt=true; bool dies=how==0||how==3; dropAura(s,c); if(c.und){c.id=c.und;c.ctr=std::max(c.ctr,(i8)0);}
 if(dies&&!(c.fl&TOK))s.died++; if(how==1&&!(c.fl&TOK)&&is(c.id,CR)&&!is(c.id,TKN)&&c.id!=EZIO)s.exC++;
 if(how==3&&c.id!=RAKDM&&!(c.fl&TOK)&&crIdx(s,RAKDM)>=0){ int m=K[c.id].mv; LOG("      Rakdos exiles %d cards\n",m); if(s.real)for(int k=0;k<m&&s.nwr<8&&s.nl>0;k++){s.wr[s.nwr]=(u16)LC(s.lib[--s.nl]);s.wrK[s.nwr]=2;s.wrT[s.nwr++]=(i8)(s.mph?s.turn:s.turn+1);} }
 if(dies&&(c.eq&EQ_MASK)&&st0.p>0&&s.life>st0.p+8){s.life-=st0.p;draw(s,st0.p);}
 if(c.id==HAYTHAM&&!(c.fl&TOK))hayBack(s);
 if(dies)switch(c.id){ case STAB:{for(int k=0;k<2&&s.nl>0;k++)toGy(s,LC(s.lib[--s.nl]));draw(s,1);break;} case PATRI:drainAll(s,2);s.life+=2;break; case MITE:s.life+=2;break; case CFARM:s.life+=3;break; case SOLEMN:draw(s,1);break; case STELDER:fetchBasic(s,true);break; }
 if(c.fl&EOT){ if(c.id==ADRESTIA){int k=permIdx(s,ADRESTIA);if(k>=0){rmAt(s.p,s.np,k);if(dies)toGy(s,ADRESTIA);else if(how==2)toHand(s,ADRESTIA);}} else if(c.id==T_ELEM&&dies){for(int k=0;k<s.ln;k++)if(s.l[k].tap||k==s.ln-1){toGy(s,s.l[k].id);rmAt(s.l,s.ln,k);break;}} return; }
 if(c.fl&TOK)return;
 if((c.fl&MALI)&&dies){ int k=addCr(s,c.id,false,1); if(k>=0){s.c[k].fl|=TAP;LOG("      Undying Malice returns %s\n",K[c.id].name);etb(s,c.id,k,false);} return; }
 if(c.id==EZIO){ if(how==2)s.cmdHand=true; else s.cz=true; return; } if(is(c.id,TKN))return;
 if(c.fl&FINAL)return; if(how==2){toHand(s,c.id);return;} if(how==1)return;
 if(c.id==SLASHER&&c.ctr==0&&c.stun==0){int k=addCr(s,SLASHER,false); if(k>=0){s.c[k].stun=2;s.c[k].fl|=TAP;} return;}
 toGy(s,c.id); }
static bool inExile(int id){return id==X_OLAND||id==X_OCR||id==X_OSP;}
static int handN(const State&s){int n=0;for(int i=0;i<s.nh;i++)n+=!inExile(s.hand[i]);return n;}
static int worstHand(const State&s){ int w=-1;double b=1e9; int hl=0; for(int i=0;i<s.nh;i++)hl+=is(s.hand[i],LAND); for(int i=0;i<s.nh;i++){ int id=s.hand[i]; if(inExile(id))continue; double v= is(id,LAND)?((s.ln+hl>6)?.2:(hl>2?2.5:6)):pv(s,id)-.25*std::max(0,K[id].mv-s.ln-1); if(v<b){b=v;w=i;} } return w;}
static void discard(State&s){ int i=worstHand(s); if(i<0)return; LOG("      discard %s\n",K[s.hand[i]].name); toGy(s,s.hand[i]); for(int k=i;k+1<s.nh;k++)s.held[k]=s.held[k+1]; rmAt(s.hand,s.nh,i);}
static int basicFor(const State&s,bool&any){ static const int B[5]={PLAINS,ISLAND,SWAMP,MOUNTAIN,FOREST}; static const int pri[5]={2,0,1,3,4}; u8 h=colorsHave(s); any=false; int best=0;
 for(int k=0;k<5;k++){int c=pri[k]; if(libFind(s,B[c])<0)continue; if(!best)best=B[c]; if(!(h>>c&1)){any=true;return B[c];}} if(best)any=true; return best;}
static double bestGy(State&s,int need,bool toH,int&id){ id=0;double b=0;for(int i=0;i<s.ng;i++){int x=s.gy[i];bool ok= need==0?is(x,CR): need==1?(is(x,CR)&&isA(s,x)): need==2?historic(x): (isA(s,x)||K[x].hasFr); if(!ok)continue; if(need!=2&&is(x,LEG)&&legIn(s,x))continue; double v=pv(s,x); if(toH)v-=.4*K[x].mv; if(is(x,LAND))v=2; if(v>b){b=v;id=x;}} return b;}
static void gyTake(State&s,int id){for(int i=0;i<s.ng;i++)if(s.gy[i]==id){rmAt(s.gy,s.ng,i);return;}}
static double landEnters(State&s,int id,bool tapped,int m){ if(s.ln>=24)return 0; s.l[s.ln++]={(u16)id,(u8)tapped,(u8)m}; double r=0; if(crIdx(s,COBRA)>=0){s.tmana++;r+=1.2;} s.elem+=(crIdx(s,EMBFURY)>=0)+(crIdx(s,EMBINS)>=0); if(permIdx(s,VALAK)>=0){ r+=2; if(s.real&&s.nwr<8&&s.nl>0){s.wr[s.nwr]=(u16)LC(s.lib[--s.nl]);s.wrK[s.nwr]=1;s.wrT[s.nwr++]=0;LOG("      Valakut Exploration exiles %s\n",K[s.wr[s.nwr-1]].name);} } if(s.mph==2&&crIdx(s,MORAUG)>=0){s.morX++;r+=5;} return r; }
static double mill(State&s,int n){ for(int k=0;k<n&&s.nl>0;k++)toGy(s,LC(s.lib[--s.nl])); return .15*n; }
static double enterHist(State&s,int id,bool tok){ if(is(id,ART))artIn(s,1); if(tok||!historic(id)||crIdx(s,ARBAAZ)<0)return 0; s.life++; return drainAll(s,1); }
static double venture(State&s){ s.room++; double r=0; switch(s.room){ case 1:{bool a;int b=basicFor(s,a); if(b){libTake(s,b);toHand(s,b);if(s.real)shuffleLib(s);} r=2;break;}
 case 2:{int k=-1;double v=0;for(int i=0;i<s.nc;i++)if(!(s.c[i].fl&TOK)&&cval(s,i)>v){v=cval(s,i);k=i;} if(k>=0)addCtr(s,k,2); r=2;break;}
 case 3:{int o=-1;for(int j=0;j<3;j++)if(!s.o[j].dead&&(o<0||s.o[j].life<s.o[o].life))o=j; if(o>=0)r=drain(s,o,5);break;}
 case 4: r=draw(s,1);break;
 case 5:{ s.room=0;s.dungeon=true; r=7; if(!s.real)break; int b=-1;double v=0; for(int q=0;q<10&&q<s.nl;q++){int x=s.nl-1-q,id=LC(s.lib[x]); if(is(id,CR)&&pv(s,id)>v&&!(is(id,LEG)&&legIn(s,id))){v=pv(s,id);b=x;}} if(b>=0){int id=LC(s.lib[b]);rmAt(s.lib,s.nl,b);int k=addCr(s,id,false,3);r+=etb(s,id,k,false);r+=enterHist(s,id,false);} shuffleLib(s);break;} }
 LOG("      dungeon room %d\n",s.room); return r; }
static int tutorPick(const State&s,int mode,int S_ok);
static double tval(const State&s,int x);
static void takeHand(State&s,int id){for(int k=0;k<s.nh;k++)if(s.hand[k]==id){for(int q=k;q+1<s.nh;q++)s.held[q]=s.held[q+1];rmAt(s.hand,s.nh,k);return;}}
static void putTop(State&s,int id){ for(int q=98;q>=0;q--){if(LC(q)!=id)continue;bool in=false;for(int z=0;z<s.nl;z++)in|=s.lib[z]==q;if(!in){s.lib[s.nl++]=(u8)q;return;}} }
// look at the top X cards, take the best that fits (mode 0 Assassin, 1 creature or land), the rest to the bottom
static int digTop(State&s,int X,int mode){ int m=std::min(X,s.nl); u8 t[100]; for(int i=0;i<m;i++)t[i]=s.lib[--s.nl]; int b=-1;double bv=-1e9; for(int i=0;i<m;i++){int x=LC(t[i]); if(mode==0?!(isA(s,x)||is(x,VEH)):!(is(x,CR)||is(x,LAND)))continue; double v=tval(s,x); if(v>bv){bv=v;b=i;}} int got=0; if(b>=0){got=LC(t[b]);toHand(s,got);rmAt(t,m,b);} for(int i=s.nl-1;i>=0;i--)s.lib[i+m]=s.lib[i]; for(int i=0;i<m;i++)s.lib[i]=t[i]; s.nl+=m; LOG("      looks at %d cards, takes %s\n",X,K[got].name); return got; }
// one copy of a triggered ability: Strionic Resonator {2}, Lithoform Engine {2}, Return the Favor {1}{R}{R} (from the hand, only if allowed)
static bool copyTrig(State&s,bool rf){ Cost two;two.g=2; for(int id:{(int)STRION,(int)ENGINE}){int k=permIdx(s,id); if(k>=0&&!s.p[k].tap){ if(pay(s,&two,1,true)){s.p[k].tap=1;LOG("      %s copies a trigger\n",K[id].name);return true;} } }
 if(rf&&inHand(s,RETFAV)&&pay(s,&K[RETFAV].cost,1,true)){takeHand(s,RETFAV);toGy(s,RETFAV);LOG("      Return the Favor copies a trigger\n");return true;} return false; }
static double etb1(State&s,int id,int ci,bool tok,int tgtO); static bool isRemX(int id); static void bestTgtX(const State&s,int id,int&o,int&t); static double castFree(State&s,int id,int o,int t);
static double etb(State&s,int id,int ci,bool tok,int tgtO){ double r=etb1(s,id,ci,tok,tgtO); if(permIdx(s,UPRISING)>=0){ if(ci>=0&&ci<s.nc&&s.c[ci].id==id){Glob g=globs(s);if(stats(s,g,ci,true).p>=4)r+=draw(s,1);} if(id==EARTHK)r+=draw(s,1); } if(is(id,LEG)&&permIdx(s,ANNIE)>=0&&(id==ADEWALE||id==HAYTHAM||id==LAYLA||id==VENSER||id==EARTHK))r+=.9*etb1(s,id,ci,tok,-1); if(id==ADEWALE||id==LINV||id==NEKRA||id==SPHINX||id==HARLEQ||id==RAVENLOFT||id==HAYTHAM||id==LAYLA||id==VENSER){ for(int k=0;k<3&&r>=2.2;k++){ if(permIdx(s,STRION)<0&&permIdx(s,ENGINE)<0&&!(id==SPHINX&&inHand(s,RETFAV)))break; if(id==SPHINX){bool any=false;for(int j=0;j<3;j++)any|=!s.o[j].dead&&s.o[j].life>16;if(!any)break;} if(id==NEKRA||id==VENSER){double b=0;for(int j=0;j<3;j++){int q=bestOc(s.o[j]);if(q>=0)b=std::max(b,ocv(s.o[j].c[q]));}if(b<2.4)break;} if(!copyTrig(s,id==SPHINX))break; r+=etb1(s,id,ci,tok,-1);} } return r; }
static double etb1(State&s,int id,int ci,bool tok,int tgtO){ double r=0; switch(id){
 case ADEWALE: if(s.real)digTop(s,6,0); r=crIdx(s,ROSHAN)>=0?4:3.5; break;
 case ZUKOC: s.zuk=0; break;
 case HARLEQ: r=draw(s,1)-.3; s.life--; break;
 case KINDLY: r=draw(s,1); break; case OVERSEER: r=draw(s,1)+.2; s.life++; break; case SOLEMN: r=3.5; if(s.real){fetchBasic(s,true);shuffleLib(s);} break;
 case TROPHYM:{ int x=tutorPick(s,4,1); r=x?4:0; if(x&&s.real){libTake(s,x);toHand(s,x);shuffleLib(s);} break;}
 case JAILER: case NSHADE: case ROOFA:{ int X=0; if(id==NSHADE)for(int k=0;k<s.nh;k++)X+=K[s.hand[k]].cost.c[2]>0; if(id==ROOFA&&!(s.real?UU(s,640,s.turn,s.nc)<.5:true))break; double bv=0;int bo=-1,bi=-1; for(int j=0;j<3;j++){if(s.o[j].dead)continue;for(int i=0;i<s.o[j].n;i++){Oc&c=s.o[j].c[i];if(c.f&hx(s,id))continue;if(id==JAILER&&((c.f&OTOK)||c.mv<3))continue;if(id==NSHADE&&c.t>X)continue;if(id==ROOFA&&(c.f&(ORES|OTOK)))continue;double v=ocv(c);if(v>bv){bv=v;bo=j;bi=i;}} if(id==JAILER&&s.o[j].ne+s.o[j].na>0&&engVal(s,j)>bv){bv=engVal(s,j);bo=j;bi=s.o[j].ne>0?40:41;}} if(id==ROOFA)bv*=.5; if(bo>=0){ if(bi>=40)r=rmEng(s,bo,bi-40); else {wpay(s,s.o[bo].c[bi]);r=id==JAILER?exOpp(s,bo,bi):rmOpp(s,bo,bi); if(id==ROOFA)r*=s.real?1:.5;} LOG("      %s removes a permanent of opp %d\n",K[id].name,bo);} break;}
 case VANDAL:{ int o=-1;double bv=0;for(int j=0;j<3;j++)if(!s.o[j].dead&&s.o[j].ne+s.o[j].na>0&&engVal(s,j)>bv){bv=engVal(s,j);o=j;} int g=-1;double gv=1e9;for(int k=0;k<s.ng;k++)if(is(s.gy[k],CR)&&K[s.gy[k]].val<gv){gv=K[s.gy[k]].val;g=k;} if(o>=0&&g>=0){rmAt(s.gy,s.ng,g);r=rmEng(s,o,s.o[o].ne>0?0:1);LOG("      Vandal exiles an engine of opp %d\n",o);} break;}
 case EARTHK:{int q=addCr(s,T_BEAR,true);(void)q;r=4;break;}
 case TORTOISE:{ r=3; if(s.real){mill(s,3);for(int k=s.ng-1;k>=0;k--)if(is(s.gy[k],LAND)){int x=s.gy[k];rmAt(s.gy,s.ng,k);landEnters(s,x,true);LOG("      Tortoise returns %s\n",K[x].name);break;}} break;}
 case GODO:{ int b=0;double bv=0;for(int i=0;i<s.nl;i++){int x=LC(s.lib[i]);if(!is(x,EQP)||x==TUTEL||permIdx(s,x)>=0)continue;double v=K[x].val+K[x].mv*.3+(x==HELMH?6:0);if(v>bv){bv=v;b=x;}} if(b){r=bv; libTake(s,b);if(s.np<30)s.p[s.np++]={(u16)b,0,0};artIn(s,1);LOG("      Godo finds %s\n",K[b].name);if(s.real)shuffleLib(s);} break;}
 case METAM:{ int b=-1;double bv=0;bool op=false;int bo=0; for(int i=0;i<s.nc;i++){int x=s.c[i].id;if(i==ci||x==T_FDN||is(x,LEG)||(s.c[i].fl&EOT))continue;double v=K[x].val+(x==SPHINX?3:x==RAVENLOFT||x==THORN?1:0);if(v>bv){bv=v;b=i;}} for(int j=0;j<3;j++){int q=bestOc(s.o[j]);if(q>=0&&ocv(s.o[j].c[q])*.9>bv&&!(s.o[j].c[q].f&OTOK)){bv=ocv(s.o[j].c[q])*.9;b=q;op=true;bo=j;}} if(ci<0||b<0){r=-3;if(ci>=0)killMine(s,ci,0);break;} if(op){s.c[ci].tp=0;s.c[ci].ctr=0;Oc&c=s.o[bo].c[b];s.c[ci].id=X_OCR;s.c[ci].und=METAM;s.c[ci].ctr=(i8)(c.p-3);if(c.f&OFLY)s.c[ci].eq|=0;r=bv-3;} else {int x=s.c[b].id;s.c[ci].id=(u16)x;s.c[ci].und=METAM;r=bv-3+etb1(s,x,ci,true,-1);} LOG("      Metamorph copies %s\n",K[s.c[ci].id].name); break;}
 case GEARH:{ int bi=-1;double bv=0;int bo=-1,bt=-1; for(int k=0;k<s.ng;k++){int x=s.gy[k];double v=0;int o=-1,t=-1; if(isRemX(x)&&is(x,INS)){bestTgtX(s,x,o,t);if(o>=0)v=t>=40?engVal(s,o):ocv(s.o[o].c[t]);} else if(x==FOF)v=7;else if(x==BIGSCORE)v=6;else if(x==ESCDET||x==OPT||x==CONSIDER||x==ENERGYB)v=3; if(v>bv){bv=v;bi=k;bo=o;bt=t;}} if(bi>=0){int x=s.gy[bi];rmAt(s.gy,s.ng,bi);LOG("      Gearhulk casts %s\n",K[x].name);r=castFree(s,x,bo,bt);} break;}
 case TYLEEC:{ int bo=-1,b=-1;double bv=0;for(int j=0;j<3;j++){int q=s.o[j].dead?-1:bestOc(s.o[j],0,hx(s,id));if(q>=0&&ocv(s.o[j].c[q])>bv){bv=ocv(s.o[j].c[q]);bo=j;b=q;}} if(b>=0){Oc&c=s.o[bo].c[b];wpay(s,c);r=.5*bv;c.f|=OTAP;c.st=100;LOG("      Ty Lee holds a %d/%d of opp %d\n",c.p,c.t,bo);} break;}
 case HERALD:{ int bo=-1,b=-1;double bv=0;for(int j=0;j<3;j++){int q=s.o[j].dead?-1:bestOc(s.o[j],0,hx(s,id)|OTAP);if(q>=0&&ocv(s.o[j].c[q])>bv){bv=ocv(s.o[j].c[q]);bo=j;b=q;}} if(b>=0){Oc&c=s.o[bo].c[b];wpay(s,c);r=.5;c.f|=OTAP;LOG("      Nebelgast Herald taps a %d/%d of opp %d\n",c.p,c.t,bo);} break;}
 case THORN: if(s.monarch!=0)r=3; s.monarch=0; break;
 case LINV:{ bool as=false;for(int i=0;i<s.nc;i++)as|=isA(s,s.c[i].id); r=as?5:3; if(s.real){int x=tutorPick(s,2,1);if(x){libTake(s,x);if(as){toHand(s,x);shuffleLib(s);}else{shuffleLib(s);putTop(s,x);}LOG("      Inventor finds %s\n",K[x].name);}} break;}
 case NEKRA:case VENSER:{ int o=tgtO,b=-1; int fb=(id==NEKRA?(OBA|OART|ORES):0)|hx(s,id); if(o>=0&&!s.o[o].dead)b=bestOc(s.o[o],0,fb); if(b<0){double bv=0;for(int j=0;j<3;j++){if(s.o[j].dead)continue;int q=bestOc(s.o[j],0,fb);if(q>=0&&ocv(s.o[j].c[q])>bv){bv=ocv(s.o[j].c[q]);o=j;b=q;}}} if(b>=0){wpay(s,s.o[o].c[b]);LOG("      %s removes a %d/%d of opp %d\n",K[id].name,s.o[o].c[b].p,s.o[o].c[b].t,o); if(id==NEKRA)r=rmOpp(s,o,b); else {r=((s.o[o].c[b].f&(OTOK|OCMD))?.8:.4)*ocv(s.o[o].c[b]);bncOpp(s,o,b);}} break;}
 case EVIE: case JACOB:{int q=id==EVIE?JACOB:EVIE; if(libFind(s,q)>=0){ r=id==EVIE?4.5:3; if(s.real){libTake(s,q);toHand(s,q);shuffleLib(s);} } break;}
 case LAYLA:{int g;double v=bestGy(s,2,true,g); if(g){r=std::min(4.0,.6*v); gyTake(s,g);toHand(s,g);LOG("      Layla returns %s\n",K[g].name);} break;}
 case QUEEN: s.monarch=0; break; case REAGLE: r=ravenExile(s); break;
 case DAILI: for(int k=0;k<std::min(2,(int)s.ln)&&s.nc<30;k++){int q=addCr(s,T_EARTH,true);if(q>=0){s.c[q].ctr=1;r+=.8;}} break;
 case RAVENLOFT: s.initv=0; r=venture(s); break;
 case HAYTHAM: if(tok)break; for(int j=0;j<3;j++){Opp&p=s.o[j]; if(p.dead)continue;int b=bestOc(p,0,hx(s,HAYTHAM));if(b<0)continue; if(!(p.c[b].f&(OTOK|OCMD))){s.hay[j]=p.c[b];s.hayN|=1<<j;} r+=.8*ocv(p.c[b]); wpay(s,p.c[b]); leaveOpp(s,j,b);} break;
 case SPHINX:{int o=tgtO; if(o<0)for(int j=0;j<3;j++)if(!s.o[j].dead&&(o<0||s.o[j].life>s.o[o].life))o=j; if(o>=0&&!s.o[o].dead&&s.o[o].life>10){r=.6*(s.o[o].life-10);s.o[o].life=10;s.lostLife=true;LOG("      Sphinx sets opp %d to 10\n",o);} break;} }
 return r; }
// ---------- combat
static bool canBlk(const Oc&b,int kw,int ap=99){ if((b.f&(OTAP|ONEUT))||b.st)return false; if((kw&PBIG)&&b.p>ap)return false; if(kw&UNB)return false; if((kw&FLY)&&!(b.f&OFLY))return false; if((kw&SKK)&&b.p>=3)return false; if((kw&FEAR)&&!(b.f&(OBA|OART)))return false; return true;}
static bool hasIsland(const State&s,int o){ const Opp&p=s.o[o]; if(!(p.colors&2))return false; const double q=p.prof==4?.206:p.prof==6?.116:p.prof==5?.078:.15; return UU(s,880+o,0,0)<1-std::pow(1-q,7+s.turn); }
static double sagaIn(State&s,int id);
static double lifeW(int life){return 1+.5*std::max(0,40-std::max(0,life))/40.0;}
// price of tapping a creature that could block: higher when the strongest attack we may face gets near our life total
static double tapPen(const State&s){ double E=0; for(int j=0;j<3;j++){if(s.o[j].dead)continue;double e=0;int k=0;for(int i=0;i<s.o[j].n;i++){const Oc&c=s.o[j].c[i];if(c.f&ONEUT)continue;if(!(c.f&OTOK)){e+=c.p*.6;k++;}else e+=.25;} int tax=(permIdx(s,PROPAGANDA)>=0)+(permIdx(s,PRISON)>=0); if(tax)e*=.5; E=std::max(E,e);} double x=(E*1.6-(s.life-G.par.pb))/12; return .25+G.par.pk*std::min(1.0,std::max(0.0,x)); }
static double fetchN(State&s,int n){ double r=0; for(int k=0;k<n;k++){ if(s.real){if(!fetchBasic(s,true))break;} r+=2.2; } if(s.real&&n)shuffleLib(s); return r; }
// attack triggers of the added cards; mask = attackers
static bool atkTrig(int id){ switch(id){case ALTAIR:case AGATE:case MENTOR:case COMBMAN:case EZIOBN:case IROH:case MUSIC:case APPAC:case SOKKA:case GODO:case ADRESTIA:case REAGLE:case DAILI:case TORTOISE:case TYLEE:case T_SOLD:case FLAZ:case OZAI:return true;} return false; }
static int floatAll(State&s){ int n=untappedMana(s)-std::min(8,(int)s.fire); for(int i=0;i<s.ln;i++)s.l[i].tap=1; for(int i=0;i<s.np;i++)if(is(s.p[i].id,ROCK)&&s.p[i].id!=PRISM&&s.p[i].id!=BARRELS)s.p[i].tap=1; return std::max(0,n-s.treas); } // Ozai: the mana of lands and mana rocks stays in the pool as red mana
// Fire Lord Azula attacks: every instant we can pay now is copied
static void azulaCast(State&s){ if(!s.real)return; for(int it=0;it<3;it++){ int bx=0,bo=-1,bt=-1;double bv=2.4; for(int i=0;i<s.nh;i++){int x=s.hand[i];if(!is(x,INS))continue;double v=0;int q=-1,t=-1; if(isRemX(x)){bestTgtX(s,x,q,t);if(q>=0)v=t>=40?engVal(s,q):ocv(s.o[q].c[t]);} else if(x==FOF)v=6;else if(x==THIRST||x==BIGSCORE)v=5;else if(x==FRANTIC||x==OPT||x==CONSIDER||x==ENERGYB||x==ESCDET)v=3; if(v<=bv||!pay(s,&K[x].cost,1,false,false))continue; bv=v;bx=x;bo=q;bt=t;} if(!bx)return; pay(s,&K[bx].cost,1,true,false); takeHand(s,bx); toGy(s,bx); LOG("   Azula copies %s\n",K[bx].name); for(int k=0;k<2;k++){castFree(s,bx,bo,bt); if(isRemX(bx)){bestTgtX(s,bx,bo,bt);if(bo<0)break;}} } }
static double attackTriggers(State&s,int o,u32&mask){ double sc=0; Opp&p=s.o[o]; for(int i=0;i<s.nc;i++)if((mask>>i&1)&&isAc(s,s.c[i]))p.attA=true; int n=popc(mask); bool ann=permIdx(s,ANNIE)>=0; bool mor=crIdx(s,MORAUG)>=0; int artA=0;
 if(s.otho3){int k=0;for(int i=0;i<s.nc;i++)if((mask>>i&1)&&isAc(s,s.c[i]))k++;for(;k>0;k--){int q=addCr(s,T_ASSN,true);if(q<0)break;s.c[q].fl|=TAP|ATT;mask|=1u<<q;sc+=1.5;}}
 { int k=permIdx(s,LRS); if(k>=0){s.p[k].ctr++;sc+=1.5;} k=permIdx(s,TBOOTH); if(k>=0&&(s.p[k].ctr&2)){ Glob g=globs(s);int b=-1,bp=0;for(int i=0;i<s.nc;i++)if(mask>>i&1){St st=stats(s,g,i,true);if(!(st.kw&DS)&&st.p>bp){bp=st.p;b=i;}} if(b>=0)s.c[b].fl|=TDS; }
  if(crIdx(s,LADV)>=0){ Cost q=mk("1R"); int b=-1;double bv=0;for(int k2=0;k2<p.n;k2++)if(!(p.c[k2].f&(OTAP|ONEUT|hx(s,LADV)))&&!p.c[k2].st&&1+p.c[k2].t>bv){bv=1+p.c[k2].t;b=k2;} if(b>=0&&pay(s,&q,1,true))p.c[b].f|=OTAP; } }
 const int fb=permIdx(s,FBASC); bool azu=false;
 for(int i=0;i<s.nc;i++)if((mask>>i&1)&&!(s.c[i].fl&ALT)){ Cr&c=s.c[i]; int d=(ann&&isLeg(c))?2:1; if(fb>=0&&atkTrig(c.id)){ for(int q=d;q>0;q--){s.p[fb].ctr=(i8)std::min(99,s.p[fb].ctr+1);if(s.p[fb].ctr>=4)d++;} sc+=.5; } (void)mor; c.na++; if(c.eq&EQ_TUT)addCtr(s,i,c.ctr); artA+=is(c.id,ART);
  switch(c.id){ case AGATE: for(int q=0;q<d;q++){sc+=drain(s,o,1)+.3; s.life++;} break; case T_SOLD: s.fire+=(i8)d; break; case FLAZ: s.fire+=(i8)(2*d); azu=true; break;
   case OZAI: s.fire=(i8)std::min(40,s.fire+4*d); { bool bl=false;for(int k=0;k<p.n;k++)bl|=!(p.c[k].f&(OTAP|ONEUT|OFLY))&&!p.c[k].st; if(bl&&s.fire<6&&untappedMana(s)>=6){s.fire+=(i8)floatAll(s);sc-=1;} } break;
   case CULLER:{ if(s.treas>0){s.treas--;sc+=draw(s,1)-1.2;break;} int w=-1;double wv=1.9;for(int k=0;k<s.nc;k++)if(k!=i&&!(mask>>k&1)&&cval(s,k)<wv){wv=cval(s,k);w=k;} if(w>=0&&w>i){sc+=draw(s,1)-wv;killMine(s,w,3);u32 lo=mask&((1u<<w)-1),hi=mask>>(w+1);mask=lo|(hi<<w);} break;}
   case MENTOR:{ Glob g=globs(s);int b=-1,bp=-1;for(int k=0;k<s.nc;k++)if(k!=i&&(mask>>k&1)&&isAc(s,s.c[k])){St st=stats(s,g,k,true);if(!(st.kw&DT)&&st.p>bp){bp=st.p;b=k;}} if(b>=0)s.c[b].fl|=TDT; break;}
   case COMBMAN:{ Glob g=globs(s);int P=stats(s,g,i,true).p;for(int q=0;q<d;q++){ if(p.life>P+8)sc+=drain(s,o,P);else{int b=bestOc(p,0,hx(s,COMBMAN)|ORES);double cv=b>=0?ocv(p.c[b]):0,ev=p.ne+p.na>0?engVal(s,o):0;if(p.life>P&&std::max(cv,ev)<=2.5)sc+=drain(s,o,P);else if(cv>=ev&&cv>0){wpay(s,p.c[b]);sc+=rmOpp(s,o,b);}else if(ev>0)sc+=rmEng(s,o,p.ne>0?0:1);else if(p.lands>0){p.lands--;p.xc=0;sc+=1.5;}else sc+=drain(s,o,P);} if(p.dead)break;} break;}
   case EZIOBN: for(int q=0;q<d;q++)addCtr(s,i,1); sc+=.8; break;
   case IROH: for(int k=0;k<s.nc;k++)if(mask>>k&1){s.c[k].tp+=d;s.c[k].tt+=d;} break; case MUSIC: for(int k=0;k<s.nc;k++)s.c[k].tp++; break;
   case APPAC:{ Glob g=globs(s);for(int q=0;q<d;q++){int b=-1,bp=0;for(int k=0;k<s.nc;k++)if(k!=i&&(mask>>k&1)){St st=stats(s,g,k,true);if(!(st.kw&(FLY|UNB))&&st.p>bp){bp=st.p;b=k;}} if(b>=0)s.c[b].fl|=TFLY;} break;}
   case SOKKA: if(n>=2){sc+=draw(s,d);} break;
   case GODO: if(!s.godoU){s.godoU=true;s.godoX=true;sc+=2;} break;
   case ADRESTIA: if(c.fl&WASATT)sc+=draw(s,d); break; case REAGLE: for(int q=0;q<d;q++)sc+=ravenExile(s); break;
   case DAILI:{int X=0;for(int k=0;k<s.nc;k++)X+=s.c[k].ctr>0; if(X)for(int q=0;q<d;q++){s.life+=X;sc+=.3*X+drainAll(s,X);LOG("   Dai Li Agents: %d\n",X);} break;}
   case TORTOISE: sc+=2; if(s.real)etb1(s,TORTOISE,i,true,-1); break;
   case TYLEE:{ Cost one;one.g=1; int b=-1;double bv=0;for(int k=0;k<p.n;k++)if(!(p.c[k].f&(OTAP|OHEX))&&ocv(p.c[k])>bv){bv=ocv(p.c[k]);b=k;} if(b>=0&&pay(s,&one,1,true))p.c[b].f|=OTAP; break;} } if(p.dead)return sc; }
 if(crIdx(s,ALIBOU)>=0&&artA){int X=0;for(int i=0;i<s.np;i++)X+=is(s.p[i].id,ART)&&s.p[i].tap;for(int i=0;i<s.nc;i++)X+=is(s.c[i].id,ART)&&((mask>>i&1)||(s.c[i].fl&TAP));if(X)sc+=drain(s,o,X)+.2*X;}
 if(crIdx(s,EARTHK)>=0){Glob g=globs(s);int k=0;for(int i=0;i<s.nc;i++)if(mask>>i&1)k+=stats(s,g,i,true).p>=4;if(ann)k*=2;if(k)sc+=fetchN(s,std::min(k,8));}
 if(azu&&!p.dead)azulaCast(s);
 return sc; }
struct Atk{int i; St st; double th; i8 b[3]; i8 nb; int dmgIn; bool dead;};
static double doAttack(State&s,int o,u32 mask,u32*died=nullptr){
 Opp&p=s.o[o]; double sc=0; Glob g=globs(s); Atk a[32]; int na=0; int nc0=s.nc;
 const bool ann=permIdx(s,ANNIE)>=0;
 for(int i=0;i<nc0;i++)if(mask>>i&1&&s.c[i].id==ALTAIR&&!(s.c[i].fl&ALT))for(int rep=0;rep<(ann&&isLeg(s.c[i])?2:1)+(permIdx(s,FBASC)>=0&&s.p[permIdx(s,FBASC)].ctr>=3);rep++){ // Altair trigger
  int bi=-1;double bv=0;for(int k=0;k<s.ng;k++){int x=s.gy[k];if(is(x,CR)&&isA(s,x)&&K[x].val>bv){bv=K[x].val;bi=k;}} if(bi>=0){if(s.nm<20)s.mem[s.nm++]=s.gy[bi];rmAt(s.gy,s.ng,bi);sc+=2;}
  for(int k=0;k<s.nm;k++){int x=s.mem[k]; if(is(x,LEG)&&legIn(s,x))continue; int q=addCr(s,x,true); if(q<0)break; s.c[q].fl|=ALT|TAP; mask|=1u<<q; if(x!=EVIE&&x!=JACOB)sc+=.5*etb(s,x,q,true);} g=globs(s); }
 sc+=attackTriggers(s,o,mask); g=globs(s);
 bool dngr=s.dungeon; const double tpen=G.par.pk>0?tapPen(s):.25*(s.life<20?3:1);
 for(int i=0;i<s.nc;i++)if(mask>>i&1){ Cr&c=s.c[i]; if(s.rev2&&isAc(s,c)&&!(c.fl&ALT))addCtr(s,i,1); St st=stats(s,g,i,true); if((st.kw&ISLW)&&hasIsland(s,o))st.kw|=UNB; if(!(c.fl&ALT)){ if(!(st.kw&VIG)&&!(c.id==GODO&&s.godoX)){c.fl|=TAP; sc-=tpen; if(c.id==ROYAL)sc-=1.5; if(c.id==CULT)sc-=1.2; if(c.id==EVIE)sc-=.5;} c.fl|=ATT; if(c.id==EZIO&&!(c.fl&(TOK|HERO))){int tq=permIdx(s,TOME);if(tq>=0){s.p[tq].ctr++;sc+=1.5;}} if(isAc(s,c))p.attA=true; }
  if(isAc(s,c))p.attA=true; if(c.id==RAVENLOFT&&dngr&&p.hitc>0)sc+=drain(s,o,p.hitc); a[na++]={i,st,0,{-1,-1,-1},0,0,false}; }
 if(p.dead||na==0)return sc;
 int tot=0;bool ez=false;for(int k=0;k<na;k++){int d=std::max(0,a[k].st.p)*((a[k].st.kw&DS)?2:1);tot+=d;if(s.c[a[k].i].id==EZIO&&!s.c[a[k].i].und)ez=true;}
 bool ezk=ez&&p.life-tot<=10&&untappedMana(s)>=5; bool danger=tot>=p.life||ezk;
 for(int k=0;k<na;k++){int id=s.c[a[k].i].id;double t=std::max(0,a[k].st.p)*((a[k].st.kw&DS)?2:1); if(isAc(s,s.c[a[k].i]))t+=1.5; if(id==EZIO)t+=ezk?50:2; if(id==SLASHER)t+=p.life*.25; if(id==ETRATAS)t+=3; if(id==BLADEV)t+=2; a[k].th=t;}
 // blocks
 int ord[32];for(int k=0;k<na;k++)ord[k]=k;std::stable_sort(ord,ord+na,[&](int x,int y){return a[x].th>a[y].th;});
 bool used[20]={0};int ntok=0;for(int i=0;i<p.n;i++)ntok+=(p.c[i].f&OTOK)&&!(p.c[i].f&OTAP);int bud=danger?99:(ntok+1)/2;
 for(int q=0;q<na;q++){ Atk&A=a[ord[q]]; int cand[20],n=0;for(int i=0;i<p.n;i++)if(!used[i]&&canBlk(p.c[i],A.st.kw,A.st.p))cand[n++]=i; int need=(A.st.kw&MEN)?2:1; if(n<need)continue;
  double av=cval(s,A.i); bool fs=A.st.kw&(FS|DS),dt=A.st.kw&DT; int ap=std::max(0,A.st.p);
  int bi=-1,bj=-1,br=0;double bc=1e9;
  if(need==1){ for(int x=0;x<n;x++){Oc&b=p.c[cand[x]];bool dies=ap>0&&(ap>=b.t||dt);bool kills=b.p>=A.st.t&&!(fs&&dies);int rk=0; if(kills&&!dies)rk=4;else if(!dies)rk=3;else if(kills&&ocv(b)<=av+.5)rk=2;else if(danger||((b.f&OTOK)&&bud>=1&&A.th>=3))rk=1; if(!rk)continue; if(rk>br||(rk==br&&ocv(b)<bc)){br=rk;bc=ocv(b);bi=cand[x];}} }
  else { int m=std::min(n,9); for(int x=0;x<m;x++)for(int y=x+1;y<m;y++){Oc&b=p.c[cand[x]],&c=p.c[cand[y]]; Oc*lo=b.t<=c.t?&b:&c,*hi=b.t<=c.t?&c:&b; int nd=0;double lost=0; int need1=dt?1:lo->t,need2=dt?1:hi->t; if(ap>=need1&&ap>0){nd=1;lost=ocv(*lo);if(ap>=need1+need2){nd=2;lost+=ocv(*hi);}}
    int pw=b.p+c.p; if(fs)pw= nd==2?0:nd==1?hi->p:pw; bool kills=pw>=A.st.t; int tk=((b.f&OTOK)!=0)+((c.f&OTOK)!=0); int rk=0; if(kills&&nd==0)rk=4;else if(nd==0)rk=3;else if(kills&&lost<=av+.5)rk=2;else if(danger||(tk==2&&bud>=2&&A.th>=4))rk=1; if(!rk)continue; double cc=lost+.01*(ocv(b)+ocv(c)); if(rk>br||(rk==br&&cc<bc)){br=rk;bc=cc;bi=cand[x];bj=cand[y];}} }
  if(br){A.b[A.nb++]=(i8)bi;used[bi]=true;if(bj>=0){A.b[A.nb++]=(i8)bj;used[bj]=true;} if(br==1)bud-=A.nb;} }
 // Senu comes back attacking when a legendary attacker is not blocked
 if(s.senu&&na<31&&s.nc<31)for(int k=0;k<na;k++)if(isLeg(s.c[a[k].i])&&!a[k].nb){ int q=addCr(s,SENU,false); if(q>=0){s.senu=false;s.c[q].fl|=ATT;Glob g2=globs(s);a[na++]={q,stats(s,g2,q,true),0,{-1,-1,-1},0,0,false};sc+=3;LOG("   Senu returns attacking\n");} break; }
 // damage
 int bt[20];bool bd[20]={0},bx[20]={0};for(int i=0;i<p.n;i++)bt[i]=p.c[i].t; bool leave=false; bool etGone=false,exOnly=false; int extraTok=0; int saga=0; int startLife=p.life;
 bool blade=crIdx(s,BLADEV)>=0; int asc=permIdx(s,ASCENSION); bool pir=permIdx(s,PIRACY)>=0; bool aya=crIdx(s,AYA)>=0,etf=crIdx(s,ETRATAF)>=0,jac=crIdx(s,JACOB)>=0,lay=crIdx(s,LAYLA)>=0; bool sj=s.siege==1&&permIdx(s,SIEGE)>=0;
 auto addT=[&](int id){int q=addCr(s,id,true);extraTok++;return q;};
 if(VERB&&s.real){printf("   attack opp %d life %d, %d blockers:",o,p.life,p.n);for(int k=0;k<na;k++)printf(" %s(%d/%d%s)",K[s.c[a[k].i].id].name,a[k].st.p,a[k].st.t,a[k].nb?" BLOCKED":"");printf("\n");}
 for(int step=1;step<=2&&!s.won&&!p.dead;step++){
  int conn[32],cd[32],ncn=0; bool blkAlive[20];for(int i=0;i<p.n;i++)blkAlive[i]=!bd[i];
  for(int k=0;k<na;k++){Atk&A=a[k]; if(A.dead)continue; bool f=(A.st.kw&FS)!=0,d=(A.st.kw&DS)!=0; bool deals=step==1?(f||d):(!f||d);
   if(step==2)for(int x=0;x<A.nb&&A.nb<9;x++)if(blkAlive[A.b[x]])A.dmgIn+=p.c[A.b[x]].p;
   if(!deals)continue; int ap=std::max(0,A.st.p+s.pump); if(ap<=0)continue; int thr=0;
   if(!A.nb||A.nb==9)thr=ap; else { int rem=ap; for(int x=0;x<A.nb&&rem>0;x++){int b=A.b[x]; if(bd[b])continue; int l=(A.st.kw&DT)?1:bt[b]; if(rem>=l){bd[b]=true;rem-=l;}else{bt[b]-=rem;rem=0;}} if(A.st.kw&TRM)thr=rem; s.c[A.i].fl|=DEALT; if(A.st.kw&LL)s.life+=ap-thr; }
   if(thr>0){conn[ncn]=k;cd[ncn++]=thr;} }
  if(step==2)for(int k=0;k<na;k++)if(a[k].dmgIn>=a[k].st.t&&a[k].nb&&a[k].nb<9&&!(a[k].st.kw&IND))a[k].dead=true;
  if(!ncn)continue; bool asnHit=false,ntHit=false; int ezHit=0; int half=0; double thm=1+.07*std::min(4,p.ne+p.na+(int)p.cmdOut);
  for(int e=0;e<s.nc;e++)if(s.c[e].id==SOKRATES&&!(s.c[e].fl&(TAP|SICK))&&!s.c[e].stun){int b=-1;for(int z=0;z<ncn;z++)if((b<0||cd[z]>cd[b]))b=z; int tt=0;for(int z=0;z<ncn;z++)tt+=cd[z]; if(b>=0&&cd[b]>=4&&tt<p.life-2){s.c[e].fl|=TAP;sc+=draw(s,cd[b]/2);cd[b]=0;} break;}
  for(int z=0;z<ncn;z++){Atk&A=a[conn[z]];Cr&c=s.c[A.i]; if(cd[z]<=0){A.nb=9;continue;} sc+=cd[z]*lifeW(p.life)*thm; p.life-=cd[z]; s.lostLife=true; if(c.id==EZIO&&!c.und&&!(c.fl&TOK)){p.cd+=cd[z];if(p.cd>=21)p.lost=true;} if(!(c.fl&TOK))ntHit=true; if(A.st.kw&LL){s.life+=cd[z];sc+=.3*cd[z];} c.fl|=DEALT; if(isAc(s,c)){asnHit=true;if(s.real&&s.turn>=4&&s.turn<=8)s.aConn|=(u8)(1<<(s.turn-4));} if(isAc(s,c)||c.id==EZIO)s.freer=true; if(c.id==EZIO)ezHit++; if(c.id==SLASHER)half++; }
  LOG("   damage step %d: opp %d now %d\n",step,o,p.life);
  if(s.monarch==o+1){s.monarch=0;sc+=4;} if(s.initv==o+1){s.initv=0;sc+=venture(s);}
  const bool ko=p.life<=0||p.lost;
  if(ntHit&&permIdx(s,BYPASS)>=0){addT(T_ASSN);sc+=1.8;} const bool ave=crIdx(s,AVELINE)>=0;
  for(int z=0;z<ncn;z++){if(cd[z]<=0)continue; Atk&A=a[conn[z]];int id=s.c[A.i].id; bool as=isAc(s,s.c[A.i]); if(ave&&(A.st.kw&DT)){addCtr(s,A.i,cd[z]);sc+=.6*cd[z];} if(ann&&as){if(blade)sc+=draw(s,1);if(etf&&!ko){addT(T_CLOAK);sc+=2.6;}}
   if(id==EIVOR){mill(s,cd[z]);sc+=2;if(s.real){int m=std::min(cd[z],s.ng);bool ld=false,sg=false;int bl=-1;{int bq=-1;for(int e=s.ng-1;e>=s.ng-m&&e>=0;e--)if(is(s.gy[e],LAND)){int q=popc(L[s.gy[e]].mask&31);if(q>bq){bq=q;bl=s.gy[e];}}}for(int e=s.ng-1;e>=s.ng-m&&e>=0;e--){if(!ld&&bl>=0&&s.gy[e]==bl){int x=s.gy[e];rmAt(s.gy,s.ng,e);landEnters(s,x,tapsIn(s,x,0));ld=true;m--;}else if(!sg&&(s.gy[e]==REVEL||s.gy[e]==OTHO||s.gy[e]==FALLCIV)&&s.np<30){int x=s.gy[e];rmAt(s.gy,s.ng,e);saga=x;sg=true;m--;}}}}
   if(pir||(blade&&as)||(etf&&as))s.trigDraw=true; if(pir)sc+=draw(s,1); if(blade&&as)sc+=draw(s,1); if(asc>=0){s.p[asc].ctr++; if(s.p[asc].ctr>=4){s.trigDraw=true;sc+=draw(s,1);}else sc+=.6;}
   if(s.c[A.i].eq&EQ_GAUNT){draw(s,1);if(s.real)discard(s);sc+=1.5;} if(id==BASIM){addCtr(s,A.i,1);if(ann)addCtr(s,A.i,1);sc+=.8;}
   if(id==DARKB&&s.surv)sc+=draw(s,1);
   if(id==RATON){ if(ann){addT(T_ASSN);sc+=1.8;} int q=addT(T_ASSN);sc+=1.8; if(q>=0)for(int e=0;e<s.ng;e++)if(is(s.gy[e],EQP)&&s.gy[e]!=TUTEL){int x=s.gy[e];rmAt(s.gy,s.ng,e);s.p[s.np++]={(u16)x,0,0};s.c[q].eq|=eqBit(x);sc+=2;break;} }
   if(aya&&historic(id)&&!(s.c[A.i].fl&(HERO|NLEG)&&!is(id,ART))&&!is(id,TKN)){addT(T_ASSN);sc+=1.8;if(ann)addT(T_ASSN);} if(etf&&as&&!ko){addT(T_CLOAK);sc+=2.6;} if(is(id,VEH)&&!(s.c[A.i].fl&TOK)&&inGy(s,ADEWALE)){gyTake(s,ADEWALE);toHand(s,ADEWALE);sc+=2.5;LOG("      Adewale returns to hand\n");}
   if(id==DESMOND){s.surv=true;sc+=.4*cd[z]; if(s.real){int m=std::min(cd[z],s.nl);u8 kp[100];int nk=0;for(int e=0;e<m;e++){u8 sl=s.lib[--s.nl];int x=LC(sl);if(is(x,LAND)&&s.ln>=5)toGy(s,x);else kp[nk++]=sl;}for(int e=nk-1;e>=0;e--)s.lib[s.nl++]=kp[e];}}
   if(id==ETRATAS&&!etGone&&!ko){ int b=-1;double bv=-1;auto hv=[&](const Oc&c){return ocv(c)+((c.f&(OTOK|OCMD))?0:p.hitc>=2?100:p.hitc==1?2:.5);};for(int i=0;i<p.n;i++)if(!bd[i]&&!(p.c[i].f&hx(s,ETRATAS))&&hv(p.c[i])>bv){bv=hv(p.c[i]);b=i;} if(b>=0){ wpay(s,p.c[b]); if(!(p.c[b].f&(OTOK|OCMD)))p.hitc++; bd[b]=bx[b]=true;sc+=ocv(p.c[b]); if(ann&&isLeg(s.c[A.i])){int q=-1;double v=-1;for(int i=0;i<p.n;i++)if(!bd[i]&&!(p.c[i].f&hx(s,ETRATAS))&&hv(p.c[i])>v){v=hv(p.c[i]);q=i;}if(q>=0){v=ocv(p.c[q]);if(!(p.c[q].f&(OTOK|OCMD)))p.hitc++;bd[q]=bx[q]=true;sc+=v;}}
     { int cp=0; auto more=[&](){int q=-1;double v=-1;for(int i=0;i<p.n;i++)if(!bd[i]&&!(p.c[i].f&(OTOK|OCMD|hx(s,ETRATAS)))&&ocv(p.c[i])>v){v=ocv(p.c[i]);q=i;}return q;}; int nt=0;for(int i=0;i<p.n;i++)nt+=!bd[i]&&!(p.c[i].f&(OTOK|OCMD|hx(s,ETRATAS))); int need=3-p.hitc; bool any=permIdx(s,STRION)>=0||permIdx(s,ENGINE)>=0||inHand(s,RETFAV);
       if(any&&need>0&&nt>=need){ State t=s; bool sv=t.real; t.real=false; int k=0; while(k<need&&copyTrig(t,true))k++; (void)sv; if(k>=need)for(;cp<need;cp++){copyTrig(s,true);int q=more();bd[q]=bx[q]=true;p.hitc++;} }
       if(any&&!cp&&nt>=1&&p.hitc<3&&untappedMana(s)>=4&&copyTrig(s,false)){int q=more();sc+=ocv(p.c[q]);bd[q]=bx[q]=true;p.hitc++;} }
     if(p.hitc>=3)p.lost=true; Cost bl=mk("1U"); if(crIdx(s,DEADEYE)>=0&&pay(s,&bl,1,true)){LOG("      Deadeye blinks Etrata\n");s.c[A.i].fl|=SICK|TAP;s.c[A.i].eq=0;exOnly=true;} else {etGone=true; sc-=2.5;} } else if(!G.par.fix) etGone=true; if(etGone)A.dead=true; } }
  if(sj){s.trigDraw=true;sc+=draw(s,1);}
  if(asnHit&&jac){int gi;double v=bestGy(s,3,false,gi); if(gi){ s.jacob++; for(int e=0;e<s.ng&&s.njc<8;e++){int x=s.gy[e];if(!(isA(s,x)||K[x].hasFr)||x==OVERPOWER)continue;bool in=false;for(int q=0;q<s.njc;q++)in|=s.jc[q]==x;if(!in)s.jc[s.njc++]=(u16)x;} if(s.real||untappedMana(s)>=2)sc+=.4*v; }}
  if(asnHit&&lay){int gi;double v=bestGy(s,2,true,gi); if(gi){gyTake(s,gi);toHand(s,gi);sc+=std::min(3.5,.5*v);}}
  if(ko){ if(s.real)s.hits+=ezHit; sc+=oppCheck(s,o); break; }
  for(int h=0;h<half&&p.life>0;h++){int d=(p.life+1)/2;sc+=d*lifeW(p.life);p.life-=d;}
  if(s.real)s.hits+=ezHit;
  if(p.life<=0||p.lost){sc+=oppCheck(s,o);break;}
  if(ezHit&&p.life<=10){ if(s.real)s.chance++; Cost w=mk("WUBRG"); if(pay(s,&w,1,true,false)){ if(s.real)s.paid++; p.lost=true; LOG("   EZIO TRIGGER PAID\n"); sc+=oppCheck(s,o); break;} }
 }
 (void)startLife;
 // clean up
 if(!p.dead)for(int i=p.n-1;i>=0;i--)if(bd[i]&&i<p.n){ if(bx[i]){ leaveOpp(s,o,i); } else sc+=rmOpp(s,o,i);} 
 const int nsg=saga; u32 dm=0; for(int k=na-1;k>=0;k--){int i=a[k].i; if(a[k].dead){dm|=1u<<i; if(s.c[i].fl&ALT)continue; if(s.c[i].id==ETRATAS&&etGone&&a[k].dmgIn<a[k].st.t){ if(!(s.c[i].fl&TOK)){ if(s.real){s.lib[s.nl++]=G.slotOf[ETRATAS];rmAt(s.c,s.nc,i);shuffleLib(s);} else rmAt(s.c,s.nc,i);} else rmAt(s.c,s.nc,i); dm&=~(1u<<i); continue;} sc-=.8*cval(s,i); killMine(s,i,0);} }
 for(int i=s.nc-1;i>=0;i--)if(s.c[i].fl&ALT)rmAt(s.c,s.nc,i);
 if(nsg&&s.np<30&&!s.won)sc+=sagaIn(s,nsg); if(died)*died=dm; return sc; }
static u32 eligible(const State&s,const Glob&g){u32 m=0;for(int i=0;i<s.nc;i++){const Cr&c=s.c[i];if(c.fl&TAP||c.stun)continue;St st=stats(s,g,i,true);if((c.fl&SICK)&&!(st.kw&HASTE))continue;if(st.p+s.pump<=0&&c.id!=ALTAIR&&c.id!=EZIOBN)continue; if(c.id==SOKRATES||(st.kw&DEFN))continue;m|=1u<<i;}return m;}
static double bestAttack(const State&s0,int&bo,u32&bm,bool&hit){ double best=0;bo=-1;bm=0;hit=false;Glob g=globs(s0);u32 el=eligible(s0,g);if(!el)return 0; State b=s0;b.real=false; b.freer=false;
 for(int o=0;o<3;o++){ if(s0.o[o].dead)continue; auto tr=[&](u32 m,u32*d){ if(!m)return -1.0; State t=b; double v=doAttack(t,o,m,d); if(v>best){best=v;bo=o;bm=m;hit=t.freer;} return v;};
  u32 d=0;tr(el,&d); u32 m=el; if(d){m=el&~d;u32 d2=0;tr(m,&d2); if(d2)tr(m&~d2,nullptr);} 
  u32 ev=0;for(int i=0;i<s0.nc;i++)if(el>>i&1){St st=stats(s0,g,i,true);int n=0;for(int k=0;k<s0.o[o].n;k++)n+=canBlk(s0.o[o].c[k],st.kw,st.p);if(n<((st.kw&MEN)?2:1))ev|=1u<<i;} if(ev!=el&&ev!=m)tr(ev,nullptr); }
 return best; }

static int hx(const State&s,int id){ return OHEX|(multiCol(id)?OHXM:0)|(untappedMana(s)<2?OWARD:0); }
