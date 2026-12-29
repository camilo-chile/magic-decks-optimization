#pragma once
#include <intrin.h>
#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <functional>
#include <initializer_list>
#include <iostream>
#include <map>
#include <mutex>
#include <numeric>
#include <set>
#include <sstream>
#include <string>
#include <thread>
#include <unordered_map>
#include <vector>
#include "table.h"
// Propaganda and Ghostly Prison: the pilot of the attacker sees a taxed player with more life, and only that share of the combat damage goes through.
// A deck that attacks with one creature pays the tax once, a wide one cannot pay it for everybody: the two numbers of TABLE_STATE (one piece, two pieces).
#define TABLE_STATE(A_,B_) static thread_local void*MAINP=nullptr; static thread_local int TAX[3]={0,0,0},CB[3]={0,0,0}; static const double TF1=A_,TF2=B_;
#define TAXIN int L0_[3],L1_[3];const bool on_=((void*)&s==MAINP);double F_[3];for(int j=0;j<3;j++){F_[j]=TAX[j]>1?TF2:TAX[j]?TF1:1;L0_[j]=s.o[j].life;if(on_&&!s.o[j].dead)s.o[j].life=(int)(L0_[j]/F_[j]);L1_[j]=s.o[j].life;}
#define TAXOUT if(on_)for(int j=0;j<3;j++){int d_=L1_[j]-s.o[j].life;d_=d_>0?(int)(d_*F_[j]+.5):d_;s.o[j].life=L0_[j]-d_;if(d_>0)CB[j]+=d_;}
