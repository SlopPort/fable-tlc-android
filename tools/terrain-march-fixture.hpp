#pragma once
#include "../native/terrain-march.hpp"
#include "../native/terrain-normal.hpp"
#include "../native/terrain-height.hpp"
struct MarchGrid {
 unsigned width=128,height=128;
 float at(unsigned x,unsigned y)const{return float(double(x)*.125+double(y)*.0625+double(int((x*13+y*7)%11)-5)*.03125);}
};
struct MarchFixture {
 unsigned kind=0,seed=0,terrainReads=0,probes=0,normals=0;std::array<float,13> values{};std::array<uint32_t,612> observed{};MarchGrid grid;
 void begin(){++terrainReads;}
 bool probe(const slopport::TerrainMarchPoint& current,const slopport::TerrainMarchPoint& candidate){
  if(probes>=100)throw std::runtime_error("Unbounded terrain probes");unsigned at=probes*6;for(float x:current)observed[at++]=slopport::sphereBits(x);for(float x:candidate)observed[at++]=slopport::sphereBits(x);const unsigned n=probes++;
  switch(kind){case 0:return false;case 1:return true;case 2:return (n+seed)%7==0;case 3:return candidate[2]<values[12];case 4:return candidate[2]<slopport::terrainHeight(grid,candidate[0],candidate[1]);case 5:return ((unsigned(candidate[0])+unsigned(candidate[1])+seed)&1)!=0;case 6:return n>=seed%100;case 7:return (n+seed)%3!=0;default:throw std::runtime_error("Invalid terrain predicate");}
 }
 void recordNormal(const slopport::TerrainMarchPoint& point){if(normals>=4)throw std::runtime_error("Unbounded terrain normals");unsigned at=600+normals++*3;for(float x:point)observed[at++]=slopport::sphereBits(x);}
 slopport::TerrainMarchPoint normal(const slopport::TerrainMarchPoint& point){recordNormal(point);return slopport::terrainNormal(grid,point[0],point[1]);}
};
inline std::array<uint32_t,622> marchFixtureResult(MarchFixture& host){
 slopport::TerrainMarchPoint point={host.values[6],host.values[7],host.values[8]},normal={host.values[9],host.values[10],host.values[11]};bool result=slopport::terrainMarch({host.values[0],host.values[1],host.values[2]},{host.values[3],host.values[4],host.values[5]},point,normal,host);
 std::array<uint32_t,622> out{};for(unsigned i=0;i<3;++i){out[i]=slopport::sphereBits(point[i]);out[i+3]=slopport::sphereBits(normal[i]);}out[6]=result;out[7]=host.terrainReads;out[8]=host.probes;out[9]=host.normals;std::copy(host.observed.begin(),host.observed.end(),out.begin()+10);return out;
}
