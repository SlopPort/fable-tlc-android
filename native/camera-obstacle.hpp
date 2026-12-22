#pragma once
#include "camera-view.hpp"
namespace slopport {
using CameraPoint=std::array<float,3>;
struct CameraRayValues {CameraPoint point{},normal{};float offset=.01f;uint32_t entity=0;};
inline CameraPoint cameraRayCorrection(const CameraRayValues& values){
 CameraPoint out{};for(unsigned i=0;i<3;++i){double product=double(values.normal[i])*values.offset;if(i)product=float(product);out[i]=float(product+values.point[i]);}return out;
}
// Host.query mirrors0x877C40's boolean and in/out response without assigning
// unproven hit/miss semantics. A real world query adapter is still required.
template<class Host> inline bool cameraObstacleTrace(const CameraPoint& start,const CameraPoint& end,CameraPoint& out,bool fan,Host& host){
 const double x=double(end[0])-start[0],y=double(end[1])-start[1],z=double(end[2])-start[2];
 if((z*z+y*y)+x*x>10000.0)return false;
 CameraPoint direction{};for(unsigned i=0;i<3;++i)direction[i]=float(double(start[i])-end[i]);
 CameraPoint first{},second{};constexpr double epsilon=double(.0000999999974737875163555145263671875f);
 if(std::abs(direction[1])>epsilon)first={1,float(-(double(direction[0])/direction[1])),0};
 else if(std::abs(direction[0])>epsilon)first={float(-(double(direction[1])/direction[0])),1,0};
 else fan=false;
 if(fan||std::abs(direction[1])>epsilon||std::abs(direction[0])>epsilon){
  first=cameraViewUnit(first);
  second={float(double(direction[1])*first[2]-double(direction[2])*first[1]),float(double(direction[2])*first[0]-double(direction[0])*first[2]),float(double(first[1])*direction[0]-double(first[0])*direction[1])};second=cameraViewUnit(second);
 }
 CameraRayValues values;
 if(!host.query(start,end,values,15,1)){out=cameraRayCorrection(values);return true;}
 if(!fan)return false;
 for(unsigned n=0;n<4;++n){const auto& axis=n<2?first:second;CameraPoint endpoint{};for(unsigned i=0;i<3;++i){double product=double(axis[i])*double(.2249999940395355224609375f);if(i==2)product=float(product);endpoint[i]=float((n%2?double(end[i])-product:double(end[i])+product));}
  if(!host.query(end,endpoint,values,9,1)){out=cameraRayCorrection(values);return true;}
 }
 return false;
}
struct CameraObstacleState {CameraPoint eye{};bool obstacle=false;};
template<class Host> inline CameraObstacleState cameraObstacleAdjust(CameraObstacleState state,Host& host){
 state.obstacle=false;if(!host.enabled())return state;
 const auto anchor=host.anchor();CameraPoint hit{};
 if(host.trace(anchor,state.eye,hit)){state.eye=hit;state.obstacle=true;if(host.trace(anchor,state.eye,hit))state.eye=hit;}
 return state;
}
}
