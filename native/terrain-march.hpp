#pragma once
#include <array>
#include <cmath>
namespace slopport {
using TerrainMarchPoint=std::array<float,3>;
// Whole0x8751D0 stepping. Host resolves the terrain, classifies candidate
// segments and supplies the actual surface normal; no collision is invented.
template<class Host> inline bool terrainMarch(const TerrainMarchPoint& start,const TerrainMarchPoint& end,TerrainMarchPoint& point,TerrainMarchPoint& normal,Host& host){
 host.begin();
 const double dx=double(end[0])-start[0],dy=float(double(end[1])-start[1]),dz=double(end[2])-start[2];
 const double square=(dz*dz+dy*dy)+dx*dx;if(square<double(.0000999999974737875163555145263671875f))return false;
 const double inverse=1.0/std::sqrt(square);const TerrainMarchPoint unit={float(dx*inverse),float(dy*inverse),float(dz*inverse)};
 TerrainMarchPoint original{},current=start,bound=end;for(unsigned i=0;i<3;++i)original[i]=float(double(start[i])-end[i]);
 float step=.5f;unsigned hits=0;
 for(unsigned iteration=0;iteration<100;++iteration){
  TerrainMarchPoint candidate={float(double(unit[0])*step+current[0]),float(double(unit[1])*step+current[1]),float(double(float(double(unit[2])*step))+current[2])},progress{};
  if(host.probe(current,candidate)){
   step=float(double(step)*double(.100000001490116119384765625f));bound=candidate;progress=original;
   point={float((double(bound[0])+current[0])*.5),float((double(bound[1])+current[1])*.5),float(double(float(double(bound[2])+current[2]))*.5)};
   normal=host.normal(point);++hits;
  }else{current=candidate;for(unsigned i=0;i<3;++i)progress[i]=float(double(current[i])-bound[i]);}
  if(iteration==99)break;
  const double dot=(double(progress[2])*original[2]+double(progress[1])*original[1])+double(original[0])*progress[0];
  if(!(dot>0)||hits>=4)break;
 }
 return hits>0;
}
}
