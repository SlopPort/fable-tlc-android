#pragma once
#include "../native/terrain-boundary.hpp"
#include "../native/terrain-normal.hpp"
#include "terrain-march-fixture.hpp"
#include <vector>
struct BoundaryGrid {
 unsigned width=128,height=128;int ox=0,oy=0;std::vector<float> heights;std::vector<uint8_t> flags;
 float at(unsigned x,unsigned y)const{return heights.at(size_t(y)*(width+1)+x);}
 uint8_t flag(unsigned x,unsigned y)const{return flags.at(size_t(y)*(width+1)+x);}
};
inline BoundaryGrid ownBoundaryGrid(){BoundaryGrid grid;MarchGrid source;for(unsigned y=0;y<129;++y)for(unsigned x=0;x<129;++x){grid.heights.push_back(source.at(x,y));bool a=((x/4+y/3)%4)!=0,b=a||((x/7+y/5)%3!=0);grid.flags.push_back(uint8_t((a?2:0)|(b?8:0)));}return grid;}
struct BoundaryFixture {
 const BoundaryGrid* grid=nullptr;uint32_t selector=0,roots=0,reads=0,normals=0,hash=0;std::array<float,12> values{};
 void begin(){++roots;}
 bool flag(const slopport::TerrainMarchPoint& point,bool bit3){
  const int wx=int(point[0]),wy=int(point[1]),x=wx-grid->ox,y=wy-grid->oy;if(x<0||y<0||x>=int(grid->width)||y>=int(grid->height))throw std::runtime_error("Boundary fixture outside grid");
  const bool result=(grid->flag(unsigned(x),unsigned(y))&(bit3?8:2))!=0;++reads;hash=(hash*16777619u)^uint32_t(wx);hash=(hash*16777619u)^uint32_t(wy);hash=(hash*16777619u)^uint32_t((bit3?2:0)|(result?1:0));return result;
 }
 void recordNormal(){++normals;}
 slopport::TerrainMarchPoint normal(const slopport::TerrainMarchPoint& point){recordNormal();return slopport::terrainNormal(*grid,float(double(point[0])-grid->ox),float(double(point[1])-grid->oy));}
};
inline std::array<uint32_t,11> boundaryFixtureResult(BoundaryFixture& host){slopport::TerrainMarchPoint point={host.values[6],host.values[7],host.values[8]},normal={host.values[9],host.values[10],host.values[11]};bool result=slopport::terrainBoundary({host.values[0],host.values[1],host.values[2]},{host.values[3],host.values[4],host.values[5]},point,normal,host.selector,host);std::array<uint32_t,11> out{};for(unsigned i=0;i<3;++i){out[i]=slopport::sphereBits(point[i]);out[i+3]=slopport::sphereBits(normal[i]);}out[6]=result;out[7]=host.roots;out[8]=host.reads;out[9]=host.normals;out[10]=host.hash;return out;}
