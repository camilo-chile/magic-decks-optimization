#pragma once
// The common table of the four deck simulators: what a seat shows to the others and what the others did to it.
#include <cstdint>
#include <string>
#include <vector>
struct Body{int p=0,t=0;bool fly=false,tok=false,cmd=false,eng=false,tap=false,sick=false;int uid=0;double val=0;int mv=0;}; // mv: real mana value (0 for tokens and animated lands)
struct View{int life=40;bool dead=false;std::vector<Body> b;int bodies=0;int arts=0,encs=0,ctr=0,rem=0,tax=0;};
// dead: the attacker's engine says that the player is out (commander damage, poison); life: what the attacker saw at the end
struct Hit{int dmg=0,cdmg=0,gain=0,life=0;bool dead=false,wipe=false;std::vector<int> kill;int arts=0,encs=0,ctr=0,rem=0;
 bool any()const{return dmg||gain||dead||!kill.empty()||arts||encs||ctr||rem;}};
struct Seat{virtual ~Seat(){}
 virtual void start(uint64_t seed,int seat)=0;             // opening hand; seat 0 to 3 in turn order
 virtual void view(View&v)=0;                              // what the others see
 virtual void sync(const View*v,int mon)=0;                // the three opponents in turn order, as they are now; mon: 0 I am the monarch, 1 to 3 a slot, -1 nobody
 virtual void turn(int t)=0;                               // my turn, played by the pilot of the deck
 virtual void other(int slot,int t,bool last)=0;           // my instants at the end of the turn of a slot; last: my turn is next
 virtual void hits(Hit*h)=0;                               // what changed in the opponents since sync
 virtual void suffer(const Hit&h,int slot,bool answer)=0;  // what a slot did to me, with my answers
 virtual void draw1()=0; virtual int monarch(){return -2;} // -2: the deck does not track it
 virtual bool won()=0; virtual bool dead()=0; virtual void trace(bool)=0;};
Seat*newEzio();Seat*newToph();Seat*newAzula();Seat*newKilo();
void initEzio(const std::string&root),initToph(const std::string&root),initAzula(const std::string&root),initKilo(const std::string&root);
extern double REMX; // sensitivity: how often the shadows answer in the middle of a turn
extern bool TAXES;
