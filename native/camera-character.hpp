#pragma once
#include "camera-view.hpp"
namespace slopport {
struct CameraCharacterResult {std::array<float,3> eye,target;};
// Snapshot values name their source getters, without inventing model-scale
// semantics. Resolving the entity/resources and eligibility is the host's job.
inline CameraCharacterResult cameraCharacterAdjust(std::array<float,3> eye,std::array<float,3> target,const std::array<float,3>& root,float resource60,float getter664ba0,float resource5c,float requestedHeight,bool enabled,bool entityType2,bool eligible){
 if(!enabled||!entityType2||!eligible)return {eye,target};
 std::array<float,3> direction{},relative{};
 for(unsigned i=0;i<3;++i){direction[i]=float(double(target[i])-eye[i]);relative[i]=float(double(eye[i])-root[i]);}
 double distance=std::sqrt(double(relative[1])*relative[1]+double(relative[0])*relative[0])-getter664ba0;
 if(distance<0)distance=0;
 const double argument=distance*distance*double(-.00999999977648258209228515625f);
 const float fade=float(std::isfinite(argument)?std::exp(argument):std::numeric_limits<double>::quiet_NaN());
 const double vertical=((double(requestedHeight)/resource5c-1)*fade+1)*relative[2];
 const double horizontal=(double(getter664ba0)/resource60-1)*fade+1;
 const float x=float(double(relative[0])*horizontal),y=float(double(relative[1])*horizontal),z=float(horizontal*0.0);
 eye={float(double(x)+root[0]),float(double(y)+root[1]),float(double(float(double(z)+root[2]))+vertical)};
 for(unsigned i=0;i<3;++i)target[i]=float(double(direction[i])+eye[i]);
 return {eye,target};
}
}
