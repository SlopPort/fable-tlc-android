#pragma once
#include "scripted-camera-math.hpp"
namespace slopport {
// Complete-field read path of the camera base initializer, followed by its four
// vector getters. Controller construction, subject tracking and projection are
// separate operations. Parent position at initialization differs from the
// current physical parent position used by the position getters.
inline std::array<float,15> cameraPose(const std::array<float,38>& source,unsigned flags,const CameraVector& currentParent,const CameraVector* base=nullptr,const CameraVector* reference=nullptr){
 CameraVector origin{},axis={source[8],source[9],source[10]};
 for(unsigned i=0;i<3;++i)origin[i]=(flags&32)?float(double(source[2+i])+source[29+i]):source[2+i];
 std::array<float,15> out{};std::copy(origin.begin(),origin.end(),out.begin());
 for(unsigned endpoint=0;endpoint<2;++endpoint){
  CameraVector direction={source[11+endpoint*3],source[12+endpoint*3],source[13+endpoint*3]};
  direction=cameraOrientation(direction,axis,(flags&128)!=0,reference);
  std::copy(direction.begin(),direction.end(),out.begin()+3+endpoint*3);
  CameraVector position{};for(unsigned i=0;i<3;++i)position[i]=float(double(currentParent[i])+source[17+endpoint*3+i]);
  position=cameraCoordinates(position,origin,axis,flags,base,reference);
  std::copy(position.begin(),position.end(),out.begin()+9+endpoint*3);
 }
 return out;
}
}
