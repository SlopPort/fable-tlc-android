// maskdiff GRAPHICS.BIG MESH UPPER UNDER : step 337. What changes when an upper body layer (its AMSK mask) lies over UNDER instead of using its own legs:
// turn of Spine2 in mesh space and distance of the feet and the right hand.
#include "anim.hpp"
#include <cstdio>
using namespace slopport;
int main(int c,char** v){std::FILE* f=std::fopen(v[1],"rb");Input in(f);auto mesh=loadStaticMesh(in,std::string(v[2]));auto bl=bindLocals(mesh);auto a=loadAnimation(in,v[3]),u=loadAnimation(in,v[4]);auto ba=bindAnimation(mesh,a),bu=bindAnimation(mesh,u);
 for(float t:{0.f,a.duration*0.5f}){std::vector<Affine> x,y;skinMatrices(mesh,bl,&a,&ba,t,x);skinMatrices(mesh,bl,&u,&bu,0,y);auto G=[&](std::vector<Affine>& s,const char* n){for(size_t i=0;i<mesh.bones.size();++i)if(mesh.bones[i].name==n)return affineMul(s[i],affineInverse(mesh.bones[i].ibm));throw std::runtime_error(n);};
  auto p=affineMul(G(x,"Bip01 Spine1"),affineInverse(G(y,"Bip01 Spine1")));double tr=(p[0]+p[5]+p[10]-1)/2;std::printf("%s t %.2f over %s: upper body turned %.1f deg",v[3],t,v[4],57.2958*std::acos(std::max(-1.0,std::min(1.0,tr))));
  for(const char* n:{"Bip01 Spine1","Bip01 L Foot","Bip01 R Foot"}){auto g=G(x,n),h=G(y,n);std::printf(" | %s %.0f cm",n+6,std::sqrt(std::pow(g[3]-h[3],2)+std::pow(g[7]-h[7],2)+std::pow(g[11]-h[11],2)));}std::printf("\n");}}
