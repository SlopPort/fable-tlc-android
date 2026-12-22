#pragma once
#include "terrain-march.hpp"
#include <cstdint>
namespace slopport {
// 0x874F40: base is spilled to binary32 before the ordered comparison.
// The optional provider remains a Host dependency, including its precision.
template<class Host> inline double terrainSurfaceHeight(const TerrainMarchPoint& p,uint32_t mode,Host& host){
 const float base=float(host.baseHeight(p));
 if((mode&255)!=0){const double extra=host.extraHeight(p);if(extra>base)return extra;}
 return base;
}
// 0x874F80. Invalid-map true is an original predicate result, not a licence
// for a loaded-data adapter to turn unavailable data into fabricated geometry.
template<class Host> inline bool terrainSurfacePredicate(const TerrainMarchPoint& current,const TerrainMarchPoint& candidate,uint32_t mode,Host& host){
 if(!host.inside(current))return true;
 if(!host.valid(host.resolve(current)))return true;
 if(!host.inside(candidate))return true;
 if(!host.valid(host.resolve(candidate)))return true;
 const float first=float(terrainSurfaceHeight(current,mode,host));
 const double second=terrainSurfaceHeight(candidate,mode,host);
 return current[2]>first && second>candidate[2];
}
// Whole 0x875550. The fall-through deliberately resolves the root a second
// time inside terrainMarch; a point already below the surface is clamped first.
template<class Host> inline bool terrainSurface(const TerrainMarchPoint& start,const TerrainMarchPoint& end,TerrainMarchPoint& point,TerrainMarchPoint& normal,uint32_t mode,Host& host){
 host.begin();const double height=terrainSurfaceHeight(start,mode,host);
 if(height>start[2]){point=start;point[2]=float(height);normal=host.normal(point);return true;}
 struct Adapter{Host& host;uint32_t mode;void begin(){host.begin();}bool probe(const TerrainMarchPoint& a,const TerrainMarchPoint& b){return terrainSurfacePredicate(a,b,mode,host);}TerrainMarchPoint normal(const TerrainMarchPoint& p){return host.normal(p);}} adapter{host,mode};
 return terrainMarch(start,end,point,normal,adapter);
}
}
