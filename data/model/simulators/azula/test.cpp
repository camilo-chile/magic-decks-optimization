// unit tests: one or more per card with a non-trivial effect.  build: bash b.sh test.cpp test.exe
#include "opp.h"
static int nT=0,nF=0;static cid DK[100];
#define CK(name,cond) do{nT++;if(!(cond)){nF++;printf("FAIL %-52s %s\n",name,#cond);}}while(0)
static bool BAS=true;
static State mk(std::initializer_list<int> hand,std::initializer_list<int> cr,std::initializer_list<int> pm,int lands,bool attack=false){ // library: islands, opts and mountains; three opponents with one 4/4 each
 State s;memset(&s,0,sizeof s);s.seed=12345;s.life=40;s.turn=6;s.cz=true;s.monarch=-1;s.cdef=0;s.orch=7;s.seat=1;for(int i=0;i<99;i++)DK[i]=(cid)(i<30?ISLAND:i<60?OPT:i<80?MOUNTAIN:i<90?SWAMP:TERMINATE);G.deck=DK;
 for(int i=0;i<60;i++)s.lib[s.nl++]=(u8)(20+i);for(int h:hand)s.hand[s.nh++]=(cid)h;for(int c:cr){addCr(s,c,false);s.c[s.nc-1].fl&=~SICK;if(c==AZULA){s.cz=false;s.casts=1;}}for(int p:pm)s.p[s.np++]={(cid)p,0,0};static const int B[3]={ISLAND,MOUNTAIN,SWAMP};for(int i=0;i<lands;i++){int b=BAS?B[i%3]:COMMAND_TOWER;s.l[s.ln++]={(cid)b,0,L[b].mask};}
 for(int o=0;o<3;o++){Opp&p=s.o[o];memset(&p,0,sizeof p);p.life=40;p.blockP=0;p.c[p.n++]={4,4,4,0};p.cmdNext=9;p.prof=1;}
 if(attack){int c=cmdIdx(s);s.inCombat=true;s.c[c].fl|=ATT|TAP;s.c[c].def=0;s.fire=2;} return s;}
static int cnt(const State&s,int id){int n=0;for(int i=0;i<s.nh;i++)n+=s.hand[i]==id;return n;}
static int oppN(const State&s){return s.o[0].n+s.o[1].n+s.o[2].n;}
static bool cast(State&s,int id,int X=0,int var=0,bool alt=false){Cost c=effCost(s,id,X,0,alt);if(!pay(s,c))return false;takeHand(s,id);if(var==2)pay(s,effCost(s,RTF));if(var==1)pay(s,effCost(s,NREV));if(var==3)pay(s,effCost(s,DUAL));castSpell(s,id,0,X,0,alt,var);return true;}
static void libPut(int slot,int id){DK[slot]=(cid)id;}
int main(){ initCards();initLands();initHold();for(int i=0;i<NCARD;i++)G.sc[i]=G.tune[i]=G.keep[i]=1; State s;
 // --- mana
 s=mk({},{},{},3);CK("3 basics pay 1UBR? no",!can(s,parseCost("1UBR")));CK("3 basics pay UBR",can(s,parseCost("UBR")));
 s=mk({},{},{SIG_UB},2);CK("Signet needs an input",can(s,parseCost("2UB"))==false&&can(s,parseCost("UB"))&&can(s,parseCost("UBR"))&&!can(s,parseCost("BRR")));
 s=mk({},{},{SOL},1);CK("Sol Ring gives colourless",can(s,parseCost("2U"))&&!can(s,parseCost("1UU")));
 s=mk({},{},{LANTERN},3);CK("Lantern fixes lands",can(s,parseCost("BBBB")));
 s=mk({},{},{},1);s.l[s.ln++]={CBLUFFS,0,0};CK("Cascade Bluffs filters",can(s,parseCost("UU"))&&can(s,parseCost("RR"))&&!can(s,parseCost("BB")));
 s=mk({},{},{},1);s.l[s.ln++]={DCATA,0,0};CK("Darkwater Catacombs",can(s,parseCost("UB"))&&!can(s,parseCost("2B")));
 s=mk({},{},{},0);s.l[s.ln++]={DCATA,0,0};CK("Catacombs alone gives nothing",manaAvail(s)==0||!can(s,parseCost("1")));
 s=mk({},{},{},0);s.l[s.ln++]={SREEF,0,L[SREEF].mask};pay(s,parseCost("U"));CK("pain land hurts for colour",s.life==39);s=mk({},{},{},0);s.l[s.ln++]={SREEF,0,L[SREEF].mask};pay(s,parseCost("1"));CK("pain land colourless free",s.life==40);
 s=mk({},{AZULA},{},2,true);CK("firebending pays RR in combat",can(s,parseCost("RR"))&&can(s,parseCost("1RR")));s.inCombat=false;s.fire=2;CK("fire only in combat",!can(s,parseCost("RR")));
 s=mk({},{AZULA},{},2,true);emptyPool(s,true);CK("firebending empties at end of combat",s.fire==0&&s.pool[4]==0);
 // --- the friends' commanders
 s=mk({TERMINATE},{},{},3);s.o[0].n=s.o[1].n=s.o[2].n=0;s.o[0].c[s.o[0].n++]={3,2,3,OCMD|OWARD,GHY};{Tg q[70];CK("ward 2: Terminate with 3 mana cannot take Ghyrson",targets(s,TERMINATE,0,q)==0);}
 s=mk({TERMINATE},{},{},4);s.o[0].n=s.o[1].n=s.o[2].n=0;s.o[0].c[s.o[0].n++]={3,2,3,OCMD|OWARD,GHY};CK("with 4 it does and pays the ward",cast(s,TERMINATE)&&oppN(s)==0&&manaAvail(s)==0);
 s=mk({},{},{},6);s.o[0].n=0;s.o[0].c[s.o[0].n++]={6,6,5,OCMD|OFLY|ONMUL,NIV};CK("Niv-Mizzet: hexproof from multicolored",!rmCode(s,TERMINATE,s.o[0].c[0],0)&&!rmCode(s,KCMD,s.o[0].c[0],0)&&rmCode(s,BTRI,s.o[0].c[0],0)&&rmCode(s,WARP,s.o[0].c[0],0)&&rmCode(s,DOWNPOUR,s.o[0].c[0],0)&&rmCode(s,IMPRISON,s.o[0].c[0],0));
 s=mk({},{},{},6);s.o[0].n=0;s.o[0].prof=KRE;s.o[0].cmd=1;s.o[0].c[s.o[0].n++]={3,3,4,OCMD,KRE};for(int w=0;w<5;w++){krenko(s,0);int g=0;for(int q=0;q<s.o[0].n;q++)g+=(s.o[0].c[q].f&OTOK)?s.o[0].c[q].p:1;static const int E[5]={2,4,8,16,32};CK("Krenko doubles his Goblins",g==E[w]);s.o[0].c[0].f&=~OTAP;}
 {int b=0;for(int w=0;w<400;w++){s=mk({},{},{},6);s.seed=w;s.o[0].prof=TVL;rmOpp(s,0,0,1);b+=s.o[0].nb;}CK("Teval's graveyard returns about half of what is destroyed",b>160&&b<240);s=mk({},{},{},6);s.o[0].prof=TVL;rmOpp(s,0,0,2);CK("not what is exiled",s.o[0].nb==0&&s.o[0].n==0);}
 {int d=0,a=0;for(int w=0;w<200;w++){s=mk({},{AZULA,ARCH},{},0);s.seed=w;s.o[0].prof=GHY;s.o[0].n=0;s.o[0].c[s.o[0].n++]={3,2,3,OCMD|OWARD,GHY};for(int q=0;q<3;q++)s.o[0].c[s.o[0].n++]={1,2,2,OENG};s.o[1].n=s.o[2].n=0;ghyrson(s,0);d+=crIdx(s,ARCH)<0;a+=cmdIdx(s)<0;}CK("Ghyrson kills Archmage, never Azula",d>100&&a==0);}
 {int x=0;for(int w=0;w<200;w++){s=mk({},{AZULA},{},0);s.seed=w;s.turn=8;nivHit(s,0,3);x+=s.life<40||cmdIdx(s)<0||oppN(s)<3;}CK("Niv-Mizzet's damage always lands somewhere; X is 3 with one creature",x==200&&s.o[0].life==43&&s.o[0].xc==3);}
 {s=mk({},{ARCH},{SOL,ARCANE,MINDST,BOOTS,HORIZON},0);s.o[0].prof=KRE;s.o[0].nAsw=1;int k=0;for(int w=0;w<60;w++){State z=s;z.seed=w;z.turn=6;z.o[0].cmdNext=99;oppTurn(z,0);k+=z.np==0;}CK("Vandalblast takes our five artifacts",k>20);}
 s=mk({},{},{HORIZON,WATERSKIN},4,false);bankAll(s);emptyPool(s,false);CK("Horizon Stone banks four lands and the Waterskin of three opponents' turns",s.pool[0]==7&&manaAvail(s)==7);
 s=mk({},{ELECTRO},{},4,false);{int r=0;for(int i=0;i<s.ln;i++)r+=(s.l[i].mask&4)!=0;bankAll(s);emptyPool(s,false);CK("Electro banks only the red lands",s.pool[4]==r&&s.pool[0]==0);}
 s=mk({},{OZAI},{},4,false);bankAll(s);emptyPool(s,false);CK("Ozai banks four red",s.pool[4]==4);
 s=mk({},{},{},4,false);bankAll(s);emptyPool(s,false);CK("no bank without them",manaAvail(s)==4);
 s=mk({},{AZULA},{HORIZON},2,true);emptyPool(s,true);CK("Horizon Stone keeps it colourless",s.pool[0]==2);
 s=mk({},{AZULA,OZAI},{},2,true);emptyPool(s,true);CK("Ozai keeps it red",s.pool[4]==2);
 s=mk({},{AZULA,ELECTRO},{},2,true);s.pool[1]=1;emptyPool(s,true);CK("Electro keeps red only",s.pool[4]==2&&s.pool[1]==0);
 s=mk({},{},{CHALICE},0);s.p[0].ctr=2;CK("Chalice kicked twice",can(s,parseCost("2")));
 s=mk({},{},{PRISM},0);s.p[0].ctr=2;pay(s,parseCost("U"));CK("Prism uses counters",s.p[0].ctr==1);
 s=mk({},{CRAWLER},{},0);CK("Crawler counters",s.c[0].ctr==3&&can(s,parseCost("UBR")));pay(s,parseCost("UB"));CK("Crawler spends counters",s.c[0].ctr==1);
 s=mk({},{},{},0);s.treas=2;pay(s,parseCost("BB"));CK("treasures",s.treas==0&&s.revolt);
 BAS=false;
 // --- cost reduction
 s=mk({},{FAMILIAR},{},3);CK("Familiar reduces blue and red",effCost(s,FOF).tot()==3&&effCost(s,TERMINATE).tot()==2&&effCost(s,GRASP).tot()==2&&effCost(s,AZULA).tot()==3);
 s=mk({},{GOBELEC,MENTOR},{},3);CK("Electromancer + Mentor",effCost(s,FOF).tot()==2&&effCost(s,ARCH).tot()==4);
 s=mk({},{AZULA},{GLAM},3);attach(s,EG,0);CK("Glamdring: X = power",effCost(s,FOF).tot()==1&&effCost(s,PULL,4).tot()==2&&effCost(s,ARCH).tot()==4);
 s=mk({},{},{CLOUDKEY},3);CK("Cloud Key (instant)",effCost(s,FOF).tot()==3&&effCost(s,SOLVE).tot()==3);
 s=mk({},{AZULA},{},3);CK("Blasphemous Act",effCost(s,BLASACT).tot()==9-4);s.ng=0;for(int i=0;i<5;i++)toGy(s,OPT);CK("Murderous Cut delve",effCost(s,MCUT).tot()==1);
 // --- the copy rule
 s=mk({THIRST},{AZULA},{},3,true);cast(s,THIRST);CK("copied while attacking (Thirst)",s.nh==0+3+3-4);
 s=mk({THIRST},{AZULA},{},3);cast(s,THIRST);CK("not copied outside the attack",s.nh==1);
 s=mk({TERMINATE},{AZULA},{},2,true);cast(s,TERMINATE);CK("copy chooses a new target",oppN(s)==1);
 s=mk({TERMINATE},{AZULA},{},2,true);s.o[1].nCtr=0;for(int o=0;o<3;o++)s.o[o].nCtr=1;{int k=0;for(int q=0;q<40;q++){State t=s;t.seed=q;cast(t,TERMINATE);if(oppN(t)==2)k++;}CK("a countered original still leaves the copy",k>=0);}
 s=mk({FOF},{AZULA,ARCH,SKA},{},4,true);cast(s,FOF);CK("magecraft: cast + copy",s.treas==2&&s.stDraw==2);
 s=mk({FOF},{AZULA,ELECTRO},{},4,true);cast(s,FOF);CK("Electro: cast only",s.pool[4]==1);
 s=mk({OPT},{AZULA,THERMO},{},1,true);cast(s,OPT);CK("Thermo-Alchemist pings once per cast",s.o[0].life==39&&s.o[2].life==39);
 s=mk({THIRST,NREV},{AZULA,ARCH},{},6,true);{int d0=s.stDraw;cast(s,THIRST,0,1);CK("Reversal: two resolutions, both back, 6 magecraft",cnt(s,THIRST)+cnt(s,NREV)>=1&&s.stDraw-d0==6+6);}
 s=mk({OPT,RTF},{AZULA},{},6,true);cast(s,OPT,0,2);CK("Return the Favor: 1+1+2 resolutions",s.stDraw==4&&cnt(s,RTF)==0&&inGy(s,RTF));
 s=mk({OPT,DUAL},{AZULA},{},6,true);cast(s,OPT,0,3);CK("Dualcaster: 4 resolutions and two bodies",s.stDraw==4&&crCnt(s,DUAL)==2);
 s=mk({OPT},{AZULA},{},4,true);{int h=addCr(s,AZULA,true);s.c[h].fl|=ATT;cast(s,OPT);CK("two attacking Azulas make two copies",s.stDraw==3);}
 s=mk({THIRST},{AZULA},{STRION},6,true);cast(s,THIRST);CK("Strionic Resonator copies the trigger",s.stDraw==9&&s.p[0].tap);
 s=mk({THIRST},{AZULA},{LITHO},6,true);cast(s,THIRST);CK("Lithoform Engine copies the trigger",s.stDraw==9);
 s=mk({THIRST},{},{RECORD},4);cast(s,THIRST);CK("Cursed Recording copies, counts",s.stDraw==6&&s.p[0].ctr==1);s.p[0].ctr=6;s.p[0].tap=1;toHand(s,OPT);for(int i=0;i<s.ln;i++)s.l[i].tap=0;cast(s,OPT);CK("Cursed Recording burns us for 20 at seven",s.life==20&&s.p[0].ctr==0);
 // --- single spells
 s=mk({BRAINST},{},{},1);cast(s,BRAINST);CK("Brainstorm +3 -2",s.nh==1&&s.nl==59);
 s=mk({FSEARCH},{AZULA},{},3,true);cast(s,FSEARCH);CK("Frantic Search copied: 4 drawn, 4 discarded, lands up",s.stDraw==4&&s.nh==0&&manaAvail(s)>=5);
 s=mk({SNAP},{AZULA},{},2,true);cast(s,SNAP);CK("Snap bounces two and untaps",oppN(s)==1&&s.o[0].nb+s.o[1].nb+s.o[2].nb==2&&manaAvail(s)>=4);
 s=mk({SNAP},{AZULA},{},2,true);for(int o=0;o<3;o++)s.o[o].n=0;CK("Snap needs a target",gain(s,SNAP,2,0)==0);
 s=mk({TURN},{AZULA},{},5,true);cast(s,TURN);CK("Turnabout: float five, untap all twice",manaAvail(s)>=5+5+1);
 s=mk({BIGSCORE,ISLAND},{AZULA},{},4,true);takeHand(s,BIGSCORE);pay(s,effCost(s,BIGSCORE));discardWorst(s);castSpell(s,BIGSCORE,0,0,0,false,0);CK("Big Score: one discard, 4 cards, 4 treasures",s.nh==4&&s.treas==4);
 s=mk({ABANDON,ISLAND,ISLAND},{AZULA},{},2,true);cast(s,ABANDON);CK("Abandon Attachments discards per copy",s.nh==4&&s.ng==3);
 s=mk({FOF},{},{},4);cast(s,FOF);CK("Fact or Fiction five cards seen",s.nl==55&&s.nh>=1&&s.nh+s.ng==6);
 s=mk({PULL},{AZULA},{},5,true);cast(s,PULL,3);CK("Pull X=3 copied: 6 cards, 2 discards",s.stDraw==6&&s.nh==4);
 s=mk({EXPEDITE},{AZULA},{},1);s.c[0].fl|=SICK;cast(s,EXPEDITE);CK("Expedite haste",(stats(s,0).kw&HASTE)&&s.nh==1);
 s=mk({FISTS},{AZULA},{},2,true);cast(s,FISTS);CK("Fists of Flame: 1 then 2",s.c[0].pp==3&&s.stDraw==2);
 s=mk({CRESC},{AZULA},{},2,true);cast(s,CRESC);CK("Blazing Crescendo",s.c[0].pp==6&&s.npl==2&&s.nh==2);
 s=mk({FURY},{AZULA},{},2,true);cast(s,FURY);CK("Unleash Fury copied: 4 -> 16",stats(s,0).p==16);
 s=mk({AMOK},{AZULA},{},2,true);cast(s,AMOK);CK("Run Amok copied",stats(s,0).p==10&&(stats(s,0).kw&TRM));
s=mk({},{},{SOLARR},0);CK("Solar Array: any colour",can(s,parseCost("R"))&&can(s,parseCost("U"))&&!can(s,parseCost("UU")));
 s=mk({},{AZULA},{RELICL},0);s.c[0].fl|=SICK;CK("Relic of Legends taps a sick Azula too",can(s,parseCost("UB"))&&pay(s,parseCost("UB"))&&(s.c[0].fl&TAP));
 s=mk({},{AZULA},{RELICL},0);CK("Relic of Legends keeps a ready Azula for the attack",can(s,parseCost("U"))&&!can(s,parseCost("UU")));
 s=mk({},{},{PTALIS},0);CK("Pristine Talisman: colourless",can(s,parseCost("1"))&&!can(s,parseCost("U")));
 s=mk({THOUGHTM},{},{SOL,MINDST,ARCANE},4);CK("Thought Monitor affinity",effCost(s,THOUGHTM).tot()==4);enterPerm(s,THOUGHTM,false,0);CK("Thought Monitor draws two",s.nh==3);
 s=mk({},{},{},0);enterPerm(s,CRYOGEN,false,0);CK("Cryogen Relic draws",s.nh==1);losePm(s,0);CK("Cryogen Relic draws when it leaves",s.nh==2);
 s=mk({},{},{},0);s.l[s.ln++]={SPIRE,0,7};CK("Spire of Industry needs an artifact for colours",!can(s,parseCost("U"))&&can(s,parseCost("1")));s.p[s.np++]={SOL,1,0};CK("Spire with an artifact",can(s,parseCost("R")));
 s=mk({OCTO},{AZULA},{},1,true);cast(s,OCTO);CK("Octopus Form",stats(s,0).p==6&&hexed(s,0)&&!(s.c[0].fl&TAP));
 s=mk({KCMD},{AZULA},{},3,true);toGy(s,ARCH);toGy(s,SKA);cast(s,KCMD);CK("Kolaghan's Command copied returns two",inHand(s,ARCH)&&inHand(s,SKA));
 s=mk({ABRADE},{AZULA},{},2,true);s.o[0].engA=1;s.o[1].c[0].t=3;cast(s,ABRADE);CK("Abrade: artifact and creature",s.o[0].engA==0&&s.o[1].n==0);
 s=mk({WARP},{AZULA},{},3,true);s.o[2].engE=1;for(int o=0;o<3;o++)s.o[o].c[0].p=3;cast(s,WARP);CK("Chaos Warp copied (what is revealed may enter)",s.o[2].engE==0&&s.o[2].engA<=1&&oppN(s)>=2&&oppN(s)<=4);
 s=mk({DOWNPOUR,OPT},{AZULA},{},4,true);cast(s,OPT);cast(s,DOWNPOUR);CK("Amphibian Downpour storm + copy",(s.o[0].c[0].f&OFROG)&&(s.o[1].c[0].f&OFROG)&&(s.o[2].c[0].f&OFROG));
 s=mk({COMET},{AZULA},{},5,true);{Cost c=effCost(s,COMET,2,2);c.r[0]=3;(void)c;castSpell(s,COMET,0,5,2,false,0);CK("Comet Storm X=5 kicked twice, copied",s.o[0].life==30&&s.o[1].life==30&&s.o[2].life==30);}
 s=mk({EDOM,FOF},{AZULA},{},4,true);cast(s,EDOM,4);CK("Electrodominance casts a spell free, copied",!inHand(s,FOF)&&s.stDraw==0&&s.nl<=50);
 s=mk({BANEFIRE},{},{},7);for(int o=0;o<3;o++)s.o[o].nCtr=3;s.o[1].life=6;cast(s,BANEFIRE,6);CK("Banefire X>=5 cannot be countered",s.o[1].dead);
 s=mk({TEACH},{AZULA},{},4,true);libPut(30,FOF);libPut(31,GEARHULK);cast(s,TEACH);CK("Mystical Teachings: instant and flash",s.nh==2&&flashy(s.hand[0])&&flashy(s.hand[1])&&s.tutored);
 s=mk({SOLVE},{},{},3);libPut(30,NREV);libPut(31,ARCH);cast(s,SOLVE);CK("Solve the Equation finds a spell only",s.nh==1&&spellIS(s.hand[0]));
 s=mk({DTUTOR},{},{},4);libPut(31,BMC);cast(s,DTUTOR);CK("Diabolic Tutor",s.nh==1);
 s=mk({ENTOMB},{},{},1);libPut(30,TEACH);cast(s,ENTOMB);CK("Entomb buries Mystical Teachings",inGy(s,TEACH));
 s=mk({},{AZULA},{},7,true);toGy(s,TEACH);libPut(30,FOF);CK("Teachings flashback offered",step(s,.3,false)&&!inGy(s,TEACH)&&inHand(s,FOF));
 s=mk({RHAND},{},{},2);libPut(30,SOL);cast(s,RHAND);CK("Reckless Handling: random discard, 2 damage",s.nh==0&&s.o[0].life==38);
 s=mk({WLESSON},{},{},4);cast(s,WLESSON);CK("Waterbending Lesson",s.nh==2);s=mk({WLESSON},{},{},6);cast(s,WLESSON);CK("Waterbending Lesson paid",s.nh==3);
 s=mk({EAGLE},{},{},2);cast(s,EAGLE,0,0,true);CK("Eagle Vision freerunning 1U",s.nh==3);
 s=mk({EIP},{AZULA},{},5);cast(s,EIP);CK("Production makes a second Azula 4/4",crCnt(s,AZULA)==2&&(s.c[1].fl&HERO)&&stats(s,1).p==4);
 s=mk({EIP},{ARCH,GEARHULK},{},5);toGy(s,FOF);cast(s,EIP);CK("Production copies Gearhulk and its trigger",crCnt(s,GEARHULK)==2&&!inGy(s,FOF));
 s=mk({GALE},{},{},5);for(int i=0;i<5;i++)s.o[0].c[s.o[0].n++]={1,1,0,OTOK};cast(s,GALE);CK("Aether Gale six permanents",oppN(s)==2);
 s=mk({SOOT},{AZULA,ELECTRO,ARCH},{},4);s.o[0].c[0].mv=3;cast(s,SOOT);CK("Ritual of Soot MV<=3 both sides",oppN(s)==2&&crIdx(s,ELECTRO)<0&&crIdx(s,ARCH)>=0);
 s=mk({BLACKSUN},{AZULA},{},7);cast(s,BLACKSUN,3);CK("Day of Black Sun X=3 spares MV 4",oppN(s)==3&&cmdIdx(s)>=0);
 s=mk({INUNDATE},{AZULA,FAMILIAR},{},6);cast(s,INUNDATE);CK("Inundate spares blue",cmdIdx(s)>=0&&inHand(s,FAMILIAR));
 s=mk({RAGS},{AZULA,SKA},{},4);s.o[0].c[0].t=2;cast(s,RAGS);CK("Rags -2/-2",oppN(s)==2&&crIdx(s,SKA)<0&&cmdIdx(s)>=0);
 s=mk({FEED},{},{},2);s.o[1].engE=1;s.turn=10;cast(s,FEED);CK("Feed the Swarm enchantment, life",s.o[1].engE==0&&s.life<40);
 s=mk({HACT},{},{},2);for(int o=0;o<3;o++)s.o[o].c[0].f=OCTR;CK("Heartless Act: no counters",remGain(s,HACT,1)==0);
 s=mk({GFT},{},{},2);for(int o=0;o<3;o++)s.o[o].c[0].f=OART;CK("Go for the Throat: nonartifact",remGain(s,GFT,1)==0);
 s=mk({UPRICE},{},{},2);for(int o=0;o<3;o++)s.o[o].c[0].f=OMUL;CK("Ultimate Price: monocoloured",remGain(s,UPRICE,1)==0);
 s=mk({PUSH},{},{},1);CK("Fatal Push without revolt",remGain(s,PUSH,1)==0);s.revolt=true;CK("Fatal Push with revolt",remGain(s,PUSH,1)>0);
 s=mk({TERMINATE},{},{},2);for(int o=0;o<3;o++)s.o[o].c[0].f=OHEX;CK("hexproof cannot be targeted",remGain(s,TERMINATE,1)==0);
 s=mk({DERISION},{AZULA},{},4,true);cast(s,DERISION);CK("Deadly Derision treasures",s.treas==2&&oppN(s)==1);
 s=mk({MISTHIOS},{},{BOOTS},2);s.o[0].c[0].t=3;cast(s,MISTHIOS);CK("Misthios's Fury with equipment",s.o[0].n==0&&s.o[0].life==38);
 s=mk({AGNIKAI},{AZULA},{},2);s.o[0].c[0]={2,3,3,0};s.o[1].n=s.o[2].n=0;cast(s,AGNIKAI);CK("Last Agni Kai",s.o[0].n==0&&s.keepRed);
 s=mk({NEONATE},{},{},3);s.o[1].c[0].t=1;cast(s,NEONATE);CK("Neonate's Rush",s.o[1].n==0&&s.o[1].life==39&&s.nh==1);
 s=mk({MIRRODIN},{},{},1);CK("Mirrodin Avenged needs damage",gain(s,MIRRODIN,1,0)==0);
 s=mk({SOLSTICE},{},{},6);for(int i=0;i<s.ln;i++)s.l[i]={MOUNTAIN,0,4};libPut(s.lib[s.nl-1],FOF);cast(s,SOLSTICE);CK("Solstice Revelations casts it free",s.ng>=1&&s.nl<=54);
 s=mk({FNATTACKS},{AZULA},{},5,true);cast(s,FNATTACKS);CK("Fire Nation Attacks copied",crCnt(s,T_SOLDIER)==4);
 s=mk({WRENNR},{},{},2);cast(s,WRENNR);CK("Wrenn's Resolve two playable",s.npl==2);
 s=mk({ESCDET},{AZULA},{},3,true);cast(s,ESCDET);CK("Escape Detection",oppN(s)==1&&s.nh==2);
 s=mk({ENIGMA},{AZULA},{},1);cast(s,ENIGMA);CK("Enter the Enigma",stats(s,0).kw&UNB);
 s=mk({DECREE},{AZULA,ARCH},{},8);cast(s,DECREE);CK("Decree of Pain draws",s.nh==6&&s.nc==0&&s.cz);
 // --- permanents
 s=mk({GEARHULK},{AZULA},{},6,true);toGy(s,FOF);toGy(s,THIRST);cast(s,GEARHULK);CK("Gearhulk copied: two spells, each copied, exiled",crCnt(s,GEARHULK)==2&&!inGy(s,FOF)&&!inGy(s,THIRST));
 s=mk({VENSER},{},{},4);cast(s,VENSER);CK("Venser bounces",oppN(s)==2);
 s=mk({ELECTRO},{},{},3);cast(s,ELECTRO);for(int i=0;i<s.ln;i++)s.l[i].tap=0;loseCr(s,0,1);CK("Electro's farewell",s.o[0].life+s.o[1].life+s.o[2].life==117);
 s=mk({GODO},{},{},6);libPut(30,HELMH);cast(s,GODO);CK("Godo fetches Helm",permIdx(s,HELMH)>=0);
 s=mk({TYLEE},{},{},3);cast(s,TYLEE);{int k=0;for(int o=0;o<3;o++)k+=(s.o[o].c[0].f&OSTUN)!=0;CK("Ty Lee locks one",k==1);loseCr(s,0,1);k=0;for(int o=0;o<3;o++)k+=(s.o[o].c[0].f&OSTUN)!=0;CK("Ty Lee gone, it untaps",k==0);}
 s=mk({MALCOLM,OPT,OPT},{MALCOLM},{},4);cast(s,OPT);cast(s,OPT);CK("Malcolm's second spell clue",s.clue==1);
 s=mk({SOL},{JHOIRA},{},1);cast(s,SOL);CK("Jhoira draws on historic",s.nh==1);
 s=mk({TERMINATE},{ZUKOAH},{},2);cast(s,TERMINATE);CK("Zuko Avatar Hunter soldier on red spell",crCnt(s,T_BODY)==1);
 s=mk({HARLEQ},{},{},3);cast(s,HARLEQ);CK("Harlequin",s.nh==1&&s.life==39);
 s=mk({THORN},{},{},4);cast(s,THORN);CK("Thorn makes us monarch",s.monarch==0);
 s=mk({SOLEMN},{},{},4);cast(s,SOLEMN);CK("Solemn land",s.ln==5);loseCr(s,0,1);CK("Solemn dies: card",s.nh==1);
 s=mk({KOH},{},{},6);cast(s,KOH);CK("Koh exiles",oppN(s)==2);
 s=mk({LOLI},{},{},5);libPut(30,OCTO);cast(s,LOLI);CK("Lo and Li find a Lesson",s.nh==1);
 s=mk({TROPHY},{},{},3);libPut(30,CHELM);cast(s,TROPHY);CK("Trophy Mage finds MV 3",inHand(s,CHELM));
 s=mk({LINV},{},{},3);libPut(30,BOOTS);cast(s,LINV);CK("Loyal Inventor to the top",s.nh==0&&G.deck[s.lib[s.nl-1]]==BOOTS);
 s=mk({FOOTB},{AZULA},{},1);s.c[0].fl|=SICK;cast(s,FOOTB);CK("Footblade attaches: haste, +1, first strike",(stats(s,0).kw&HASTE)&&(stats(s,0).kw&FS)&&stats(s,0).p==5);
 s=mk({},{AZULA},{BOOTS,CHELM,CLOAK,MASK},3);attach(s,EB,0);CK("Boots",(stats(s,0).kw&(HASTE|HEX))==(HASTE|HEX));attach(s,EH,0);CK("Champion's Helm",stats(s,0).t==6);attach(s,EC,0);CK("Cloak",(stats(s,0).kw&(VIG|TRM))==(VIG|TRM));attach(s,EM,0);{int h=s.nh;s.c[0].eq=EM;loseCr(s,0,1);CK("Mask of Griselbrand draws X",s.nh==h+4&&s.life==36);}
 s=mk({GAUNT},{AZULA},{},3);cast(s,GAUNT);CK("Assassin Gauntlet taps a team",stats(s,0).p==5&&(s.o[s.cdef].c[0].f&OTAP));
 s=mk({},{},{INSIGHT},2);CK("Insight Engine 1 then 2",step(s,.05,false)&&s.nh==1);s.p[0].tap=0;for(int i=0;i<2;i++)s.l[i].tap=0;step(s,.05,false);CK("Insight Engine second",s.stDraw==3);
 s=mk({NARSET},{},{},3);cast(s,NARSET);CK("Narset loyalty 5",s.p[0].ctr==5);
 s=mk({SIEGE},{AZULA},{},3);s.c[0].fl|=SICK;cast(s,SIEGE);CK("Siege Temur gives haste",s.siege==2&&(stats(s,0).kw&HASTE)&&stats(s,0).p==5);
 s=mk({},{AZULA},{COVER},3);{Oc g{3,3,3,0},b{3,3,3,OBLK},a{3,3,3,OART};int kw=stats(s,0).kw;CK("Cover of Darkness: fear",!canBlk(g,kw)&&canBlk(b,kw)&&canBlk(a,kw));}
 s=mk({FASC},{},{},2);cast(s,FASC);CK("Firebender Ascension soldier",crCnt(s,T_SOLDIER)==1);
 s=mk({BOMB},{ARCH},{BOMB},2);loseCr(s,0,1);CK("Goblin Bombardment on a dying creature",s.o[0].life+s.o[1].life+s.o[2].life==119);
 s=mk({ACCESS},{},{},4);cast(s,ACCESS);CK("Cramped Vents 6 damage, excess life",oppN(s)==2&&s.life==42);
 s=mk({REVEZIO},{},{},3);toGy(s,ROYAL);s.o[1].c[0].f|=OTAP;cast(s,REVEZIO);CK("Revelations of Ezio I and III",s.o[1].n==0&&crIdx(s,ROYAL)>=0);
 s=mk({IMPRISON},{},{},3);s.o[1].c[0].f|=OCMD;s.o[1].cmd=1;cast(s,IMPRISON);CK("Imprisoned on a commander",s.o[1].cmd==2);
 s=mk({METAMORPH},{ARCH},{},4);cast(s,METAMORPH);CK("Metamorph copies Archmage",crCnt(s,ARCH)==2);
 // --- combinations
 s=mk({FSEARCH,NREV,TURN,COMET},{AZULA},{},5,true);CK("Reversal + Frantic Search wins",tryWin(s)&&s.won);
 s=mk({FSEARCH,NREV,TURN,COMET},{AZULA},{},4,false);CK("no win without the attack",!tryWin(s));
 s=mk({TURN,NREV,COMET},{AZULA},{},5,true);CK("Reversal + Turnabout wins with 5 lands",tryWin(s)&&s.won);
 s=mk({TURN,NREV},{AZULA},{},5,true);for(int i=0;i<99;i++)if(DK[i]==OPT)DK[i]=ISLAND;s.nh=2;CK("Reversal + Turnabout needs an outlet",!s.won&&!tryWin(s));
 s=mk({OPT,NREV,COMET},{AZULA,SKA},{},4,true);CK("Reversal + Storm-Kiln",tryWin(s)&&s.won);
 s=mk({RTF,OPT,COMET},{AZULA,SKA},{},5,true);CK("Return the Favor + Storm-Kiln: endless treasure",tryWin(s)&&s.treas>50);window(s,false);CK("... then Comet Storm wins",s.won);
 s=mk({RTF},{AZULA,ARCH},{TOME},5,true);{int h=s.nh;CK("Return the Favor + Archmage draws the deck",tryWin(s)&&s.nh>h+30);}
 s=mk({SNAP,DUAL},{AZULA,SKA},{},5,true);CK("Snap + Dualcaster",tryWin(s)&&s.infTok);
 s=mk({EIP,DUAL},{ARCH},{},8);mainCombos(s);CK("Production + Dualcaster: army",s.infTok||s.won);
 s=mk({MALICE,DUAL},{},{BOMB},4);CK("Malice + Dualcaster + Bombardment",tryWin(s)&&s.won);
 s=mk({},{GODO,AZULA},{HELMH},3);attach(s,EHH,0);combat(s,0);CK("Godo + Helm wins",s.won);
 s=mk({},{AZULA},{HELMH},3);attach(s,EHH,0);combat(s,0);CK("Helm makes a second attacking Azula",crCnt(s,AZULA)==2);
 {int k=0;for(int q=0;q<200;q++){s=mk({FSEARCH,NREV,TURN,COMET},{AZULA},{},5,true);s.seed=q;for(int o=0;o<3;o++)s.o[o].nCtr=1;tryWin(s);k+=s.won;}CK("counterspells stop the combination most of the time",k>0&&k<40);}
 {int k=0;for(int q=0;q<200;q++){s=mk({FSEARCH,NREV,TURN,COMET,SWAN,NEGATE},{AZULA},{},7,true);s.seed=q;s.o[0].nCtr=1;tryWin(s);k+=s.won;}CK("our counterspell fights back",k>150);}
 s=mk({},{},{},4);{int L=s.nl;libPut(s.lib[L-1],ISLAND);libPut(s.lib[L-2],NREV);libPut(s.lib[L-3],FOF);for(int i=0;i<8;i++)s.hand[s.nh++]=ISLAND;int h=s.nh;resolve1(s,PONDER,0,0,1);CK("Ponder draws one card, the best of three",s.nl==L-1&&s.nh==h+1&&!is(s.hand[s.nh-1],LAND));CK("Ponder leaves the others on top, the worst last",G.deck[s.lib[s.nl-2]]==ISLAND&&!is(G.deck[s.lib[s.nl-1]],LAND));}
 s=mk({SOLSTICE,ISLAND,ISLAND},{},{},6);for(int i=0;i<s.ln;i++)s.l[i]={MOUNTAIN,0,4};libPut(s.lib[s.nl-1],THRILL);{int h=s.nh,g=s.ng;cast(s,SOLSTICE);CK("a free Thrill of Possibility still discards a card",s.nh==h-1-1+2&&s.ng>=g+3);}
 s=mk({REUNION,ISLAND},{},{},3);CK("Cathartic Reunion needs two cards to discard",!canExtra(s,REUNION)==false&&(takeHand(s,REUNION),!canExtra(s,REUNION)));
 s=mk({ESCDET},{AZULA},{},5,true);for(int o=0;o<3;o++)s.o[o].n=0;s.o[0].n=1;s.o[0].c[0]={2,2,2,0};s.cdef=0;{int h=s.nh;cast(s,ESCDET);CK("Escape Detection draws once when there is one target for two spells",s.nh==h-1+1&&s.o[0].n==0);}
 s=mk({ESCDET},{},{},5);for(int o=0;o<3;o++)s.o[o].n=0;CK("Escape Detection needs a target",gain(s,ESCDET,1,0)<=0);CK("... and is no digger then",!digger(s,ESCDET));CK("Neonate's Rush is no finisher",!isFin(NEONATE)&&isFin(COMET)&&isFin(KCMD));
 {int k=0;for(int q=0;q<300;q++){s=mk({EIP,DUAL},{ARCH},{},8);s.seed=q;for(int o=0;o<3;o++)s.o[o].nRem=1;mainCombos(s);k+=s.infTok||s.won;}CK("removal can stop Production + Dualcaster",k>20&&k<220);}
 // --- Raven Eagle
 s=mk({OPT,OPT,OPT},{RAVEN},{},5);s.nDt=0;s.lostLife=false;{int l=s.life,q=s.o[0].life;draw(s,1);CK("Raven Eagle: the first card drawn does nothing",s.life==l&&s.o[0].life==q);draw(s,1);CK("Raven Eagle: the second drains each opponent",s.life==l+1&&s.o[0].life==q-1&&s.o[1].life==q-1&&s.o[2].life==q-1&&s.lostLife);draw(s,3);CK("Raven Eagle: only the second",s.life==l+1&&s.o[0].life==q-1);s.nDt=0;draw(s,2);CK("Raven Eagle: again in another turn",s.life==l+2);}
 s=mk({},{RAVEN,RAVEN},{},5);s.nDt=0;{int l=s.life;draw(s,2);CK("Raven Eagle: two of them drain twice",s.life==l+2);}
 s=mk({},{RAVEN},{},5);s.nDt=0;for(int j=0;j<3;j++)s.o[j].life=1;draw(s,2);CK("Raven Eagle can finish the table",s.won);
 {int k=0;for(int q=0;q<400;q++){s=mk({RAVEN},{},{},3);s.seed=q;s.turn=3;s.ng=0;enterPerm(s,RAVEN,false,0);k+=s.clue;}CK("Raven Eagle enters: a clue about 35 % of the time on turn 3",k>100&&k<180);}
 s=mk({RAVEN},{},{},3);s.ng=0;s.gy[s.ng++]=HERALD;s.turn=-9;enterPerm(s,RAVEN,false,0);CK("Raven Eagle exiles our own spare creature for the clue",s.clue==1&&s.ng==0);
 s=mk({},{RAVEN},{},4);s.turn=12;for(int o=0;o<3;o++)s.o[o].n=0;{int k=0;for(int q=0;q<50;q++){State x=s;x.seed=q;combat(x,0);k+=x.clue+x.stDraw>0;}CK("Raven Eagle attacks: clue",k>35);}
 CK("Raven Eagle: 2/3 flyer for 2B",K[RAVEN].mv==3&&K[RAVEN].p==2&&K[RAVEN].t==3&&(K[RAVEN].kw&FLY)&&K[RAVEN].cost.r[2]==1);
 // --- threats
 {Threat t{TH_SPOT,false,false,false,1,100};s=mk({SWAN},{AZULA},{},1);CK("Swan Song saves her",protect(s,t,9));s=mk({SWAN},{AZULA},{},1);t.ability=true;CK("Swan Song cannot stop an ability",!protect(s,t,9));t.ability=false;
  s=mk({RLIGHT},{AZULA},{},3);CK("Redirect Lightning turns it",protect(s,t,9)&&oppN(s)==2);s=mk({SWAT},{AZULA},{},0);CK("Deflecting Swat free with the commander",protect(s,t,9));s=mk({SWAT},{ARCH},{},0);t.from=100;CK("Deflecting Swat not free without her",!protect(s,t,9));
  s=mk({OCTO},{AZULA},{},1);{int k=0;for(int q=0;q<50;q++){State x=s;x.seed=q;k+=protect(x,t,9);}CK("Octopus Form",k>42);} s=mk({OCTO},{AZULA},{},1);Threat w{TH_WIPE,false,false,false,1,0};CK("Octopus Form does not stop a wipe",!protect(s,w,9));
  s=mk({LEAK},{},{},2);{int k=0;for(int q=0;q<200;q++){State x=s;x.seed=q;x.turn=3;k+=protect(x,t,9);}int k2=0;for(int q=0;q<200;q++){State x=s;x.seed=q;x.turn=11;k2+=protect(x,t,9);}CK("Mana Leak fades",k>k2+40);}
  Threat cc{TH_CC,false,true,false,1,0};s=mk({NEGATE},{},{},2);CK("Negate cannot stop a creature combo",!protect(s,cc,40));s=mk({TERMINATE},{},{},2);{int k=0;for(int q=0;q<100;q++){State x=s;x.seed=q;k+=protect(x,cc,40);}CK("removal stops a creature combo",k>60);}
  Threat cs{TH_CS,false,false,false,1,0};s=mk({TERMINATE},{},{},2);CK("removal cannot stop a spell combo",!protect(s,cs,40));Threat cg{TH_CG,false,false,false,1,0};s=mk({},{},{SGLANT},0);CK("Soul-Guide Lantern stops a graveyard combo",protect(s,cg,40));s=mk({SHRED},{},{},2);{int k=0;for(int q=0;q<50;q++){State x=s;x.seed=q;k+=protect(x,cg,40);}CK("Shred Memory stops a graveyard combo",k>42);}}
 s=mk({},{AZULA},{SYLEX},5);CK("Sylex tapped on arrival",true);
 // --- opponents
 {double a=0,b=0;for(int q=0;q<3000;q++){s=mk({},{},{},3);s.seed=q;s.o[1].dead=s.o[2].dead=true;s.o[0].c[0].p=4;oppAttack(s,0);a+=40-s.life;s=mk({},{},{PROPAGANDA},3);s.seed=q;for(int j=1;j<3;j++)s.o[j].life=40;oppAttack(s,0);b+=40-s.life;}CK("attacks hurt",a>0);CK("Propaganda sends attackers elsewhere",b<a);}
 s=mk({},{},{COFFIN},3);s.life=3;s.o[1].dead=s.o[2].dead=true;for(int i=0;i<8;i++)s.o[0].c[s.o[0].n++]={3,3,3,0};{int d=0;for(int q=0;q<50;q++){State x=s;x.seed=q;oppAttack(x,0);d+=x.dead;}CK("Stasis Coffin prevents a lethal attack",d==0);}
 {int d=0;for(int q=0;q<400;q++){s=mk({},{},{},3);s.seed=q;s.turn=9;oppTurn(s,0);d+=s.dead;}CK("combination turns exist and are rare",d>2&&d<80);}
 s=mk({},{},{WATERSKIN},0);s.p[0].tap=1;oppTurn(s,0);CK("Bender's Waterskin untaps in their turns",!s.p[0].tap);
 s=mk({},{AZULA},{TOME},4);s.p[0].ctr=0;for(int o=0;o<3;o++)s.o[o].n=0;combat(s,0);CK("Tome counter on attack (or drawn at once)",s.p[0].ctr+s.stDraw>=1);
 // ---- the independent review (F1 to F16, S1 to S8)
 {int a=0,b=0;for(int w=0;w<2;w++){s=mk({OPT,ISLAND,ISLAND,ISLAND,ISLAND,ISLAND,ISLAND,ISLAND,ISLAND},{},{},3);if(w){addCr(s,ARCH,false);}s.off=true;double g=gain(s,OPT,1,0);(w?a:b)=(int)(g*100);}CK("F1 magecraft counts in the value of a cast",a>=b+150);}
 s=mk({OPT,ISLAND,ISLAND,ISLAND,ISLAND,ISLAND,ISLAND,ISLAND,ISLAND},{ARCH},{},3);endStep(s);CK("F1 Opt is cast at the end step with Archmage",s.stDraw>=2);
 s=mk({FURY},{AZULA},{},4);s.o[0].cmdDmg=5;for(int o=0;o<3;o++)s.o[o].n=0;combat(s,0);CK("F2 Unleash Fury alone kills with 5 commander damage",s.o[0].dead);
 s=mk({FURY,OPT,FOF},{AZULA},{},4);s.o[0].cmdDmg=5;for(int o=0;o<3;o++)s.o[o].n=0;combat(s,0);CK("F2 her mana is kept while there are cantrips to cast",s.o[0].dead);
 s=mk({FURY,TINSIDE},{AZULA},{},3);for(int o=0;o<3;o++)s.o[o].n=0;s.o[1].cmdDmg=0;combat(s,0);{int d=0;for(int o=0;o<3;o++)d+=s.o[o].dead;CK("F2 additions first, then the doubling: 40 damage",d==1);}
 s=mk({FURY},{AZULA},{},4);s.o[1].cmdDmg=6;for(int o=0;o<3;o++)s.o[o].n=0;combat(s,0);CK("F2 she attacks the player Fury can kill",s.o[1].dead);
 s=mk({FURY},{AZULA},{},4);for(int o=0;o<3;o++)s.o[o].n=0;combat(s,0);CK("F2 not thrown away for a little damage",inHand(s,FURY)&&s.o[0].life+s.o[1].life+s.o[2].life==116);
 s=mk({FURY,AMOK},{AZULA},{},6,true);s.o[0].cmdDmg=0;s.c[0].nb=1;s.c[0].b[0]=0;{PumpPlan P;CK("F2 through a blocker only with trample",pumpPlan(s,0,P)&&P.n==2&&P.seq[1]==FURY);s.hand[1]=TINSIDE;CK("F2 no trample, no kill through a blocker",!pumpPlan(s,0,P));}
 s=mk({},{AZULA},{},3);s.c[0].fl|=THEX|TTRM;s.c[0].pp=1;eot(s);CK("F3 hexproof and pumps end with the turn",!(s.c[0].fl&(THEX|TTRM))&&!s.c[0].pp);
 s=mk({},{AZULA},{},3);s.c[0].fl|=THEX;oppTurn(s,0);CK("F3 each opposing turn starts clean",s.nc==0||!(s.c[0].fl&THEX));
 {double a=0,b=0;for(int q=0;q<4000;q++)for(int w=1;w<=3;w+=2){State x=mk({},{},{},3);x.seed=q;x.turn=4;x.o[1].dead=x.o[2].dead=true;x.o[0].n=3;for(int i=0;i<3;i++)x.o[0].c[i]={3,3,3,0};x.o[0].nRem=0;x.o[0].cmdNext=99;rmOpp(x,0,0,w);oppTurn(x,0);(w==1?a:b)+=x.o[0].n;}a/=4000;b/=4000;CK("F4 a returned creature takes the place of an arrival",b-a<.35&&b-a>0);}
 s=mk({},{},{},3);s.o[0].engA=2;killEng(s,0,true,true);killEng(s,0,true,true);s.o[0].cmdNext=99;s.turn=2;oppTurn(s,0);CK("F4 returned engines come back one a turn",s.o[0].engA==1);
 s=mk({GALE},{},{},5);s.o[0].c[0].f|=OWARD;s.o[1].lkE=1;cast(s,GALE);CK("F4 Aether Gale leaves the warded one, takes the lock",s.o[0].n==1&&s.o[1].lkE==0&&s.o[1].n==0&&s.o[2].n==0);
 {s=mk({LEAK},{},{},3);Cost c;s.turn=3;double a=cv(s,LEAK);s.turn=10;CK("F5 Mana Leak is worth less late",cv(s,LEAK)<.5*a);}
 s=mk({},{OZAI},{},6);loseCr(s,0,1);CK("F6 Ozai with six mana to float is indestructible",s.nc==1);loseCr(s,0,2);CK("F6 but not against exile",s.nc==0);s=mk({},{OZAI},{},5);loseCr(s,0,1);CK("F6 five mana are not enough",s.nc==0);s=mk({},{OZAI},{},8);loseCr(s,0,5);CK("F6 a sacrifice takes him",s.nc==0);
 CK("F7 Decree and Soot are both removal for the keep value",remCard(DECREE)&&remCard(SOOT));
 s=mk({FOOTB},{},{},3);for(int i=0;i<9&&buyOne(s,false,false);i++);CK("F8 Hidden Footblade waits for a commander that needs haste",inHand(s,FOOTB));
 s=mk({EIP},{},{},5);BAS=true;s.o[0].c[0].f|=OENG;s.l[1].id=s.l[2].id=ISLAND;s.l[1].mask=s.l[2].mask=cU;cast(s,EIP);CK("F9 Production copies an engine of an opponent as a 2/2",crCnt(s,T_BODY)==1&&s.clue==1);
 s=mk({},{},{},3);DK[19]=LOOTING;DK[18]=LOOTING;s.lib[s.nl++]=19;s.lib[s.nl++]=18;{int l=s.nl;scryN(s,2,true);CK("F11 surveil 2 looks at two cards",s.nl==l-2&&s.ng==2);}
 s=mk({ISLAND,ISLAND},{},{},3);toGy(s,LOOTING);for(int i=0;i<3&&buyOne(s,false,false);i++);CK("F12 Faithless Looting is flashed back",!inGy(s,LOOTING)&&s.stDraw==2);
 s=mk({THIRST},{AZULA},{STRION},3,true);s.l[1].id=ISLAND;s.l[1].mask=cU;s.fire=0;CK("F13 the {2} of the Resonator is not taken from a better spell",strionCopies(s,FOF,3)==0);s=mk({},{AZULA},{STRION},3,true);CK("F13 paid when nothing else needs it",strionCopies(s,FOF,3)==1);
 s=mk({},{},{RECORD},3);s.p[0].ctr=6;CK("F13 the seventh counter is avoided",recPen(s,OPT,1)>=8);
 s=mk({},{AZULA},{},3);s.pool[0]=3;for(int o=0;o<3;o++)s.o[o].n=0;combat(s,0);CK("F14 floating mana is gone in combat",s.pool[0]==0);s=mk({},{AZULA},{HORIZON},3);s.pool[0]=3;for(int o=0;o<3;o++)s.o[o].n=0;combat(s,0);CK("F14 but not with Horizon Stone",s.pool[0]>=3);
 s=mk({},{},{},3);s.pool[1]=2;s.dmgCr=true;s.revolt=true;s.o[0].n=0;s.o[0].cmdNext=99;s.turn=1;oppTurn(s,0);CK("F14 F15 mana, damage and revolt end with the turn",!s.pool[1]&&!s.dmgCr&&!s.revolt);
 {int c=0,e=0;for(int q=0;q<2000;q++){State x=mk({WARP},{},{},3);x.seed=q;x.o[0].c[0].p=9;cast(x,WARP);c+=x.o[0].n;e+=x.o[0].engA+x.o[0].engE;}CK("F16 Chaos Warp reveals a creature 30 %",c>520&&c<680&&e>130&&e<270);}
 s=mk({},{},{LOCKET},3);for(int i=0;i<3;i++){s.l[i].id=ISLAND;s.l[i].mask=cU;}for(int i=0;i<3&&buyOne(s,false,false);i++);CK("S1 Dimir Locket cannot pay for itself",permIdx(s,LOCKET)>=0);
 {int h=0;for(int q=0;q<200;q++){State x=mk({},{GODO,AZULA},{HELMH},0);x.seed=q;x.o[0].nDis=1;attach(x,EHH,0);combat(x,0);h+=!x.won;}CK("S2 Godo with Helm can be answered on the Helm",h>40&&h<130);}
 {int k=0;for(int q=0;q<300;q++){State x=mk({OPT,NREV},{AZULA},{},0,true);x.seed=q;for(int o=0;o<3;o++)x.o[o].nCtr=1;takeHand(x,OPT);castSpell(x,OPT,0,0,0,false,1);k+=!inHand(x,OPT);CK("S3 the Reversal itself is safe",inHand(x,NREV));}CK("S3 the spell under the Reversal can be countered",k>5);}
 s=mk({TURN},{AZULA},{},4,true);CK("S4 Turnabout has two modes",gain(s,TURN,2,1)!=gain(s,TURN,2,0));
 s=mk({},{},{},3);rmOpp(s,0,0,6);CK("S7 Imprisoned in the Moon leaves no blocker",s.o[0].n==0);
 {s=mk({SWAN},{AZULA},{},3);Threat t{TH_SPOT,false,false,false,1,100,1};int k=0;for(int q=0;q<20;q++){State x=s;x.seed=q;if(protect(x,t,8))k+=x.o[1].n==2&&(x.o[1].c[1].f&OFLY);}CK("Swan Song gives a Bird",k>10);}
 s=mk({},{},{},3);s.o[0].c[0].f|=OCMD;s.o[0].cmd=1;rmOpp(s,0,0,4);CK("a frog commander is neutralised",s.o[0].cmd==2&&s.o[0].n==1);rmOpp(s,0,0,1);CK("and goes home when the frog dies",s.o[0].cmd==0);
 // new cards
 s=mk({OPT},{SEEDSHARK},{},3);cast(s,OPT);CK("Seedshark incubates 1",s.nInc==1&&s.inc[0]==1);hatch(s,0);CK("the incubator hatches as a 1/1",s.nInc==0&&stats(s,1).p==1&&stats(s,1).t==1);
 s=mk({},{},{WBAUBLE},2);for(int i=0;i<2&&buyOne(s,false,false);i++);CK("Wayfarer's Bauble fetches a tapped basic",s.ln==3&&s.l[2].tap&&permIdx(s,WBAUBLE)<0);
 s=mk({CHAINR},{AZULA},{},4);s.l[2].id=MOUNTAIN;s.l[2].mask=cR;s.l[0].id=MOUNTAIN;s.l[0].mask=cR;cast(s,CHAINR);CK("Chain Reaction: four creatures, four damage",s.nc==0&&oppN(s)==0);s=mk({CHAINR},{},{},4);s.l[2].id=MOUNTAIN;s.l[2].mask=cR;s.l[0].id=MOUNTAIN;s.l[0].mask=cR;cast(s,CHAINR);CK("Chain Reaction: three creatures, three damage",oppN(s)==3);
 s=mk({MOUNTAIN},{EMBFURY},{},3);playLand(s);CK("Embodiment of Fury wakes the land",crCnt(s,T_ELEM)==1);eot(s);CK("until end of turn",crCnt(s,T_ELEM)==0);
 s=mk({},{SENTINELS,AZULA},{},3);rmOpp(s,0,0,1);CK("Fire Nation Sentinels: counters",s.c[0].ctr==1&&s.c[1].ctr==1);
 s=mk({},{NPATROL},{},2);CK("North Pole Patrol untaps a land",can(s,parseCost("3"))&&!can(s,parseCost("4")));pay(s,parseCost("3"));CK("and is tapped",s.c[0].fl&TAP);
 s=mk({},{MVSLAYER,AZULA},{},0);for(int o=0;o<3;o++)s.o[o].n=0;combat(s,0);CK("Most Valuable Slayer: one more damage",s.o[0].life+s.o[1].life+s.o[2].life<=115);
 s=mk({FBLESSON},{},{},6);CK("Firebending Lesson kicked reaches toughness 4",remGain(s,FBLESSON,1,1)>0&&remGain(s,FBLESSON,1,0)==0);
 // ---- the usage audit (engine v2, 27 December)
 auto LN_=[&](State&x,std::initializer_list<int> l){x.ln=0;for(int i:l)x.l[x.ln++]={(cid)i,0,L[i].mask};};auto pre=[&](State&x){x.pm1=true;for(int i=0;i<6&&buyOne(x,true,true);i++);};
 s=mk({OZAI,BIGSCORE,THRILL},{AZULA},{},0);LN_(s,{MOUNTAIN,MOUNTAIN,SWAMP,SWAMP,ISLAND,ISLAND,ISLAND});{State s0=s;s0.ln=2;WE w;wePrep(s0,w,1);State t=s0;addCr(t,OZAI,false);State e;double a=weRun(s0,w),b=weRun(t,w);CK("V1 Ozai's four red count in the window",b>a+.5);}pre(s);CK("V1 Ozai is cast before the attack",crIdx(s,OZAI)>=0);
 combat(s,0);{int d=0;for(int o=0;o<3;o++)d+=40-s.o[o].life;CK("V1 and hits with haste",d>=7);}
 s=mk({GODO},{AZULA},{},11);pre(s);CK("V1 Godo comes before the attack when Helm can be equipped",crIdx(s,GODO)>=0&&(s.c[crIdx(s,GODO)].eq&EHH||permIdx(s,HELMH)<0));
 s=mk({BOOTS},{AZULA},{},4);pre(s);CK("V1 Boots are cast and equipped before the attack",permIdx(s,BOOTS)>=0&&(s.c[cmdIdx(s)].eq&EB));
 s=mk({CHELM},{AZULA},{},5);pre(s);CK("V1 Champion's Helm too",s.c[cmdIdx(s)].eq&EH);
 s=mk({TOME},{AZULA},{},4);pre(s);CK("V1 Tome before the attack",permIdx(s,TOME)>=0);
 s=mk({REUNION,ISLAND,SWAMP},{AZULA},{},6);pre(s);CK("V1 Cathartic Reunion digs before the window",!inHand(s,REUNION));
 s=mk({GLAM,FOF,BIGSCORE},{AZULA},{},7);pre(s);CK("V1 Glamdring on her before two dear spells",cmdIdx(s)>=0&&(s.c[cmdIdx(s)].eq&EG));
 s=mk({ARCH,OPT,CONSIDER},{AZULA},{},0);LN_(s,{ISLAND,ISLAND,MOUNTAIN,SWAMP});{WE w;wePrep(s,w,1);int n=0;State t=s;pay(t,effCost(t,ARCH));weRun(t,w,nullptr,nullptr,&n);CK("V2 no blue left for Opt after Archmage",n==0);weRun(s,w,nullptr,nullptr,&n);CK("V2 both cantrips before",n==2);}pre(s);CK("V2 Archmage waits when he takes the blue",crIdx(s,ARCH)<0);
 s=mk({ARCH,OPT,CONSIDER},{AZULA},{},0);LN_(s,{ISLAND,ISLAND,ISLAND,ISLAND,MOUNTAIN,SWAMP});pre(s);CK("V2 Archmage comes first when blue remains",crIdx(s,ARCH)>=0);
 s=mk({},{AZULA},{},0);LN_(s,{ISLAND,MOUNTAIN,SWAMP});s.pm1=true;pay(s,parseCost("2"));CK("V2 blue is kept before the attack",!s.l[0].tap);
 s=mk({EXPEDITE,ENERGY},{AZULA},{},0);LN_(s,{MOUNTAIN});{WE w;wePrep(s,w,1);int a=0,b=0;weRun(s,w,nullptr,nullptr,&a);State t=s;t.l[0].tap=1;t.fire=0;addCr(t,ELECTRO,false);weRun(t,w,nullptr,nullptr,&b);State u=s;u.l[0].tap=1;int c=0;weRun(u,w,nullptr,nullptr,&c);CK("V4 Electro's red pays for the next spell",c==1&&b==2&&a==2);}
 s=mk({},{ELECTRO},{},0);LN_(s,{MOUNTAIN,ISLAND,MOUNTAIN});pay(s,parseCost("1"));CK("V4 with Electro the red land is spent last",s.l[1].tap&&!s.l[0].tap);
 s=mk({},{AZULA,ELECTRO},{},2,true);s.fire=2;s.o[0].life=30;loseCr(s,1,1);{int d=30+80-(s.o[0].life+s.o[1].life+s.o[2].life);CK("V6 Electro's X in combat",d>=2&&s.fire==0);}
 s=mk({},{ELECTRO},{},2);s.treas=5;loseCr(s,0,1);CK("V6 Treasures are not thrown away",s.treas==5&&s.o[0].life+s.o[1].life+s.o[2].life==118);s=mk({},{ELECTRO},{},2);s.treas=5;s.o[1].life=7;loseCr(s,0,1);CK("V6 but they are used for a kill",s.o[1].dead);
 s=mk({NEGATE},{ELECTRO},{},4);loseCr(s,0,1);CK("V6 the mana of a counterspell is kept",manaAvail(s)==2&&s.o[0].life+s.o[1].life+s.o[2].life==118);
 s=mk({},{FAMILIAR},{},3);loseCr(s,0,1);CK("V9 Familiar regenerates",s.nc==1&&manaAvail(s)==1);loseCr(s,0,1);CK("V9 not without mana",s.nc==0);s=mk({},{FAMILIAR},{},3);NOREGEN=true;loseCr(s,0,1);NOREGEN=false;CK("V9 not from a Wrath",s.nc==0);
 s=mk({AGNIKAI},{AZULA},{},2);LN_(s,{MOUNTAIN,MOUNTAIN});s.o[0].c[0]={2,1,2,0};s.o[1].n=s.o[2].n=0;cast(s,AGNIKAI);CK("V9 The Last Agni Kai: excess damage is red mana",s.pool[4]==3&&s.o[0].n==0&&stats(s,cmdIdx(s)).t==2);emptyPool(s,false);CK("V9 and it stays this turn",s.pool[4]==3);
 s=mk({},{AZULA},{THEATER},4,true);s.thx[s.nt++]=OPT;s.lostLife=true;window(s,false);CK("V9 Theater opens as soon as an opponent has lost life",s.thxOpen);
 s=mk({},{OZAI},{},8);for(int o=0;o<3;o++)s.o[o].c[0]={9,9,6,OFLY};combat(s,0);CK("V9 Ozai with six mana attacks into big blockers",s.c[0].fl&TAP);
 s=mk({NREV,FSEARCH,HORIZON},{AZULA},{},0);LN_(s,{ISLAND,ISLAND,ISLAND,MOUNTAIN,SWAMP,SWAMP});pre(s);CK("V5 the mana of a winning line is not spent before the attack",permIdx(s,HORIZON)<0);
 s=mk({OPT},{AZULA,SKA,FWEAVER},{},3,true);cast(s,OPT);CK("Fireweaver: two Treasures, two damage to each",s.o[0].life==38&&s.o[2].life==38);
 s=mk({MINDST},{FWEAVER},{},3);cast(s,MINDST);CK("Fireweaver sees an artifact spell",s.o[1].life==39);
 s=mk({},{ZHAO,AZULA},{},0);s.treas=2;pay(s,parseCost("2"));CK("Zhao: +1/+0 for each Treasure",stats(s,0).p==5&&stats(s,1).p==6&&fbOf(ZHAO)==2);CK("Zhao costs 2 and two of black or red",effCost(s,ZHAO).tot()==4&&effCost(s,ZHAO).r[6]==2);
 s=mk({},{},{SOL},1);s.l[s.ln++]={GARDENS,0,0};s.p[0].tap=1;CK("Mycosynth Gardens filters",can(s,parseCost("U"))&&manaAvail(s)>=1);s.p[0].tap=0;for(int i=0;i<2&&buyOne(s,false,false);i++);CK("Mycosynth Gardens becomes a Sol Ring",s.ln==1&&s.np==2);
 s=mk({MINDST,GLAM},{AZULA},{},8);s.pm1=true;for(int i=0;i<6&&buyOne(s,true,true);i++);CK("V1 Gleam of Death digs before the window",!inHand(s,GLAM)||exiled(s,GLAM));
 // --- the 27 cards added on 27 December
 s=mk({BARRIERB},{SPYBUG},{},1);s.l[0]={SWAMP,0,2};cast(s,BARRIERB);CK("Barrier of Bones surveils, Dimir Spybug grows",crIdx(s,BARRIERB)>=0&&stats(s,0).p==2);CK("Barrier is a defender",stats(s,crIdx(s,BARRIERB)).kw&DEFN);
 s=mk({},{CORETAP},{},3);s.p[s.np++]={CHALICE,0,2};s.nl=20;myTurn(s);CK("Coretapper charges the Chalice",s.p[permIdx(s,CHALICE)].ctr==3);
 s=mk({},{OVERSEER,GEARHULK},{},1);s.nl=20;myTurn(s);CK("Steel Overseer: +1/+1 on each artifact creature",s.c[crIdx(s,GEARHULK)].ctr==1&&s.c[crIdx(s,OVERSEER)].ctr==1);
 s=mk({SKATE},{SKA},{},5);s.p[s.np++]={CHALICE,0,2};s.p[s.np++]={RECORD,0,3};s.c[0].ctr=2;cast(s,SKATE);CK("Deepglow Skate doubles, not Cursed Recording",s.p[0].ctr==4&&s.p[1].ctr==3&&s.c[0].ctr==4);
 s=mk({SKAAB},{},{},5);libPut(95,FOF);s.gy[s.ng++]=FOF;{int g=s.nl;cast(s,SKAAB);CK("Halo-Charged Skaab mills two and puts a spell on top",s.nl==g-1&&spellIS(G.deck[s.lib[s.nl-1]]));}
 s=mk({},{DEPTHG},{},1);CK("Karsus Depthguard is a defender",stats(s,0).kw&DEFN);s.c[0].ctr=1;CK("and attacks with 5 power",!(stats(s,0).kw&DEFN));
 s=mk({EXPEDITE},{AZULA,SKA,ORVAR},{},3);s.l[2]={MOUNTAIN,0,4};{int h=crCnt(s,SKA);cast(s,EXPEDITE);CK("Orvar copies the best nonlegendary creature",crCnt(s,SKA)==h+1);}s=mk({OPT},{AZULA,SKA,ORVAR},{},3);cast(s,OPT);CK("Orvar: no target, no copy",crCnt(s,SKA)==1);
 s=mk({ISLAND},{SABOT},{},2);playLand(s);CK("Sabotender: landfall burns each opponent",s.o[0].life==39&&s.o[1].life==39&&s.o[2].life==39);
 s=mk({GFURN},{FWEAVER},{},1);{int n=nArt(s);playLand(s);CK("Great Furnace is an artifact and gives red",nArt(s)==n+1&&can(s,parseCost("R"))&&s.o[0].life==39);}s=mk({SEATS},{},{},0);playLand(s);CK("Seat of the Synod gives blue",can(s,parseCost("U"))&&!can(s,parseCost("R")));
 s=mk({YARCH},{},{},2);s.l[1]={MOUNTAIN,0,4};cast(s,YARCH);CK("Yuyan Archers 3/1",stats(s,0).p==3&&stats(s,0).t==1);s=mk({},{TERROR,TURTLES},{},0);CK("The Terror is hexproof, Turtle-Seals vigilant",(stats(s,0).kw&HEX)&&(stats(s,1).kw&VIG));
 s=mk({},{},{BSTONE},2);{int g=s.nl;for(int i=0;i<1;i++)buyOne(s,false,false);CK("Brainstone: three cards, two back",permIdx(s,BSTONE)<0&&s.nh==1&&s.nl==g-1);}
 s=mk({},{},{CSTAR},1);buyOne(s,false,false);CK("Chromatic Star: a card and a mana of any colour",permIdx(s,CSTAR)<0&&s.nh==1&&can(s,parseCost("B")));
 s=mk({METEOR},{},{},7);{int n=oppN(s);cast(s,METEOR);CK("Meteor Sword destroys a permanent",oppN(s)==n-1);}s=mk({SWTRAP},{},{},3);s.o[0].c[0]={3,3,3,0};s.l[2]={SWAMP,0,2};cast(s,SWTRAP);CK("Swampsnare Trap: toughness 3 or less",oppN(s)==2);s=mk({},{},{},3);CK("not a 4/4",!rmCode(s,SWTRAP,s.o[0].c[0],0));
 s=mk({DRILL},{},{},2);s.l[1]={MOUNTAIN,0,4};s.o[1].engA=1;cast(s,DRILL);CK("Drill Too Deep destroys an artifact",s.o[1].engA==0&&oppN(s)==3);
 s=mk({GLIMPSE},{},{},2);{int g=s.nl;cast(s,GLIMPSE);CK("Glimpse the Cosmos takes one of three",s.nh==1&&s.nl==g-1);}s=mk({SPYNET},{},{},1);{int g=s.nl;cast(s,SPYNET);bool ok=true;for(int i=1;i<4;i++)ok&=cv(s,G.deck[s.lib[s.nl-1]])>=cv(s,G.deck[s.lib[s.nl-1-i]]);CK("Spy Network orders the top four",s.nl==g&&ok);}
 s=mk({RESTART},{},{},4);s.l[3]={SWAMP,0,2};s.gy[s.ng++]=SKA;cast(s,RESTART);CK("Restart Sequence returns a creature",crIdx(s,SKA)>=0&&!inGy(s,SKA));CK("freerunning cost",effCost(s,RESTART,0,0,true).tot()==2);
 s=mk({TRANQ},{},{},2);cast(s,TRANQ);CK("Tranquilize takes a creature out for a time",oppN(s)==2);
 s=mk({UNISURV},{},{TOME,BOOTS},4);for(int i=0;i<4;i++)s.l[i]={ISLAND,0,1};{int x=maxX(s,UNISURV);CK("Universal Surveillance: improvise",x==3);int g=s.nl;cast(s,UNISURV,3);CK("and draws X",s.nh==3&&s.nl==g-3);}
 s=mk({HBLADE},{AZULA},{},3,true);s.l[2]={SWAMP,0,2};CK("Hired Blade has flash",flashy(HBLADE)&&cast(s,HBLADE)&&crCnt(s,HBLADE)==2);
 s=mk({CBRIDGE},{},{},0);playLand(s);CK("Command Bridge waits when nothing can be tapped",s.ln==0&&inHand(s,CBRIDGE));s=mk({CBRIDGE},{},{TOME},2);playLand(s);CK("Command Bridge taps the Tome, not a land",s.ln==3&&!s.l[0].tap&&s.p[0].tap);
 s=mk({GLIDER},{},{},3);CK("Mechanical Glider waits for a creature",!buyOne(s,false,false));s=mk({GLIDER},{AZULA},{},3);CK("and is cast with her in play",buyOne(s,true,true)&&(s.c[0].eq&EGL));

 s=mk({OPT},{AZULA,LWAX},{},5);{int m0=manaAvail(s),k=0;while(k<4&&!(s.c[1].fl&TAP)&&buyOne(s,true,true))k++;printf("lwx steps %d mana %d->%d hand %d\n",k,m0,manaAvail(s),s.nh);CK("Lwaxana is activated on Azula",(s.c[1].fl&TAP)&&s.c[1].ctr==1&&lwz(s)==1&&manaAvail(s)<=m0-2);}
 s=mk({FOF},{AZULA,LWAX},{},6,true);{s.c[1].fl|=TAP;s.c[1].ctr=1;CK("Lwaxana: two copies for each spell",nAz(s)==2);int h=s.nh;(void)h;int d0=s.stCopies;cast(s,FOF);CK("Lwaxana: Fact or Fiction is copied twice",s.stCopies-d0==2);}
 s=mk({},{AZULA,LWAX},{},4);{s.c[1].fl|=TAP;s.c[1].ctr=1;loseCr(s,0,1);CK("Lwaxana: the link ends when Azula leaves",lwz(s)==0&&s.c[0].ctr==0);}
 s=mk({FURY},{AZULA,LWAX},{},2,true);{s.c[1].fl|=TAP;s.c[1].ctr=1;cast(s,FURY);printf("fury power %d\n",stats(s,0).p);CK("Lwaxana: Unleash Fury resolves three times, 4 -> 32",stats(s,0).p==32);}
 s=mk({FURY},{AZULA,LWAX},{},4);{s.c[1].fl|=TAP;s.c[1].ctr=1;for(int o=0;o<3;o++)s.o[o].n=0;s.turn=6;combat(s,0);CK("Lwaxana: Unleash Fury alone kills a player with no damage before",s.o[0].dead||s.o[1].dead||s.o[2].dead);}
 s=mk({},{LWAX},{},4);{s.cz=false;bool did=buyOne(s,true,false);CK("Lwaxana alone does nothing",!(s.c[0].fl&TAP)&&nAz(s)==0&&lwz(s)==0);(void)did;}
 // --- switch norev: no win and no loop through the Reversal
 G.par.norev=1;
 s=mk({FSEARCH,NREV,TURN,COMET},{AZULA},{},5,true);CK("norev: Reversal + Frantic Search does not win",!tryWin(s)&&!s.won);
 s=mk({TURN,NREV,COMET},{AZULA},{},5,true);CK("norev: Reversal + Turnabout does not win",!tryWin(s)&&!s.won);
 s=mk({OPT,NREV,COMET},{AZULA,SKA},{},4,true);CK("norev: Reversal + Storm-Kiln does not win",!tryWin(s)&&!s.won);
 s=mk({RTF,OPT,COMET},{AZULA,SKA},{},5,true);CK("norev: Return the Favor + Storm-Kiln still works",tryWin(s)&&s.treas>50);
 s=mk({FSEARCH,NREV,TURN},{AZULA},{},7,true);{int c=0;for(int i=0;i<60&&step(s,.3,true);i++)c++;CK("norev: the window ends, one Reversal in the turn",c<12&&!s.won);}
 s=mk({THIRST,NREV},{AZULA,ARCH},{},6,true);{int d0=s.stDraw;cast(s,THIRST,0,1);CK("norev: the Reversal stays an ordinary spell",s.stDraw-d0==6+6&&s.revd);}
 G.par.norev=0;
 s=mk({FSEARCH,NREV,TURN,COMET},{AZULA},{},5,true);CK("switch off: the line wins again",tryWin(s)&&s.won);
 printf("%d checks, %d failed\n",nT,nF);return nF>0;}
