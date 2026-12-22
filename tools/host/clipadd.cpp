// clipadd GRAPHICS.BIG : tests how the delta clips (MBANK kind 7) combine with ANIM_HERO_LONG_BOW_AIM_01
#include "anim.hpp"
#include <cstdio>
using namespace slopport;
int main(int c,char** v){std::FILE* f=std::fopen(v[1],"rb");Input in(f);auto mesh=loadStaticMesh(in,std::string("MESH_HERO"));auto bl=bindLocals(mesh);size_t n=mesh.bones.size();
 auto raw=[&](const Animation& a,const AnimBinding& b,float t,bool delta=false){ // local matrices: use a fake mesh with no parents
  StaticMesh m2=mesh;for(auto& x:m2.bones){x.parent=-1;x.ibm={1,0,0,0,0,1,0,0,0,0,1,0};}std::vector<Affine> id(n,Affine{1,0,0,0,0,1,0,0,0,0,1,0});std::vector<Affine> s;skinMatrices(m2,delta?id:bl,&a,&b,t,s);return s;};
 auto base=loadAnimation(in,"ANIM_HERO_LONG_BOW_AIM_01");auto bb=bindAnimation(mesh,base);
 for(const char* nm:{"ANIM_HERO_LONG_BOW_AIM_01","ANIM_HERO_LONG_BOW_LOAD_START","ANIM_HERO_LONG_BOW_LOAD_ANALOGUE","ANIM_HERO_LONG_BOW_FIRE_01","ANIM_HERO_COMBAT_IDLE_1_1","ANIM_HERO_IDLE"})std::printf("%s kind %u info %zu\n",nm,meshEntry(in,nm).kind,meshEntry(in,nm).info.size());
 for(int ord=0;ord<2;++ord)for(const char* nm:{"ANIM_HERO_LONG_BOW_LOAD_START","ANIM_HERO_LONG_BOW_LOAD_ANALOGUE","ANIM_HERO_LONG_BOW_FIRE_01"}){auto d=loadAnimation(in,nm);auto db=bindAnimation(mesh,d);
  for(float q:{0.f,.25f,.5f,.75f,.97f}){auto A=raw(base,bb,1.3f),D=raw(d,db,d.duration*q,true);std::vector<Affine> g(n);std::vector<char> done(n,0);
   std::function<void(size_t)> ev=[&](size_t i){if(done[i])return;Affine l=A[i];if(db.trackOf[i]>=0){Affine a=A[i],e=D[i];float p[3]={a[3]+e[3],a[7]+e[7],a[11]+e[11]};a[3]=a[7]=a[11]=e[3]=e[7]=e[11]=0;l=ord?affineMul(e,a):affineMul(a,e);l[3]=p[0];l[7]=p[1];l[11]=p[2];}
    int p=mesh.bones[i].parent;if(p>=0){ev(p);g[i]=affineMul(g[p],l);}else g[i]=l;done[i]=1;};for(size_t i=0;i<n;++i)ev(i);
   std::printf("ord%d %-34s %.2f",ord,nm,q);for(auto w:{"Bip01 Head","Bip01 L Hand","Bip01 R Hand","WEAPON_FOCUS_01","WEAPON_FOCUS_02"})for(size_t i=0;i<n;++i)if(mesh.bones[i].name==w)std::printf(" | %s %.0f %.0f %.0f",w,g[i][3],g[i][7],g[i][11]);std::puts("");}}
}
