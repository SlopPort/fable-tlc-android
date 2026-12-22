#include "anim.hpp"
#include <cstdio>
#include <iostream>
using namespace slopport;
int main(int c,char** v){std::FILE* f=std::fopen(v[1],"rb");Input in(f);std::string n;long clips=0,bad=0,tracks=0,nr=0,np=0,pairs=0,big=0;double worst=0;std::string wn;int nc=0;
 while(std::getline(std::cin,n)){while(!n.empty()&&n.back()<33)n.pop_back();Animation a;try{a=loadAnimation(in,n);}catch(...){++bad;continue;}++clips;if(!a.cyclic)++nc;if(a.delta)continue;
  for(auto&t:a.tracks){++tracks;if(t.rot.empty())++nr;if(t.pos.empty())++np;size_t m=t.rotPal.empty()?t.rot.size():t.rotPal.size();
   for(size_t i=0;i<m;++i){size_t j=(i+1)%m;if(j==0&&!a.cyclic)continue;auto q0=t.rot[t.rotPal.empty()?i:t.rotPal[i]],q1=t.rot[t.rotPal.empty()?j:t.rotPal[j]];double d=0;for(int k=0;k<4;++k)d+=q0[k]*q1[k];d=std::min(1.0,std::fabs(d));++pairs;if(1-d<=0.05)continue;++big;double th=std::acos(d);double w=0;for(double s=.05;s<1;s+=.05){double l=std::atan2(s*std::sin(th),1-s+s*std::cos(th));w=std::max(w,std::fabs(l-s*th)*2*57.29578);}if(w>worst){worst=w;wn=n+" "+t.bone;}}}}
 std::printf("clips %ld unreadable %ld noncyclic %d tracks %ld noRot %ld noPos %ld pairs %ld over0.05 %ld worst %.2f deg %s\n",clips,bad,nc,tracks,nr,np,pairs,big,worst,wn.c_str());}
