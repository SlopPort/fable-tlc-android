// clipreach GRAPHICS.BIG MESH CLIP... : where the mesh's helper points (weapon_pos_*) are during a clip, horizontal distance from the origin. Step 336/337.
// g++ -std=c++20 -O2 -I native tools/host/clipreach.cpp -o build/clipreach.exe
#include "anim.hpp"
#include <cstdio>
#include <cstring>
using namespace slopport;
int main(int c,char** v){std::FILE* f=std::fopen(v[1],"rb");Input in(f);auto mesh=loadStaticMesh(in,std::string(v[2]));auto bl=bindLocals(mesh);
 std::printf("names: ");for(size_t i=0;i<mesh.nameBytes.size();++i)std::putchar(mesh.nameBytes[i]>=32&&mesh.nameBytes[i]<127?mesh.nameBytes[i]:' ');std::printf("\nhelpers %zu dummies %zu\n",mesh.helperBytes.size()/20,mesh.dummyBytes.size()/56);
 for(size_t h=0;h+20<=mesh.helperBytes.size();h+=20){uint32_t id;float p[3];int32_t b;std::memcpy(&id,&mesh.helperBytes[h],4);std::memcpy(p,&mesh.helperBytes[h+4],12);std::memcpy(&b,&mesh.helperBytes[h+16],4);std::printf("helper %08x at %.1f %.1f %.1f bone %d\n",id,p[0],p[1],p[2],b);}
 for(size_t h=0;h+56<=mesh.dummyBytes.size();h+=56){uint32_t id;float m[12];int32_t b;std::memcpy(&id,&mesh.dummyBytes[h],4);std::memcpy(m,&mesh.dummyBytes[h+4],48);std::memcpy(&b,&mesh.dummyBytes[h+52],4);std::printf("dummy %08x at %.1f %.1f %.1f bone %d\n",id,m[9],m[10],m[11],b);}
 for(int k=3;k<c;++k){auto a=loadAnimation(in,v[k]);auto bi=bindAnimation(mesh,a);for(float t=0;t<a.duration;t+=0.05f){std::vector<Affine> s;skinMatrices(mesh,bl,&a,&bi,t,s);std::printf("%s %.2f",v[k],t);
   for(size_t h=0;h+20<=mesh.helperBytes.size();h+=20){float p[3];int32_t b;std::memcpy(p,&mesh.helperBytes[h+4],12);std::memcpy(&b,&mesh.helperBytes[h+16],4);Affine g{1,0,0,0,0,1,0,0,0,0,1,0};if(b>=0&&size_t(b)<s.size())g=s[b];float q[3];for(int r=0;r<3;++r)q[r]=g[r*4]*p[0]+g[r*4+1]*p[1]+g[r*4+2]*p[2]+g[r*4+3];std::printf(" | %.0f %.0f %.0f",q[0],q[1],q[2]);}
   std::printf("\n");}}}
