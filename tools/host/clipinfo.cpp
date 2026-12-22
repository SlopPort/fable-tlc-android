// clipinfo GRAPHICS.BIG HERO_MESH CLIP... : root-relative bone positions of hero clips (cm, mesh axes) at several times. Uses the port's own decoder.
// g++ -std=c++20 -O2 -I native tools/host/clipinfo.cpp -o build/clipinfo.exe
#include "anim.hpp"
#include <cstdio>
using namespace slopport;
int main(int c,char** v){try{std::FILE* f=std::fopen(v[1],"rb");if(!f)return 2;Input in(f);auto mesh=loadStaticMesh(in,std::string(v[2]));auto bl=bindLocals(mesh);
 const char* want[]={"Bip01 Pelvis","Bip01 Head","Bip01 Spine2","Bip01 L Hand","Bip01 R Hand","WEAPON_FOCUS_01","WEAPON_FOCUS_02"};
 auto dur=[&](const Animation& a){std::printf("%s %.3f s, own movement %.1f %.1f %.1f cm\n",a.name.c_str(),a.duration,a.movement[0],a.movement[1],a.movement[2]);};(void)dur;auto show=[&](const char* n,float t,const std::vector<Affine>& s){std::printf("%-34s t=%.2f",n,t);for(auto w:want)for(size_t i=0;i<mesh.bones.size();++i)if(mesh.bones[i].name==w){auto g=affineMul(s[i],affineInverse(mesh.bones[i].ibm));std::printf(" | %s %.0f %.0f %.0f",w,g[3],g[7],g[11]);}std::puts("");};
 for(int k=3;k<c;++k){try{auto a=loadAnimation(in,v[k]);dur(a);auto b=bindAnimation(mesh,a);if(k==3){std::string miss;for(auto& t:a.tracks){bool h=false;for(auto& m:mesh.bones)h|=m.name==t.bone;if(!h)miss+=t.bone+"; ";}std::printf("tracks without a mesh bone: %s\n",miss.c_str());}
  std::string no;for(size_t i=0;i<mesh.bones.size();++i)if(b.trackOf[i]<0)no+=mesh.bones[i].name+"; ";std::printf("bones without a track in %s: %s\n",v[k],no.c_str());
  for(float q:{0.f,0.5f,0.95f}){std::vector<Affine> s;skinMatrices(mesh,bl,&a,&b,a.duration*q,s);show(v[k],a.duration*q,s);}}catch(const std::exception& e){std::printf("%s: %s\n",v[k],e.what());}}
}catch(const std::exception& e){std::printf("error %s\n",e.what());return 1;}}
