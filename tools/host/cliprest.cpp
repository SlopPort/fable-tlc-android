#include "anim.hpp"
#include <cstdio>
#include <iostream>
using namespace slopport;
int main(int c,char** v){std::FILE* f=std::fopen(v[1],"rb");Input in(f);auto mesh=loadStaticMesh(in,std::string(v[2]));auto bl=bindLocals(mesh);std::map<std::string,size_t> id;for(size_t i=0;i<mesh.bones.size();++i)id.emplace(mesh.bones[i].name,i);
 std::map<std::string,std::array<double,4>> R;std::string n;while(std::getline(std::cin,n)){while(!n.empty()&&n.back()<33)n.pop_back();Animation a;try{a=loadAnimation(in,n);}catch(...){continue;}if(a.delta)continue;
  for(auto&t:a.tracks){auto it=id.find(t.bone);if(it==id.end())continue;auto&m=bl[it->second];double tr=(m[0]+m[5]+m[10]-1)/2,ang=std::acos(std::max(-1.0,std::min(1.0,tr)))*57.29578,d=std::sqrt(m[3]*m[3]+m[7]*m[7]+m[11]*m[11]);auto&x=R[t.bone];if(t.rot.empty()){x[0]++;x[1]=ang;}if(t.pos.empty()){x[2]++;x[3]=d;}}}
 for(auto&p:R)if(p.second[0]||p.second[2])std::printf("%-28s noRot %.0f rest angle %.2f deg | noPos %.0f rest offset %.3f cm\n",p.first.c_str(),p.second[0],p.second[1],p.second[2],p.second[3]);}
