#pragma once
#include "cutscene-facing.hpp"
namespace slopport {
using CameraVector=std::array<float,3>;
// Retail camera transforms operate on XY headings. AxisUp and the reference
// forward's Z do not define a general 3D change of basis here.
inline CameraVector cameraOrientation(CameraVector value,CameraVector axis,bool relative,const CameraVector* reference=nullptr){
 if(!relative)return value;
 auto from=cutsceneUnit({axis[0],axis[1],0},false);
 const auto target=reference?*reference:axis;
 auto to=cutsceneUnit({target[0],target[1],0},false);
 const double wide=double(from[1])*to[1]+double(from[0])*to[0]+double(from[2])*to[2];
 float dot=float(wide);if(wide < -1)dot=-1;else if(dot>1)dot=1;
 const double cross=double(from[1])*to[0]-double(to[1])*from[0];
 const float turns=float(std::acos(double(dot))*cutsceneInvTau*(cross<0?-1:1));
 const double radians=double(turns)*cutsceneTau;
 const float cosine=float(std::cos(radians)),sine=float(std::sin(radians));
 return {float(double(sine)*value[1]+double(cosine)*value[0]),float(double(cosine)*value[1]-double(sine)*value[0]),value[2]};
}
inline CameraVector cameraCoordinates(CameraVector value,const CameraVector& origin,const CameraVector& axis,unsigned flags,const CameraVector* base=nullptr,const CameraVector* reference=nullptr){
 if(!(flags&64))return value;
 for(unsigned i=0;i<3;++i)value[i]=float(double(value[i])-origin[i]);
 value=cameraOrientation(value,axis,(flags&128)!=0,reference);
 for(unsigned i=0;i<3;++i)value[i]=float(double(value[i])+(base?(*base)[i]:0.f));
 return value;
}
}
