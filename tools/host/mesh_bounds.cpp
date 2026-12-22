// Step 426: bounds of named meshes. mesh_bounds graphics.big NAME...
#include "../../native/mesh.hpp"
#include <cstdio>
int main(int n,char** a){FILE* f=fopen(a[1],"rb");for(int i=2;i<n;++i)try{slopport::Input in(f);auto m=slopport::loadStaticMesh(in,a[i]);size_t t=0;printf("%-50s %7.1f %7.1f %7.1f  %7.1f %7.1f %7.1f prims %zu\n",a[i],m.minimum[0],m.minimum[1],m.minimum[2],m.maximum[0],m.maximum[1],m.maximum[2],m.primitives.size());}catch(const std::exception& e){printf("%s: %s\n",a[i],e.what());}}
