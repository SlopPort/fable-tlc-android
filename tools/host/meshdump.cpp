// meshdump GRAPHICS.BIG MESH... : bounds and materials of static/kind-4 meshes, with the port's own decoder.
// g++ -std=c++20 -O2 -I native -Dmain=xx -c native/bigb.cpp ; link both
#include "mesh.hpp"
#include "anim.hpp"
#include <cstdio>
using namespace slopport;
int main(int c,char** v){for(int k=2;k<c;++k)try{std::FILE* f=std::fopen(v[1],"rb");Input in(f);auto m=loadStaticMesh(in,std::string(v[k]));printf("%s min %.1f %.1f %.1f max %.1f %.1f %.1f\n",v[k],m.minimum[0],m.minimum[1],m.minimum[2],m.maximum[0],m.maximum[1],m.maximum[2]);
 for(auto& a:m.materials)printf("  mat %s maps %u %u %u %u two %d transp %d alpha %d\n",a.name.c_str(),a.maps[0],a.maps[1],a.maps[2],a.maps[3],a.twoSided,a.transparent,a.alpha);
 for(auto& p:m.primitives){float lo[3]={1e9,1e9,1e9},hi[3]={-1e9,-1e9,-1e9};for(size_t i=0;i<p.positions.size();++i){lo[i%3]=std::min(lo[i%3],p.positions[i]);hi[i%3]=std::max(hi[i%3],p.positions[i]);}printf("  prim mat %u rep %u verts %zu  %.0f %.0f %.0f .. %.0f %.0f %.0f\n",p.material,p.repeat,p.positions.size()/3,lo[0],lo[1],lo[2],hi[0],hi[1],hi[2]);}
}catch(const std::exception& e){printf("%s: %s\n",v[k],e.what());}}
