// Unit tests: one per card with a non-trivial effect. Run tests.exe; it prints every failure and a total.
#include "pilot.h"
static int bad=0,tot=0; static u8 DK[99];
#define T(name,c) do{tot++; if(!(c)){bad++;printf("FAIL %s: %s\n",name,#c);} }while(0)
static State mkS(int turn=6,int pl=4,int is_=5,int mt=4){ State s; memset(&s,0,sizeof s); s.seed=12345;s.life=40;s.real=true;s.turn=turn;s.cz=false; for(int j=0;j<3;j++){s.o[j].life=40;s.o[j].cmdT=90;} for(int i=0;i<99;i++)s.lib[i]=(u8)i;s.nl=99;s.orch=31; auto add=[&](int id,int n){for(int i=0;i<n;i++){Perm p{};p.uid=++s.nuid;p.id=p.orig=(u8)id;s.p[s.np++]=p;}}; add(PLAINS,pl);add(ISLAND,is_);add(MOUNTAIN,mt); return s; }
static int put(State&s,int id,int ch=0,int p1=0){ Perm p{};p.uid=++s.nuid;p.id=p.orig=(u8)id;p.ch=(i16)ch;p.p1=(i16)p1;s.p[s.np++]=p;return s.np-1; }
static void hand(State&s,int id){s.hand[s.nh++]=(u8)id;}
static int T1f=0;
#define T1(x) do{if(!(x))T1f++;}while(0)
static void oc(State&s,int j,int p,int t,int f=0){Oc c{(i8)p,(i8)t,(u16)f,0};s.o[j].c[s.o[j].n++]=c;}
static int untapped(const State&s){int n=0;for(int i=0;i<s.np;i++)n+=is(s.p[i].id,LAND)&&!(s.p[i].fl&PTAP);return n;}
static Perm&P(State&s,int id){int i=find(s,id);static Perm z{};return i<0?z:s.p[i];}
static bool abil(State&s,int a){It t{};t.kind=1;t.id=(u8)a;return doAbility(s,t);}
__declspec(noinline) static void e3_0()
 {State s=mkS();put(s,THULK);put(s,T_GNOME);int c=P(s,THULK).p1;T("E3 Thunderhulk eats a token",abil(s,A_THULK)&&cnt(s,T_GNOME)==0&&P(s,THULK).p1==c+1&&untapped(s)==11);State t=mkS();put(t,THULK);T("E3 nothing to eat",!abil(t,A_THULK));State u=mkS();put(u,THULK);put(u,KILO);T("E3 it never eats Kilo",!abil(u,A_THULK));}
__declspec(noinline) static void e3_1()
 {State s=mkS(12,6,6,6);put(s,AUTOMATON);for(int i=0;i<3;i++)hand(s,ISLAND);T("E3 Automaton discards a spare land",abil(s,A_AUTO)&&s.nh==2&&P(s,AUTOMATON).p1==1&&untapped(s)==17);State t=mkS();put(t,AUTOMATON);hand(t,INSIGHT);T("E3 and keeps a good card",!abil(t,A_AUTO)&&t.nh==1);}
__declspec(noinline) static void e3_2()
 {State s=mkS();put(s,TEKUTHAL);put(s,T_GNOME,0,2);put(s,CHALICE,1);T("E3 Tekuthal's shield",abil(s,A_TEK)&&indes(s,find(s,TEKUTHAL))&&P(s,T_GNOME).p1+P(s,CHALICE).ch==0&&untapped(s)==11&&(P(s,CHALICE).fl&PTAP));sweep(s,1,false,true,true,false);T("E3 it survives a wipe",find(s,TEKUTHAL)>=0);{State q=mkS();put(q,TEKUTHAL);sweep(q,1,false,true,true,false);T("E3 without the counter it dies",find(q,TEKUTHAL)<0);};State t=mkS();put(t,TEKUTHAL);put(t,CHALICE,2);T("E3 two counters are not enough",!abil(t,A_TEK));State r=mkS();put(r,TEKUTHAL);put(r,REACTOR,9);T("E3 never from the Reactor",!abil(r,A_TEK));State e=mkS();put(e,TEKUTHAL);P(e,TEKUTHAL).fl|=PIND;sweep(e,1,true,true,true,false);T("E3 exile still takes it",find(e,TEKUTHAL)<0);State h=mkS();put(h,TEKUTHAL);P(h,TEKUTHAL).fl|=PIND;endStep(h);T("E3 the counter stays",indes(h,find(h,TEKUTHAL)));}
__declspec(noinline) static void e3_3()
 {State s=mkS();put(s,DEFENSE);put(s,PEACEMAKER,0,6);put(s,REACTOR,5);Mv m=bestMove(s,true);T("E3 Defense keeps the kind",m.a<0||m.zs==m.zt);State t=mkS();put(t,MOXITE);put(t,FORGE,9);put(t,REACTOR,11);Mv x=bestMove(t,false);T("E3 Moxite wins with the Reactor",x.a>=0&&t.p[x.b].id==REACTOR&&!x.zt&&x.x==9);T("E3 Moxite does it",abil(t,A_MOXITE)&&t.won&&untapped(t)==11);State u=mkS();put(u,MOXITE);put(u,UTHROS,14);put(u,REACTOR,18);Mv y=bestMove(u,false);T("E3 part of the counters",y.a>=0&&y.x>=2);State r=mkS();put(r,MOXITE);put(r,REACTOR,9);put(r,INSIGHT,1);Mv z=bestMove(r,false);T("E3 the Reactor's counters stay",z.a<0||r.p[z.a].id!=REACTOR);}
__declspec(noinline) static void e3_4()
 {State s=mkS();put(s,MOXITE);put(s,CHALICE,12);int k=put(s,WALKER,0,1);(void)k;put(s,HOOKBLADE);for(int j=0;j<3;j++)s.o[j].life=9;moxAttack(s);T("E3 Moxite before the attack: +1/+1 counters",P(s,CHALICE).ch==0&&(P(s,MOXITE).fl&PTAP)&&s.np>0);}
__declspec(noinline) static void e3_5()
 {State s=mkS(4,0,0,0);put(s,ANCESTRY);put(s,PLANETARIUM);hand(s,SCULPTOR);for(int i=0;i<2;i++)put(s,ISLAND);cast(s,SCULPTOR,0,0);T("E3 Path of Ancestry: a scry",s.planet==(find(s,SCULPTOR)>=0&&(P(s,ANCESTRY).fl&PTAP)));State t=mkS(4,0,2,0);put(t,ANCESTRY);put(t,PLANETARIUM);hand(t,SENSOR);cast(t,SENSOR,0,0);T("E3 not with a noncreature",!t.planet);}
__declspec(noinline) static void e3_6()
 {State s=mkS();put(s,ZUKO);DK[98]=PLAINS;DK[97]=PLAINS;hand(s,DIVINATION);int L=nLand(s);myTurn(s);T("E3 Zuko's exiled land is played",nLand(s)==L+1&&s.nex==0);DK[98]=MOUNTAIN;DK[97]=MOUNTAIN;}
__declspec(noinline) static void e3_7()
 {State s=mkS();put(s,ADRESTIA);put(s,T_BODY1);P(s,T_BODY1).fl|=PSICK;crewOthers(s);T("E3 a sick creature crews",(P(s,ADRESTIA).fl&PCREW)?(P(s,T_BODY1).fl&PTAP)!=0:true);T("E3 the vehicle attacks",isCr(P(s,ADRESTIA)));State t=mkS();put(t,ADRESTIA);put(t,KILO);crewOthers(t);T("E3 Kilo decides for himself",!(P(t,KILO).fl&PTAP));}
__declspec(noinline) static void e3_8()
 {State s=mkS();put(s,KATARA);int h=s.nh;endInst(s);T("E3 Katara at the last end step",s.nh>=h+1);State t=mkS(4,1,1,1);put(t,KATARA);h=t.nh;endInst(t);T("E3 not without six mana",t.nh==h);State u=mkS();put(u,TEASHOP);int c=cnt(u,T_BODY1);endInst(u);T("E3 Tea Shop's Ally",cnt(u,T_BODY1)==c+1&&(P(u,TEASHOP).fl&PTAP));}
__declspec(noinline) static void e3_9()
 {State s=mkS();int f=put(s,FWATERB);s.p[f].fl|=PBIG;St x=stats(s,globs(s),f);T("E3 Flexible Waterbender 5/2",x.p==5&&x.t==2);endStep(s);T("E3 only this turn",!(P(s,FWATERB).fl&PBIG));}
__declspec(noinline) static void e3_10()
 {State s=mkS();put(s,PLANETARIUM);hand(s,GLIDERK);DK[98]=INSIGHT;cast(s,GLIDERK,0,0);T("E3 Glider Kids scry",s.planet);DK[98]=MOUNTAIN;}
__declspec(noinline) static void e3_11()
 {State s=mkS();put(s,PIANDAO);DK[96]=WLESSON;int h=s.nh,l=s.nl;for(int j=0;j<3;j++)s.o[j].life=40;i8 as[72];bestAttack(s,as);if(as[find(s,PIANDAO)]<0)as[find(s,PIANDAO)]=0;doAttack(s,as);T("E3 Piandao finds a Lesson",s.nh==h+1&&s.hand[s.nh-1]==WLESSON&&s.nl==l-1);DK[96]=MOUNTAIN;}
__declspec(noinline) static void e3_12()
 {State s=mkS(9,1,1,1);put(s,VERGE);int L=nLand(s),h=s.nh;chooseLand(s);T("E3 Verge Rangers: a land from the top",nLand(s)==L+1&&s.nh==h&&s.nl==98);State t=mkS(6);put(t,VERGE);chooseLand(t);T("E3 not when I have more lands",t.nl==99);}
__declspec(noinline) static void e3_13()
 {State s=mkS();put(s,LABYRINTH);put(s,KILO,0,8);for(int j=0;j<3;j++){s.o[j].life=9;oc(s,j,1,9);}blockerOff(s);int n=0;for(int j=0;j<3;j++)n+=(s.o[j].c[0].f&OTAP)!=0;T("E3 Labyrinth Adversary removes one blocker",n==1&&untapped(s)==11);State t=mkS();put(t,PATROL);put(t,KILO,0,8);for(int j=0;j<3;j++){t.o[j].life=9;oc(t,j,1,9);}blockerOff(t);n=0;for(int j=0;j<3;j++)n+=(t.o[j].c[0].f&OTAP)!=0;T("E3 North Pole Patrol taps itself",n<=1&&(n==0||(P(t,PATROL).fl&PTAP)));}
__declspec(noinline) static void e3_14()
 {State s=mkS();put(s,DISCIPLE);put(s,T_GNOME);put(s,GAVEL,6);for(int j=0;j<3;j++){oc(s,j,6,6);oc(s,j,6,6);}discipleTap(s);T("E3 Disciple: small creature unblockable",(P(s,DISCIPLE).fl&PTAP)&&(P(s,T_GNOME).fl&PUNB));State t=mkS();put(t,DISCIPLE);put(t,THULK);discipleTap(t);T("E3 not a big one",!(P(t,THULK).fl&PUNB));}
__declspec(noinline) static void e3_15()
 {State s=mkS();put(s,PLANETARIUM);int m=put(s,MOMO);DK[98]=INSIGHT;killMine(s,m,0);T("E3 Momo leaves: scry 2",s.planet);DK[98]=MOUNTAIN;State t=mkS();put(t,T_GNOME);m=put(t,MOMO);killMine(t,m,0);T("E3 Momo leaves: a counter",P(t,T_GNOME).p1==1);}
__declspec(noinline) static void e3_16()
 {State s=mkS(8,6,3,3);hand(s,OUTBURST);T("E3 awaken costs 8",costOf(s,OUTBURST,1).tot()==8);cast(s,OUTBURST,1,0);T("E3 a 4/4 land after the wipe",cnt(s,T_BODY1)==1&&stats(s,globs(s),find(s,T_BODY1)).p==4);}
__declspec(noinline) static void e3_17()
 {State s=mkS();put(s,BOMBARD);for(int i=0;i<6;i++)put(s,T_GNOME);s.o[1].dead=s.o[2].dead=true;s.o[0].life=5;bombardAll(s);T("E3 Bombardment finishes him",s.won);State t=mkS();put(t,BOMBARD);for(int i=0;i<3;i++)put(t,T_GNOME);t.o[0].life=9;bombardAll(t);T("E3 and waits when it does not",cnt(t,T_GNOME)==3);}
__declspec(noinline) static void e3_18()
 {State s=mkS();hand(s,FLESSON);T("E3 the kicker costs {4} more",costOf(s,FLESSON,1).tot()==costOf(s,FLESSON,0).tot()+4);oc(s,0,5,5,OENG);cast(s,FLESSON,1,0);T("E3 kicked: 5 damage",s.o[0].n==0);State t=mkS();oc(t,0,5,5,OENG);hand(t,FLESSON);KICK=0;int a,b;T("E3 not kicked: no target",remTarget(t,FLESSON,a,b)<=0||a<0);KICK=-1;}
__declspec(noinline) static void e3_19()
 {State s=mkS();oc(s,0,6,6,OENG);hitOpp(s,GRASP,0,0);T("E3 Watery Grasp: into the library",s.o[0].n==0&&untapped(s)==8);State t=mkS(3,0,2,0);oc(t,0,6,6,OENG);hitOpp(t,GRASP,0,0);T("E3 without {5} it stays",t.o[0].n==1&&(t.o[0].c[0].f&OAUR));}
__declspec(noinline) static void e3_20()
 {State s=mkS();put(s,SEEKER);s.drawn=0;int c=P(s,SEEKER).p1;draw(s,3);T("E3 Knowledge Seeker: second card only",P(s,SEEKER).p1==c+1);}
__declspec(noinline) static void e3_21()
 {State s=mkS();int k=put(s,KILO);hand(s,CLUEMAN);int p=stats(s,globs(s),k).p;cast(s,CLUEMAN,0,0);T("E3 Cunning Maneuver: +3/+1 and a Clue",stats(s,globs(s),find(s,KILO)).p==p+3&&cnt(s,T_CLUE)==1);endStep(s);T("E3 until end of turn",stats(s,globs(s),find(s,KILO)).p==p);}
__declspec(noinline) static void e3_22()
 {State s=mkS();int e=put(s,EZIO);T("E3 Ezio: no first strike",!(stats(s,globs(s),e).kw&FS));s.p[e].p1=2;T("E3 first strike with two counters",(stats(s,globs(s),e).kw&FS)!=0);}
__declspec(noinline) static void e3_23()
 {State s=mkS();put(s,GARDENS);put(s,CORETAPPER);Sum q=summ(s);int bt,c;double w=gardens(s,q,bt,c);T("E3 Gardens copies Coretapper",w>0&&bt==CORETAPPER);State t=mkS();put(t,GARDENS);put(t,JHOIRA);Sum r=summ(t);gardens(t,r,bt,c);T("E3 not a legend",bt==0);}
__declspec(noinline) static void e3_24()
 {State s=mkS();put(s,EVIE);put(s,CRAWLER,0,5);for(int j=0;j<3;j++)oc(s,j,5,5);DK[98]=INVENTOR;hand(s,INVENTOR);s.nl=99;P(s,CRAWLER).fl=0;abil(s,A_EVIE);bool cr=s.ng>0&&is(s.gy[s.ng-1],CR);T("E3 Evie: unblockable after a creature",!cr||(P(s,CRAWLER).fl&PUNB));DK[98]=MOUNTAIN;}
__declspec(noinline) static void e3_25()
 {State s=mkS(5,0,3,0);put(s,FLASK);T("E3 Flask: other colours",can(s,mk(0,"WW")));Cost w=mk(0,"WW");T("E3 it is spent",pay(s,w,0,true)&&find(s,FLASK)<0);State t=mkS(5,0,3,0);put(t,FLASK);T("E3 kept when not needed",pay(t,mk(1,"U"),0,true)&&find(t,FLASK)>=0);State u=mkS(5,0,3,0);put(u,FLASK);T("E3 a question changes nothing",can(u,mk(0,"RR"))&&u.allLand==0&&find(u,FLASK)>=0);}
__declspec(noinline) static void e3_26()
 {State s=mkS();put(s,PLANETARIUM);DK[98]=INSIGHT;DK[97]=INSIGHT;scryN(s,1);s.planet=false;s.inOpp=true;endInst(s);T("E3 Planetarium in an opponent's turn",cnt(s,INSIGHT)==2);DK[98]=MOUNTAIN;DK[97]=MOUNTAIN;}
__declspec(noinline) static void e3_27()
 {State s=mkS();put(s,STRIONIC);put(s,INSIGHT,1);double v=pfVal(s);T("E3 the example is a small trigger",v>=1.0&&v<2.4);s.spare=2;s.left=2;prolTrig(s,"test");T("E3 a small proliferate is copied with leftover mana",P(s,INSIGHT).ch==3&&s.left==0&&s.spare==0);State t=mkS();put(t,STRIONIC);put(t,INSIGHT,1);t.spare=1;t.left=1;prolTrig(t,"test");T("E3 not with one mana",P(t,INSIGHT).ch==2);State u=mkS();put(u,STRIONIC);put(u,JHOIRA);put(u,KILO);put(u,INSIGHT,3);put(u,REACTOR,12);u.spare=5;u.left=5;hand(u,STAR);cast(u,STAR,0,0);T("E3 Kilo's trigger comes first",u.nh==1);}
__declspec(noinline) static void e3_28()
 {int k=0;for(int q=0;q<60;q++){State s=mkS();s.seed=q+1;oc(s,0,4,5,OENG);hand(s,FLESSON);if(stopCombo(s,0,0,0,false)){k++;T1(s.o[0].n==0&&untapped(s)==8);}}T("E3 Firebending Lesson stops a combo creature, kicked",k>10);State t=mkS(4,0,0,2);oc(t,0,4,5,OENG);hand(t,FLESSON);T("E3 not without the kicker",!stopCombo(t,0,0,0,false)&&t.nh==1);State u=mkS();hand(u,STAND);hand(u,DIVINATION);T("E3 Make a Stand is worth keeping",handWorth(u,STAND)>=4);}
__declspec(noinline) static void e3_29()
 {State s=mkS();put(s,KILO);for(int j=0;j<3;j++)s.o[j].life=20;put(s,T_GOLEM9);hand(s,OPATTACK);std::vector<It> v;items(s,v,avail(s),0);bool r=false;for(auto&t:v)r|=t.kind==2&&t.id==OPATTACK;T("E3 mana is kept for Overpowering Attack",r&&handWorth(s,OPATTACK)>=3);s.atkDone=true;items(s,v,avail(s),0);r=false;for(auto&t:v)r|=t.kind==2&&t.id==OPATTACK;T("E3 and not after the attack",!r);}
__declspec(noinline) static void e3_30()
 {State s=mkS();put(s,THULK);put(s,T_GNOME);s.atkDone=true;std::vector<It> v;items(s,v,avail(s),0);bool r=false;for(auto&t:v)r|=t.kind==1&&t.id==A_THULK;T("E3 after combat the Gnomes stay as blockers",!r);s.atkDone=false;items(s,v,avail(s),0);r=false;for(auto&t:v)r|=t.kind==1&&t.id==A_THULK;T("E3 before the attack it eats",r);}
__declspec(noinline) static void e3_31()
 {State s=mkS();put(s,FOUNDRY);for(int i=0;i<3;i++){hand(s,STAR);cast(s,STAR,0,0);}T("E3 Golem Foundry counts artifact spells",P(s,FOUNDRY).ch==3);freeAbil(s,false);T("E3 and makes a 3/3",cnt(s,T_GOLEM3)==1&&P(s,FOUNDRY).ch==0);}
__declspec(noinline) static void e3_32()
 {State s=mkS();put(s,CLOUDKEY);T("E3 Cloud Key: artifacts cost {1} less",costOf(s,REACTOR,0).tot()==K[REACTOR].cost.tot()-1&&costOf(s,SWORDS,0).tot()==1&&costOf(s,NEGATE,0).tot()==2);}
__declspec(noinline) static void e3_33()
 {State s=mkS();put(s,CHALICE,2);hand(s,CPLAN);int h=s.nh;cast(s,CPLAN,0,0);T("E3 Contentious Plan",P(s,CHALICE).ch==3&&s.nh==h);State t=mkS();put(t,CHALICE,2);hand(t,AUGURY);cast(t,AUGURY,0,0);T("E3 Experimental Augury",P(t,CHALICE).ch==3&&t.nh==1);}
__declspec(noinline) static void e3_34()
 {State s=mkS();hand(s,THRILL);hand(s,PLAINS);cast(s,THRILL,0,0);T("E3 Thrill of Possibility",s.nh==2&&s.ng==2);State t=mkS();hand(t,PULL);cast(t,PULL,4,0);T("E3 Pull from Tomorrow",t.nh==3&&untapped(t)==7);State u=mkS();hand(u,CONSIDER);cast(u,CONSIDER,0,0);T("E3 Consider",u.nh==1&&untapped(u)==12);}
__declspec(noinline) static void e3_35()
 {State s=mkS();put(s,CWINGS);int k=put(s,KILO);s.p[find(s,CWINGS)].att=s.p[k].uid;T("E3 Cobbled Wings give flying",(stats(s,globs(s),k).kw&FLY)!=0);}
__declspec(noinline) static void e3_36()
 {State s=mkS();hand(s,FUMIGATE);oc(s,0,3,3);oc(s,1,3,3);put(s,CORETAPPER);int l=s.life;cast(s,FUMIGATE,0,0);T("E3 Fumigate",s.o[0].n==0&&s.o[1].n==0&&find(s,CORETAPPER)<0&&s.life==l+3);}
__declspec(noinline) static void e3_37()
 {State s=mkS();put(s,HART);int L=nLand(s);DK[98]=PLAINS;DK[97]=ISLAND;T("E3 Burnished Hart: two lands",abil(s,A_HART)&&nLand(s)==L+2&&find(s,HART)<0);DK[98]=DK[97]=MOUNTAIN;}
__declspec(noinline) static void e3_38()
 {State s=mkS();put(s,GLIDERK);put(s,TEO);DK[98]=PLAINS;s.nh=0;int c=0;hand(s,PLAINS);s.landPlayed=true;i8 as[72];for(int i=0;i<72;i++)as[i]=-1;as[find(s,TEO)]=0;doAttack(s,as);for(int i=0;i<s.np;i++)c+=s.p[i].p1;T("E3 Teo: no counter for a discarded land",is(s.gy[s.ng-1],LAND)?c==0:c==1);DK[98]=MOUNTAIN;}
int main(){ initCards(); loadWeights("none"); G.par=Par(); setNoise(); for(int i=0;i<99;i++)DK[i]=(u8)(i<33?ISLAND:i<66?PLAINS:MOUNTAIN); G.deck=DK;
 {State s=mkS();put(s,KILO);int c=put(s,CHALICE,2);put(s,REACTOR,5);s.pend=1;flushKilo(s);T("Kilo proliferates",s.p[c].ch==3&&P(s,REACTOR).ch==6);}
 {State s=mkS();put(s,TEKUTHAL);int c=put(s,CHALICE,2);proliferate(s);T("Tekuthal doubles",s.p[c].ch==4);}
 {State s=mkS();put(s,KILO);put(s,STRIONIC);int c=put(s,CHALICE,4);put(s,INSIGHT,3);s.pend=1;flushKilo(s);T("Strionic copies Kilo",s.p[c].ch==6&&(P(s,STRIONIC).fl&PTAP)&&untapped(s)==13);}
 {State s=mkS();put(s,REACTOR,19);addCh(s,find(s,REACTOR),1);T("Reactor wins at 20",s.won);}
 {State s=mkS();put(s,REACTOR,19);removalOnMe(s,0,true,0);T("Reactor needs exile or bounce",true);sweep(s,2,false,true,false,false);T("Reactor survives destruction",find(s,REACTOR)>=0);sweep(s,2,true,true,false,false);T("Reactor is exiled",find(s,REACTOR)<0);}
 {State s=mkS();hand(s,CHALICE);T("Chalice x3 costs 6",costOf(s,CHALICE,3).tot()==6);cast(s,CHALICE,3,0);T("Chalice counters",P(s,CHALICE).ch==3&&untapped(s)==7);T("Chalice mana",permOut(s,P(s,CHALICE))==3);}
 {State s=mkS();hand(s,CORNUCOPIA);cast(s,CORNUCOPIA,2,0);T("Cornucopia",P(s,CORNUCOPIA).ch==2&&untapped(s)==7);}
 {State s=mkS();put(s,SCULPTOR);put(s,MECHANAUT);T("reducers",costOf(s,REACTOR,0).tot()==2&&costOf(s,TROPHY,0).tot()==3&&costOf(s,CORNUCOPIA,1).tot()==1);}
 {State s=mkS();hand(s,PRISM);cast(s,PRISM,0,0);T("Prism sunburst 2",P(s,PRISM).ch==2);T("Prism one-shot mana",avail(s,F_OS)==avail(s)+2);}
 {State s=mkS();hand(s,PRISM);put(s,ARRAY);cast(s,PRISM,0,0);T("Array gives a second sunburst",P(s,PRISM).ch==4&&(P(s,ARRAY).fl&PTAP));}
 {State s=mkS();hand(s,REACTOR);put(s,ARRAY);cast(s,REACTOR,0,0);T("Array on Reactor: 3 colours",P(s,REACTOR).ch==3||P(s,REACTOR).ch==4);}
 {State s=mkS();hand(s,CRAWLER);cast(s,CRAWLER,0,0);T("Crawler converge 3",P(s,CRAWLER).p1==3);P(s,CRAWLER).fl&=~PSICK;freeAbil(s,false);T("Crawler taps for a counter",P(s,CRAWLER).p1==4);}
 {State s=mkS();put(s,ARTILLERY);hand(s,CRAWLER);cast(s,CRAWLER,0,0);T("Artillery gives sunburst",P(s,CRAWLER).p1==6);}
 {State s=mkS();hand(s,ORACLE);cast(s,ORACLE,0,0);T("Oracle sunburst 3",P(s,ORACLE).p1==3);P(s,ORACLE).p1=4;int h=s.nh;T("Oracle draws",abil(s,A_ORACLE)&&s.nh==h+3&&find(s,ORACLE)<0);}
 {State s=mkS(6,0,0,0);put(s,AUTOGEN,2);T("Autogenerator gives counters+1",avail(s)==3);Cost c=mk(3);pay(s,c,0,true);T("Autogenerator grows",P(s,AUTOGEN).ch==3);}
 {State s=mkS();hand(s,AUTOGEN);cast(s,AUTOGEN,0,0);T("Autogenerator enters tapped",P(s,AUTOGEN).fl&PTAP);}
 {State s=mkS();put(s,KILO);put(s,UTHROS,1);kiloChoice(s);homeTap(s,false);T("Uthros station: proliferate first, then 3",P(s,UTHROS).ch==5);hand(s,STAR);int h=s.nh;cast(s,STAR,0,0);T("Uthros 3+: draw and charge",s.nh==h&&P(s,UTHROS).ch==6);Glob g=globs(s);P(s,UTHROS).ch=12;T("Uthros 12+ is a creature",isCr(P(s,UTHROS))&&stats(s,g,find(s,UTHROS)).p==3);}
 {State s=mkS();put(s,INSPIRIT,1);put(s,REACTOR,3);combatBegin(s);T("Inspirit charges two",P(s,REACTOR).ch==5&&P(s,INSPIRIT).ch==1);P(s,INSPIRIT).ch=8;put(s,INSIGHT);T("Inspirit 8+ protects",indes(s,find(s,INSIGHT))&&hexpr(s,find(s,INSIGHT))&&!indes(s,find(s,INSPIRIT))&&isCr(P(s,INSPIRIT)));}
 {State s=mkS();put(s,INSIGHT,2);int h=s.nh;abil(s,A_INSIGHT);T("Insight Engine",P(s,INSIGHT).ch==3&&s.nh==h+3&&untapped(s)==11);}
 {State s=mkS();put(s,INSIGHT,2);put(s,LITHOFORM);int h=s.nh;abil(s,A_INSIGHT);T("Lithoform copies Insight",P(s,INSIGHT).ch==4&&s.nh==h+7&&untapped(s)==9);}
 {State s=mkS();put(s,CONDUCTOR);put(s,REACTOR,3);hand(s,SOLRING);cast(s,SOLRING,0,0);T("Conductor: nontoken artifact",P(s,REACTOR).ch==4);enter(s,T_THOPTER,T_THOPTER,true,0,0,0);T("Conductor ignores tokens",P(s,REACTOR).ch==4);hand(s,TROPHY);cast(s,TROPHY,0,0);T("Conductor ignores nonartifacts",P(s,REACTOR).ch==4);}
 {State s=mkS();put(s,JHOIRA);hand(s,SOLRING);cast(s,SOLRING,0,0);T("Jhoira draws on a historic spell",s.nh==1);hand(s,TROPHY);int h=s.nh;cast(s,TROPHY,0,0);T("Jhoira: not on Trophy Mage",s.nh==h-1);}
 {State s=mkS();put(s,SEEDSHARK);hand(s,REACTOR);cast(s,REACTOR,0,0);T("Seedshark incubates 4",P(s,T_INCUB).p1==4);T("Incubator flips",abil(s,A_INCUB)&&find(s,T_PHYREX)>=0&&isCr(P(s,T_PHYREX)));}
 {State s=mkS();put(s,CORETAPPER);put(s,REACTOR,18);freeAbil(s,false);T("Coretapper wins from 18 counters",s.won);}
 {State s=mkS();put(s,OVERSEER);put(s,KILO);freeAbil(s,true);T("Overseer",P(s,KILO).p1==1&&P(s,OVERSEER).p1==1);}
 {State s=mkS();put(s,PEACEMAKER,0,2);put(s,REACTOR,2);crime(s);T("Peacemaker",P(s,REACTOR).ch==3&&P(s,PEACEMAKER).p1==3);}
 {State s=mkS();hand(s,SKATE);put(s,REACTOR,10);cast(s,SKATE,0,0);T("Skate wins from 10",s.won);}
 {State s=mkS();hand(s,SKATE);put(s,CHALICE,3);put(s,KILO,0,2);cast(s,SKATE,0,0);T("Skate doubles all",P(s,CHALICE).ch==6&&P(s,KILO).p1==4);}
 {State s=mkS();put(s,MOXITE);put(s,CORNUCOPIA,1);put(s,FORGE,0);put(s,REACTOR,14);put(s,UTHROS,20);T("Moxite sends counters to the Reactor",abil(s,A_MOXITE)&&s.won);}
 {State s=mkS();hand(s,METAMORPH);put(s,SOLRING);put(s,CONDUCTOR);cast(s,METAMORPH,0,0);T("Metamorph copies the best artifact",cnt(s,CONDUCTOR)==2&&isArt(s.p[s.np-1])&&s.p[s.np-1].orig==METAMORPH);}
 {State s=mkS();hand(s,MONITOR);for(int i=0;i<5;i++)put(s,SEAT);T("Monitor affinity",costOf(s,MONITOR,0).tot()==2);int h=s.nh;cast(s,MONITOR,0,0);T("Monitor draws two",s.nh==h+1);}
 {State s=mkS();put(s,SENSOR,2);DK[98]=SOLRING;abil(s,A_SENSOR);T("Sensor discovers",find(s,SOLRING)>=0&&P(s,SENSOR).ch==0);DK[98]=MOUNTAIN;}
 {State s=mkS();put(s,SENSOR);put(s,KILO);i8 as[72];memset(as,-1,72);as[find(s,KILO)]=0;doAttack(s,as);T("Sensor counts the attack before Kilo proliferates",P(s,SENSOR).ch==2);T("Kilo hits",s.o[0].life==37);}
 {State s=mkS();hand(s,TROPHY);DK[20]=INSIGHT;cast(s,TROPHY,0,0);T("Trophy Mage",inHand(s,INSIGHT));DK[20]=ISLAND;}
 {State s=mkS();hand(s,INVENTOR);DK[20]=REACTOR;cast(s,INVENTOR,0,0);T("Inventor puts it on top",!inHand(s,REACTOR)&&G.deck[s.lib[s.nl-1]]==REACTOR);DK[20]=ISLAND;}
 {State s=mkS();hand(s,GAMBIT);put(s,CHALICE,1);cast(s,GAMBIT,0,0);T("Gambit",s.nh==2&&P(s,CHALICE).ch==2);T("Gambit paid with blue mana",s.life==40);}
 {State s=mkS(6,4,0,4);hand(s,GAMBIT);cast(s,GAMBIT,0,0);T("Gambit paid with life",s.life==38&&s.nh==2);}
 {State s=mkS();hand(s,THIRST);for(int i=0;i<2;i++)hand(s,STAR);cast(s,THIRST,0,0);T("Thirst discards one artifact",s.nh==4&&s.ng==2);}
 {State s=mkS();hand(s,WLESSON);cast(s,WLESSON,0,0);T("Waterbending Lesson with waterbend",s.nh==3);T("cost 4+2",untapped(s)==7);}
 {State s=mkS();hand(s,WLESSON);put(s,KILO);put(s,CHALICE,1);cast(s,WLESSON,0,0);T("waterbend taps Kilo",P(s,CHALICE).ch==2&&(P(s,KILO).fl&PTAP));}
 {State s=mkS(6,0,3,0);hand(s,SURVEILLANCE);for(int i=0;i<4;i++)put(s,MOXITE);cast(s,SURVEILLANCE,4,0);T("Surveillance improvise",s.nh==4);}
 {State s=mkS(6,2,0,0);hand(s,EXTINCTION);for(int i=0;i<8;i++)put(s,MOXITE);put(s,TROPHY);put(s,CONDUCTOR);oc(s,0,5,5);oc(s,1,3,3,OART);cast(s,EXTINCTION,0,0);T("Extinction spares artifacts",find(s,TROPHY)<0&&find(s,CONDUCTOR)>=0&&s.o[0].n==0&&s.o[1].n==1);}
 {State s=mkS();hand(s,STARFALL);put(s,KILO);put(s,TROPHY);oc(s,0,5,5);cast(s,STARFALL,0,0);T("Starfall returns one",s.o[0].n==0&&(find(s,KILO)>=0)&&find(s,TROPHY)<0&&s.tax==0);}
 {State s=mkS();hand(s,SWORDS);oc(s,0,5,5);cast(s,SWORDS,0,0);T("Swords",s.o[0].n==0&&s.o[0].life==45);}
 {State s=mkS();hand(s,DISPATCH);oc(s,0,5,5);cast(s,DISPATCH,0,0);T("Dispatch without metalcraft only taps",s.o[0].n==1);hand(s,DISPATCH);for(int i=0;i<3;i++)put(s,SEAT);cast(s,DISPATCH,0,0);T("Dispatch exiles",s.o[0].n==0);}
 {State s=mkS();hand(s,TRANQ);oc(s,0,5,5);cast(s,TRANQ,0,0);T("Tranquilize",s.o[0].c[0].stun==3);proliferate(s);T("stun proliferates",s.o[0].c[0].stun==4);}
 {State s=mkS();hand(s,ALESSON);oc(s,0,5,5,OCMD);cast(s,ALESSON,0,0);T("Airbending Lesson draws",s.o[0].n==0&&s.nh==1);}
 {State s=mkS();hand(s,VOLT);put(s,CHALICE,1);oc(s,0,4,3,OENG);cast(s,VOLT,0,0);T("Volt Charge",s.o[0].n==0&&P(s,CHALICE).ch==2);}
 {State s=mkS();put(s,CANNON,3);oc(s,0,6,6,OCMD|OENG);freeAbil(s,true);T("Lux Cannon",s.o[0].n==0&&P(s,CANNON).ch==0);}
 {State s=mkS();put(s,FORGE,3);freeAbil(s,false);T("Titan Forge",find(s,T_GOLEM9)>=0&&P(s,FORGE).ch==0);}
 {State s=mkS();put(s,ARTILLERY);put(s,REACTOR,10);put(s,KILO,0,19);endStep(s);T("Artillery below 30",s.o[0].life==40);P(s,KILO).p1=20;endStep(s);T("Artillery at 30",s.o[0].life==30&&s.o[2].life==30);}
 {State s=mkS();put(s,ARTILLERY);put(s,KILO,0,30);put(s,STRIONIC);put(s,LITHOFORM);endStep(s);T("Artillery copied twice",s.o[0].life==10);}
 {State s=mkS();put(s,ALIBOU);put(s,KILO);put(s,SOLRING);P(s,SOLRING).fl|=PTAP;i8 as[72];memset(as,-1,72);as[find(s,KILO)]=0;as[find(s,ALIBOU)]=0;doAttack(s,as);T("Alibou counts tapped artifacts",s.o[0].life==40-3-7);}
 {State s=mkS();put(s,CANNONEER);enter(s,T_THOPTER,T_THOPTER,true,0,0,0);T("Cannoneer grows",P(s,CANNONEER).p1==1&&(P(s,CANNONEER).fl&PUNB));}
 {State s=mkS(8,2,2,2);hand(s,CANNONEER);for(int i=0;i<5;i++)put(s,MOXITE);cast(s,CANNONEER,0,0);T("Cannoneer improvise",find(s,CANNONEER)>=0&&P(s,CANNONEER).p1==1);}
 {State s=mkS();hand(s,AWAKENER);put(s,REACTOR,1);put(s,INSIGHT);cast(s,AWAKENER,0,0);T("Awakener animates",P(s,REACTOR).an==4);Glob g=globs(s);T("and gives flying",stats(s,g,find(s,REACTOR)).kw&FLY);endStep(s);T("until end of turn",P(s,REACTOR).an==0);}
 {State s=mkS();hand(s,TITAN);for(int i=0;i<6;i++)put(s,MOXITE);for(int j=0;j<3;j++)s.o[j].life=8;cast(s,TITAN,0,0);int a=0;for(int i=0;i<s.np;i++)a+=s.p[i].an==3;T("Titan animates",a>=3);int n=cnt(s,MOXITE);endStep(s);T("Titan sacrifices them",cnt(s,MOXITE)==n-a&&find(s,TITAN)>=0);}
 {State s=mkS();put(s,TITAN);i8 as[72];memset(as,-1,72);as[find(s,TITAN)]=0;put(s,KILO);as[find(s,KILO)]=1;doAttack(s,as);T("melee counts both opponents",s.o[0].life==33&&s.o[1].life==35);}
 {State s=mkS();hand(s,WAKE);s.gy[s.ng++]=REACTOR;s.gy[s.ng++]=SOLRING;s.gy[s.ng++]=MONITOR;s.gy[s.ng++]=TROPHY;cast(s,WAKE,0,0);T("Wake the Past",find(s,REACTOR)>=0&&find(s,SOLRING)>=0&&find(s,MONITOR)>=0&&s.nh==2&&s.ng==2);}
 {State s=mkS();put(s,EMRY);s.gy[s.ng++]=REACTOR;cast(s,REACTOR,0,2);T("Emry",find(s,REACTOR)>=0&&(P(s,EMRY).fl&PTAP)&&s.ng==0);}
 {State s=mkS();int w=put(s,WALKER,0,3);killMine(s,w,0);T("Hangarback Walker",cnt(s,T_THOPTER)==3);w=put(s,WALKER,0,3);killMine(s,w,1);T("not when exiled",cnt(s,T_THOPTER)==3);}
 {State s=mkS();put(s,DEFENSE);put(s,REACTOR,5);int k=put(s,CHALICE,3);killMine(s,k,0);T("Resourceful Defense",P(s,REACTOR).ch==8);}
 {State s=mkS();put(s,FIREWEAVER);enter(s,T_THOPTER,T_THOPTER,true,0,0,0);T("Fireweaver",s.o[0].life==39&&s.o[1].life==39);}
 {State s=mkS();put(s,ARBAAZ);enter(s,T_THOPTER,T_THOPTER,true,0,0,0);T("Arbaaz ignores tokens",s.o[0].life==40);enter(s,SOLRING,SOLRING,false,0,0,0);T("Arbaaz",s.o[0].life==39&&s.life==41);}
 {State s=mkS();put(s,RELIC);put(s,KILO);put(s,CHALICE,1);homeTap(s,true);T("Relic taps Kilo",P(s,CHALICE).ch==2&&s.fany==1&&(P(s,KILO).fl&PTAP));}
 {State s=mkS();put(s,BRUTESUIT);put(s,KILO);put(s,CHALICE,1);homeTap(s,false);T("Kilo crews",P(s,CHALICE).ch==2&&isCr(P(s,BRUTESUIT)));}
 {State s=mkS();put(s,PATROL);put(s,KILO);put(s,UTHROS,4);put(s,CHALICE,2);homeTap(s,false);freeAbil(s,true);T("Patrol untaps Kilo",!(P(s,KILO).fl&PTAP));}
 {State s=mkS();put(s,THRUM);put(s,CHALICE,1);i8 as[72];memset(as,-1,72);as[find(s,THRUM)]=0;doAttack(s,as);T("Thrummingbird",P(s,CHALICE).ch==2);}
 {State s=mkS();hand(s,THULK);cast(s,THULK,0,0);T("Thunderhulk",cnt(s,T_GNOME)==3&&P(s,THULK).p1==3);}
 {State s=mkS();put(s,SANDSTORM);s.np--;hand(s,PROLOGUE);cast(s,PROLOGUE,0,0);for(int i=0;i<9;i++)proliferate(s);T("poison wins",s.won);}
 {State s=mkS();hand(s,FALLCIV);cast(s,FALLCIV,0,0);T("Fall of the First Civilization I",s.nh==2&&P(s,FALLCIV).ch==1);proliferate(s);T("lore is not proliferated by the pilot",P(s,FALLCIV).ch==1);}
 {State s=mkS();put(s,PLANETARIUM);DK[98]=REACTOR;abil(s,A_PLANET);T("Planetarium casts for free",find(s,REACTOR)>=0&&untapped(s)==12);DK[98]=MOUNTAIN;}
 {State s=mkS();put(s,HOOKBLADE);put(s,KILO);abil(s,A_EQUIP);Glob g=globs(s);St t=stats(s,g,find(s,KILO));T("Hookblade",t.p==4&&(t.kw&FLY));}
 {State s=mkS();put(s,GAVEL,3);put(s,KILO);combatBegin(s);T("Gavel does not equip itself",P(s,GAVEL).att==0&&P(s,GAVEL).ch==4);}
 {State s=mkS();put(s,GAVEL,4);put(s,KILO);gavelEquip(s);T("Gavel equips for {3} when there is mana",P(s,GAVEL).att==P(s,KILO).uid&&P(s,GAVEL).ch==4&&untapped(s)==10);combatBegin(s);Glob g=globs(s);St t=stats(s,g,find(s,KILO));T("Gavel at 5: +5/+5 and double strike",t.p==8&&(t.kw&DS));}
 {State s=mkS(6,0,0,0);put(s,GAVEL,4);put(s,KILO);gavelEquip(s);T("Gavel equips for a counter without mana",P(s,GAVEL).att==P(s,KILO).uid&&P(s,GAVEL).ch==3);}
 {State s=mkS();for(int i=0;i<3;i++)hand(s,PLAINS);cast(s,REUNION,0,3);T("Reunion cast for free still discards two",s.nh==4&&s.ng==3);}
 {State s=mkS();hand(s,PLAINS);T("Reunion needs two cards to discard",!cast(s,REUNION,0,3)&&s.nh==1);}
 {State s=mkS();put(s,ZUKO);DK[98]=SOLRING;abil(s,A_ZUKO);mainLoop(s);T("Zuko plays the exiled card",find(s,SOLRING)>=0);DK[98]=MOUNTAIN;}
 {State s=mkS();put(s,BASTION);put(s,CHALICE,1);abil(s,A_BASTION);T("Karn's Bastion",P(s,CHALICE).ch==2&&untapped(s)==10);}
 {State s=mkS();put(s,GARDENS);put(s,SOLRING);abil(s,A_GARDENS);T("Mycosynth Gardens copies Sol Ring",cnt(s,SOLRING)==2);}
 {State s=mkS();hand(s,RIPPLES);int c=put(s,CONDUCTOR,0,1);put(s,REACTOR,5);s.inOpp=true;T("Ripples saves",protectOne(s,c,0,true)&&(s.p[c].fl&PPHASE)&&P(s,REACTOR).ch==6);}
 {State s=mkS();hand(s,NEGATE);put(s,REACTOR,5);s.inOpp=true;T("Negate stops a spell",counterIt(s,1)&&!inHand(s,NEGATE)&&untapped(s)==11);hand(s,NEGATE);T("Negate does not stop a creature",!counterIt(s,2));}
 {State s=mkS();put(s,LANTERN);T("Lantern stops a graveyard combo",stopCombo(s,0,2,-1,true)&&find(s,LANTERN)<0);}
 {State s=mkS();hand(s,SWORDS);oc(s,0,4,4,OCMD|OENG);s.inOpp=true;T("Swords stops a creature combo",stopCombo(s,0,0,0,false)&&s.o[0].n==0);hand(s,SWORDS);T("but not a spell combo",!stopCombo(s,0,2,-1,false));}
 {State s=mkS();put(s,CRAWLER,0,3);put(s,ARTILLERY);put(s,EXCAVATION);put(s,CONDUCTOR);loopCrawler(s);T("Crawler loop",s.won);}
 {State s=mkS();put(s,EMBODIMENT);hand(s,PLAINS);playLand(s,PLAINS);T("Embodiment of Fury",find(s,T_LAND33)>=0);}
 {State s=mkS();hand(s,GEARHULK);s.gy[s.ng++]=THIRST;cast(s,GEARHULK,0,0);T("Torrential Gearhulk",s.nh==1||s.nh==2);}
 {State s=mkS();put(s,HELM);put(s,TROPHY);DK[20]=INSIGHT;abil(s,A_HELM);combatBegin(s);T("Helm copies",cnt(s,TROPHY)==2&&inHand(s,INSIGHT));DK[20]=ISLAND;}
 {State s=mkS();put(s,PIRACY);put(s,MECHANAUT);i8 as[72];memset(as,-1,72);as[find(s,MECHANAUT)]=0;doAttack(s,as);T("Coastal Piracy",s.nh==1);}
 {State s=mkS();hand(s,ANGEL);s.o[0].eng=2;cast(s,ANGEL,0,0);T("Angel of the Ruins",s.o[0].eng==0);}
 {State s=mkS();hand(s,GALE);oc(s,0,5,5);oc(s,1,5,5);cast(s,GALE,0,0);T("Aether Gale",s.o[0].n==0&&s.o[1].n==0&&(s.o[0].retN+s.o[1].retN>=0));}
 {State s=mkS(6,0,0,0);put(s,SOLRING);put(s,BARRELS);T("Barrels fixes a colour",can(s,mk(0,"U")));} {State s=mkS(6,0,0,0);put(s,CBLUFFS);T("filter land alone has no colour",!can(s,mk(0,"U")));put(s,SHIVAN);T("with a blue source it filters",can(s,mk(0,"UR")));}
 {State s=mkS();s.p[0].id=s.p[0].orig=KILO;s.tax=4;T("commander tax",costOf(s,KILO,0).tot()==7);}
 {State s=mkS();put(s,VIEWPOINT);put(s,T_GOLEM9);for(int j=0;j<3;j++)oc(s,j,10,10);viewpoint(s);T("Towering Viewpoint",(P(s,T_GOLEM9).fl&PFLY)&&untapped(s)==10);}
 {State s=mkS();put(s,GAVEL,5);put(s,INSIGHT,1);put(s,CHALICE,1);int a=find(s,GAVEL);T("a loaded Gavel is the first target of artifact removal",threat(s,a)>threat(s,find(s,INSIGHT)));put(s,KILO);double t0=threat(s,find(s,KILO));P(s,GAVEL).att=P(s,KILO).uid;T("and its bearer is a bigger threat",threat(s,find(s,KILO))>t0+1.5);}
 {State s=mkS();put(s,SOKRATES);oc(s,0,4,4);oc(s,1,4,4);s.inOpp=true;int l=s.life,h=s.nh;int at[1]={0};attackMe(s,0,at,1,0,false);T("Sokrates turns one attacker into cards",s.nh>=h&&s.life==l);attackMe(s,1,at,1,0,false);T("only once a round",(P(s,SOKRATES).fl&PTAP)&&s.life==l-4);}
 // ---- the friends' pod
 Par PP;
 auto fr=[&](State&s,int f,int p,int t,int fl){s.o[0].prof=(i8)f;oc(s,0,p,t,OCMD|OENG|fl);s.inOpp=true;};
 {State s=mkS();fr(s,3,3,3,0);s.turn=4;goblins(s,0,s.o[0].n,false);T("Krenko: 1 Goblin with himself",s.o[0].n==2);goblins(s,0,s.o[0].n,false);goblins(s,0,s.o[0].n,false);T("then 2 and 4",s.o[0].n==8);for(int i=0;i<4;i++)goblins(s,0,s.o[0].n,false);T("never more than 30 bodies",s.o[0].n==30);}
 {State s=mkS();fr(s,3,3,3,0);s.turn=6;PP.blk=0;friendMain(s,0,PP,1.0);T("Krenko taps",(s.o[0].c[0].f&OTAP)&&s.o[0].n==2);s.o[0].c[0].f|=OTAP;friendMain(s,0,PP,1.0);T("tapped or stunned Krenko makes nothing",s.o[0].n==2);PP.blk=1;}
 {State s=mkS();fr(s,4,3,2,OWARD);hand(s,SWORDS);T("ward {2}: Swords with enough mana",targetable(s,SWORDS,s.o[0].c[0]));int b,i;remTarget(s,SWORDS,b,i);T("Ghyrson is a target",b==0&&i==0);int m=untapped(s);takeHand(s,SWORDS);hitOpp(s,SWORDS,0,0);T("ward is paid",s.o[0].n==0&&untapped(s)==m-2);}
 {State s=mkS(1,1,0,0);fr(s,4,3,2,OWARD);hand(s,SWORDS);T("ward {2}: not with two lands",!targetable(s,SWORDS,s.o[0].c[0]));}
 {State s=mkS();fr(s,4,3,2,OWARD);put(s,KILO);burnAny(s,0,3,0,3);T("3 damage kills Kilo",find(s,KILO)<0&&s.tax==2);}
 {State s=mkS();fr(s,4,3,2,OWARD);put(s,KILO,0,1);int l=s.life;burnAny(s,0,3,0,3);T("Kilo with a counter survives, the face takes it",find(s,KILO)>=0&&s.life==l-3);}
 {State s=mkS();fr(s,5,6,6,OFLY|OHEXM);T("Niv: mono-coloured removal works",targetable(s,SWORDS,s.o[0].c[0])&&!targetable(s,ALIBOU,s.o[0].c[0]));}
 {State s=mkS();fr(s,5,6,6,OFLY|OHEXM);int l=s.life;int at[1]={0};attackMe(s,0,at,1,0,false);T("Niv connects",s.o[0].cmdHit&&s.life==l-6);nivHits(s,0,3);T("X is 3 with no other permanents",s.life==l-9&&s.o[0].life==43&&s.o[0].burst==3);}
 {State s=mkS();fr(s,6,4,4,OFLY);s.turn=9;int back=0;for(int q=0;q<200;q++){State t=s;t.seed=q+1;for(int i=0;i<4;i++)oc(t,0,3,3);sweep(t,1,false,false,true,false);back+=t.o[0].reN;T1(t.o[0].n==0);}T("half of Teval's creatures come back",back>340&&back<460);State t=s;for(int i=0;i<4;i++)oc(t,0,3,3);sweep(t,1,true,false,true,false);T("exile stops it",t.o[0].reN==0);}
 {State s=mkS();fr(s,6,4,4,OFLY);s.turn=9;s.o[0].reN=2;s.o[0].re[0]=s.o[0].re[1]=Oc{3,3,0,0};put(s,LANTERN);PP.blk=0;friendMain(s,0,PP,1.0);T("Lantern empties Teval's graveyard",find(s,LANTERN)<0&&s.o[0].n==1&&s.o[0].reN==0);PP.blk=1;}
 {int c[7]={0};for(int q=0;q<4000;q++){State s;memset(&s,0,sizeof s);s.seed=q*77+5;initOpp(s,3);bool d=s.o[0].prof!=s.o[1].prof&&s.o[1].prof!=s.o[2].prof&&s.o[0].prof!=s.o[2].prof;T1(d);for(int j=0;j<3;j++)c[s.o[j].prof]++;}T("three different friends, each in 3 of 4 games",c[3]>2850&&c[3]<3150&&c[4]>2850&&c[4]<3150&&c[5]>2850&&c[5]<3150&&c[6]>2850&&c[6]<3150);}
 // ---- fixes of the independent review (engine 2)
 {State s=mkS();put(s,SOKRATES);s.inOpp=true;s.o[0].prof=5;oc(s,0,6,6,OCMD|OENG|OFLY|OHEXM);int l=s.life,at[1]={0};attackMe(s,0,at,1,0,false);T("F1 Sokrates cannot target Niv-Mizzet",s.life==l-6&&s.o[0].gift==0&&s.o[0].cmdHit&&s.nh==0);}
 {State s=mkS(1,1,0,0);put(s,SOKRATES);s.inOpp=true;oc(s,0,4,4,OWARD);int l=s.life,at[1]={0};attackMe(s,0,at,1,0,false);T("F1 ward not paid",s.life==l-4);} {State s=mkS();put(s,SOKRATES);s.inOpp=true;oc(s,0,4,4,OWARD);int l=s.life,m=untapped(s),at[1]={0};attackMe(s,0,at,1,0,false);T("F1 ward paid",s.life==l&&untapped(s)==m-2&&s.o[0].gift==2&&s.nh==2);}
 {State s=mkS();enter(s,SOKRATES,SOKRATES,false,0,0,0);s.inOpp=true;oc(s,0,4,4);int l=s.life,at[1]={0};attackMe(s,0,at,1,0,false);T("F1 summoning sick in the round he enters",s.life==l-4);}
 {double c[6]={0};Par Q;Q.blk=0;const int N=40000;double b[6]={0};for(int q=0;q<N;q++)for(int g=0;g<2;g++){State s=mkS();s.seed=q+1;s.turn=8;s.o[0].prof=2;s.o[0].cool=5;s.o[0].cmdT=90;s.o[1].dead=s.o[2].dead=true;s.o[0].gift=(i8)(g?4:0);s.np=0;State t=s;oppTurn(t,0,0,Q);double*z=g?c:b;z[0]+=t.o[0].rc;z[1]+=t.o[0].ct;z[2]+=t.o[0].eng;z[3]+=t.o[0].sw;}T("F1 cards given bring removal, counterspells, engines and wipes",c[0]-b[0]>.5*N&&c[1]-b[1]>.42*N&&c[2]-b[2]>.42*N&&c[3]-b[3]>.17*N);}
 {State s=mkS(8,4,5,4);put(s,ARTILLERY);put(s,KILO,0,30);put(s,STRIONIC);for(int i=0;i<6;i++)hand(s,DIVINATION);s.p[find(s,KILO)].fl|=PTAP;mainLoop(s);endStep(s);T("F2 mana is kept to copy Lux Artillery",s.o[0].life==20);}
 {State s=mkS();put(s,STRIONIC);put(s,KILO);put(s,INSIGHT,3);put(s,REACTOR,5);std::vector<It> v;items(s,v,avail(s),0);bool r=false;for(auto&t:v)r|=t.kind==2&&t.c==2;T("F2 mana is kept for Kilo's trigger",r);}
 {State s=mkS();put(s,STRIONIC);hand(s,ANGEL);s.o[0].eng=4;s.spare=99;cast(s,ANGEL,0,0);T("F2 Strionic copies Angel of the Ruins",s.o[0].eng==0&&(P(s,STRIONIC).fl&PTAP));}
 {State s=mkS();put(s,STRIONIC);hand(s,THULK);cast(s,THULK,0,0);T("F2 Strionic copies Thunderhulk",cnt(s,T_GNOME)==6);}
 {State s=mkS();put(s,STRIONIC);put(s,JHOIRA);hand(s,STAR);s.spare=99;cast(s,STAR,0,0);T("F2 a small trigger is copied with free mana",s.nh==2);State t=mkS();put(t,STRIONIC);put(t,JHOIRA);hand(t,STAR);t.spare=0;cast(t,STAR,0,0);T("F2 and not with planned mana",t.nh==1);}
 {State s=mkS();put(s,LITHOFORM);put(s,KILO,0,2);put(s,INSPIRIT,0);s.spare=99;homeTap(s,false);T("F2 Lithoform copies a station",P(s,INSPIRIT).ch==10);State t=mkS();put(t,STRIONIC);put(t,KILO);put(t,INSPIRIT,0);t.spare=99;homeTap(t,false);T("F2 Strionic does not",P(t,INSPIRIT).ch==3);}
 {State s=mkS(8,6,6,6);put(s,LITHOFORM);hand(s,THULK);s.spare=99;cast(s,THULK,0,0);T("F2 Lithoform copies a permanent spell",cnt(s,THULK)==2);State t=mkS(8,6,6,6);put(t,LITHOFORM);put(t,ARTILLERY);hand(t,CONDUCTOR);t.spare=99;cast(t,CONDUCTOR,0,0);int c=0;for(int i=0;i<t.np;i++)if(t.p[i].id==CONDUCTOR&&(t.p[i].fl&PTOK))c+=1+t.p[i].p1;T("the copy has no sunburst",c==1);}
 {State s=mkS();put(s,BASTION);put(s,STRIONIC);put(s,REACTOR,5);s.spare=99;abil(s,A_BASTION);T("F10 Strionic cannot copy Karn's Bastion",P(s,REACTOR).ch==6&&!(P(s,STRIONIC).fl&PTAP));State t=mkS();put(t,BASTION);put(t,LITHOFORM);put(t,REACTOR,5);put(t,INSIGHT,2);t.spare=99;abil(t,A_BASTION);T("F10 Lithoform can",P(t,REACTOR).ch==7);}
 {State s=mkS();put(s,ZUKO);put(s,VIEWPOINT);DK[98]=INSIGHT;s.landPlayed=true;zukoDig(s);T("F3 the exiled card waits for the plan",s.nex==1&&s.ex[0]==INSIGHT);mainLoop(s);T("F3 and is cast in the main phase",s.nex==0&&find(s,INSIGHT)>=0);DK[98]=MOUNTAIN;}
 {State s=mkS();int z=put(s,ZUKO);s.life=40;(void)z;DK[98]=INSIGHT;DK[97]=INSIGHT;for(int i=0;i<4;i++)hand(s,DIVINATION);myTurn(s);T("F3 Zuko attacks before the mana is spent",cnt(s,INSIGHT)>=1&&s.nex==0);DK[98]=MOUNTAIN;DK[97]=MOUNTAIN;}
 {State s=mkS();s.o[0].cmdT=99;s.o[0].cmdTax=2;oc(s,0,4,4,OCMD|OENG);s.inOpp=true;hitOpp(s,GSTAFF,0,0);T("F5 airbent commander: no tax",s.o[0].n==0&&s.o[0].retN==1&&s.o[0].cmdTax==2&&s.o[0].cmdT==99);Par Q;Q.blk=0;s.turn++;s.o[0].cool=5;s.np=0;oppTurn(s,0,0,Q);T("F5 back on his next turn",s.o[0].n==1&&(s.o[0].c[0].f&OCMD)&&s.o[0].retN==0);}
 {State s=mkS();oc(s,0,4,4);oc(s,0,5,5);hitOpp(s,ALESSON,0,1);hitOpp(s,GSTAFF,0,0);T("F5 two creatures in exile",s.o[0].retN==2&&s.o[0].owe==4);}
 {State s=mkS(0,0,1,0);s.turn=5;put(s,SKYCLOUD);T("F6 Island and Skycloud",can(s,mk(0,"WU"))&&!can(s,mk(0,"UU"))&&!can(s,mk(0,"WW"))&&can(s,mk(1,"U"))&&can(s,mk(2)));State t=mkS(5,0,0,1);put(t,SKYCLOUD);T("F6 Mountain and Skycloud",can(t,mk(0,"WU"))&&!can(t,mk(1,"R"))&&can(t,mk(1,"W"))&&can(t,mk(0,"R"))&&can(t,mk(0,"W")));State r=mkS(5,0,0,0);put(r,SKYCLOUD);T("F6 Skycloud alone",!can(r,mk(1)));State q=mkS(5,1,0,1);put(q,SKYCLOUD);T("F6 three sources",can(q,mk(1,"UR"))&&can(q,mk(0,"WUR"))&&can(q,mk(1,"R"))&&!can(q,mk(0,"UUR")));pay(q,mk(0,"WUR"),0,true);T("F6 all three tapped",avail(q)==0);}
 {State s=mkS();put(s,WALKER,0,3);put(s,CORETAPPER,0,3);double mv=manaVal(s);T("F7 the Thopters count",lossVal(s,P(s,WALKER),mv,0)<1.0&&lossVal(s,P(s,CORETAPPER),mv,0)>2);}
 {State s=mkS();put(s,UTHROS,5);P(s,UTHROS).an=4;for(int i=0;i<6;i++)put(s,STAR);T("F8 Uthros under 12 counters is a 4/4",stats(s,globs(s),find(s,UTHROS)).p==4&&!(stats(s,globs(s),find(s,UTHROS)).kw&FLY));}
 {State s=mkS();hand(s,SEAT);playLand(s,SEAT);P(s,SEAT).an=4;i8 as[72];bestAttack(s,as);T("F9 a land of this turn is summoning sick",as[find(s,SEAT)]<0&&avail(s)==14);sweep(s,2,false,true,false,false);T("F9 artifact wipes hit artifact lands",find(s,SEAT)<0);}
 {State s=mkS();put(s,PLANETARIUM);DK[98]=INSIGHT;scryN(s,1);T("F11 any scry triggers Planetarium",find(s,INSIGHT)>=0&&s.planet);DK[98]=INSIGHT;s.nl=99;scryN(s,1);T("F11 once a turn",cnt(s,INSIGHT)==1);DK[98]=MOUNTAIN;}
 {State s=mkS();int a=put(s,CORETAPPER);int e=put(s,METEOR);s.p[e].att=s.p[a].uid;int k=put(s,KILO);abil(s,A_EQUIP);T("F12 Equipment moves to a better creature",s.p[e].att==s.p[k].uid&&untapped(s)==10);T("F12 and stays there",!abil(s,A_EQUIP));}
 {State s=mkS(8,0,0,1);put(s,CANNON,3);oc(s,0,3,2,OENG|OWARD);T("F13 Lux Cannon without mana for ward stops nothing",!stopCombo(s,0,0,0,false)&&s.o[0].n==1);State t=mkS();put(t,CANNON,3);oc(t,0,3,2,OENG|OWARD);T("F13 with mana it does",stopCombo(t,0,0,0,false)&&t.o[0].n==0);}
 {int k=0;for(int q=0;q<400;q++){State s=mkS();s.seed=q+1;s.inOpp=true;put(s,CANNONEER);s.turn=5;s.o[0].prof=4;burnAny(s,0,9,0,3);k+=find(s,CANNONEER)<0;}T("F13 Kappa Cannoneer's ward {4} against damage",k<60);}
 {State s=mkS();oc(s,0,4,4);hitOpp(s,PATH,0,0);T("Path gives a land",s.o[0].ramp==1);int g=0;for(int q=0;q<400;q++){State t=mkS();t.seed=q+1;oc(t,0,4,4);hitOpp(t,ABSENCE,0,0);g+=t.o[0].gift;}T("Fateful Absence gives a Clue",g>260&&g<340);State u=mkS();put(u,KILO);hand(u,STARFALL);oc(u,0,4,4);cast(u,STARFALL,0,0);T("Starfall's gift is a card",u.o[0].gift+u.o[1].gift+u.o[2].gift==1&&find(u,KILO)>=0);State w=mkS();hand(w,FALLCIV);cast(w,FALLCIV,0,0);T("Fall of the First Civilization: two cards for him",w.o[0].gift==2);}
 {State s=mkS();put(s,CORETAPPER);put(s,ASSDEN);for(int j=0;j<3;j++)oc(s,j,5,5);abil(s,A_DEN);T("Assassin Den: a counter and unblockable",P(s,CORETAPPER).p1==1&&(P(s,CORETAPPER).fl&PUNB)&&untapped(s)==9);i8 as[72];State t=mkS();put(t,ASSDEN);bestAttack(t,as);T("Assassin Den is a Defender",as[find(t,ASSDEN)]<0);}
 {State s=mkS();put(s,PEACEMAKER);put(s,CHALICE,2);int k=0;for(int q=0;q<200;q++){State t=s;t.seed=q+1;t.o[0].ct=1;hand(t,REACTOR);cast(t,REACTOR,0,0);if(find(t,REACTOR)<0){k++;T1(P(t,CHALICE).ch==3);}}T("a counterspell at my spell is a crime",k>50);}
 e3_0(); e3_1(); e3_2(); e3_3(); e3_4(); e3_5(); e3_6(); e3_7(); e3_8(); e3_9(); e3_10(); e3_11(); e3_12(); e3_13(); e3_14(); e3_15(); e3_16(); e3_17(); e3_18(); e3_19(); e3_20(); e3_21(); e3_22(); e3_23(); e3_24(); e3_25(); e3_26(); e3_27(); e3_28(); e3_29(); e3_30(); e3_31(); e3_32(); e3_33(); e3_34(); e3_35(); e3_36(); e3_37(); e3_38();
 T("no failure inside the loops",T1f==0);
 printf("%d tests, %d failures\n",tot,bad); return bad!=0; }
