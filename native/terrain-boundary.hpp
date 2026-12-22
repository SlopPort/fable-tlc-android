#pragma once
#include "terrain-march.hpp"
#include <cstdint>
namespace slopport {
template<class Host> inline bool terrainFlagPredicate(const TerrainMarchPoint& current,const TerrainMarchPoint& candidate,bool bit3,Host& host){
 (void)host.flag(current,bit3);return !host.flag(candidate,bit3);
}
template<class Host> inline bool terrainBoundary(const TerrainMarchPoint& start,const TerrainMarchPoint& end,TerrainMarchPoint& point,TerrainMarchPoint& normal,uint32_t selector,Host& host){
 const double x=double(end[0])-start[0],y=double(end[1])-start[1];constexpr double epsilon=double(.0000999999974737875163555145263671875f);
 if(!(x*x+y*y>epsilon*epsilon))return false;
 struct Adapter {Host& host;bool bit3;void begin(){host.begin();}bool probe(TerrainMarchPoint& a,TerrainMarchPoint& b){return terrainFlagPredicate(a,b,bit3,host);}TerrainMarchPoint normal(const TerrainMarchPoint& p){return host.normal(p);}} adapter{host,(selector&255)!=0};
 TerrainMarchPoint candidate{},candidateNormal{};if(!terrainMarch(start,end,candidate,candidateNormal,adapter))return false;point=candidate;normal=candidateNormal;return true;
}
}
