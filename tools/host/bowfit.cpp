#include "anim.hpp"
#include <cstdio>
#include <cmath>
#include <cstring>
using namespace slopport;
int main(int c,char** v){std::FILE* f=std::fopen(v[1],"rb");Input in(f);auto h=loadStaticMesh(in,std::string("MESH_HERO")),b=loadStaticMesh(in,std::string("MESH_BOW_YEW_01"));auto hl=bindLocals(h),bl=bindLocals(b);
 Affine foc{1,0,0,0,0,1,0,0,0,0,1,0};for(size_t q=0;q+56<=b.dummyBytes.size();q+=56){uint32_t x;memcpy(&x,&b.dummyBytes[q],4);float R[9],P[3];memcpy(R,&b.dummyBytes[q+4],36);memcpy(P,&b.dummyBytes[q+40],12);printf("dummy %08x R %.2f %.2f %.2f | %.2f %.2f %.2f | %.2f %.2f %.2f P %.1f %.1f %.1f\n",x,R[0],R[1],R[2],R[3],R[4],R[5],R[6],R[7],R[8],P[0],P[1],P[2]);if(x==0xf0843d80)for(int r=0;r<3;++r){for(int k=0;k<3;++k)foc[r*4+k]=R[k*3+r];foc[r*4+3]=-(R[r]*P[0]+R[3+r]*P[1]+R[6+r]*P[2]);}}
 auto base=loadAnimation(in,"ANIM_HERO_LONG_BOW_AIM_01");auto hb=bindAnimation(h,base),bb=bindAnimation(b,base);
 auto id=[&](const StaticMesh&m,const char*n){for(size_t i=0;i<m.bones.size();++i)if(m.bones[i].name==n)return i;puts(n);exit(1);};
 for(float t:{0.f,1.3f,2.4f}){std::vector<Affine>s,w;skinMatrices(h,hl,&base,&hb,t,s);skinMatrices(b,bl,&base,&bb,t,w);auto G=[&](const StaticMesh&m,std::vector<Affine>&k,const char*n){size_t i=id(m,n);return affineMul(k[i],affineInverse(m.bones[i].ibm));};
  auto L=G(h,s,"WEAPON_FOCUS_02"),R=G(h,s,"Bip01 R Hand"),RF=G(h,s,"WEAPON_FOCUS_01");printf("t%.1f Rhand %.0f %.0f %.0f RF %.0f %.0f %.0f\n",t,R[3],R[7],R[11],RF[3],RF[7],RF[11]);
  auto nk=affineMul(affineInverse(G(b,w,"central_01")),G(b,w,"central_03"));auto g0=affineInverse(b.bones[id(b,"central_01")].ibm);
  Affine Y{-1,0,0,0,0,1,0,0,0,0,-1,0},Z{-1,0,0,0,0,-1,0,0,0,0,1,0},X{1,0,0,0,0,-1,0,0,0,0,-1,0},I{1,0,0,0,0,1,0,0,0,0,1,0};
  const char* nm[]={"I","X","Y","Z"};int q=0;for(auto&r:{I,X,Y,Z}){auto n=affineMul(affineMul(affineMul(L,r),foc),affineMul(g0,nk));printf("  focus-rot %s nock %.0f %.0f %.0f d %.0f\n",nm[q++],n[3],n[7],n[11],std::hypot(n[3]-R[3],n[7]-R[7],n[11]-R[11]));}
  {auto g=affineMul(affineMul(L,Z),foc);auto m=affineMul(g,affineInverse(b.bones[id(b,"top_hand")].ibm)),m2=affineMul(g,affineInverse(b.bones[id(b,"Bottom_hand")].ibm));printf("  Z: top z %.0f bottom z %.0f\n",m[11],m2[11]);} /* hero clip's own bow bone */ auto Bm=G(b,w,"Bow_bone_main"),N=G(b,w,"central_03");printf("  clip bow main %.0f %.0f %.0f nock %.0f %.0f %.0f\n",Bm[3],Bm[7],Bm[11],N[3],N[7],N[11]);
 }
 for(auto&t:base.tracks)if(t.bone.find("ow_bone")!=std::string::npos||t.bone.find("WEAPON")!=std::string::npos||t.bone.find("central")!=std::string::npos)printf("%s pos %zu rot %zu %s\n",t.bone.c_str(),t.pos.size(),t.rot.size(),t.pos.empty()?"":(std::to_string(t.pos[0][0])+" "+std::to_string(t.pos[0][1])+" "+std::to_string(t.pos[0][2])).c_str());}
