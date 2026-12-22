#pragma once
#include "camera-view.hpp"
namespace slopport {
inline std::array<float,4> cameraHeroGeometry(const std::array<float,3>& root,const std::array<float,3>& eyePoint,bool eyePointFound,const std::array<float,3>& anchor,const std::array<float,3>& cameraEye){
 const double dx=double(root[0])-cameraEye[0],dy=double(root[1])-cameraEye[1];
 const float horizontalSquared=float(dy*dy+dx*dx);
 const float anchorHeight=float(double(anchor[2])-root[2]);
 const double argument=double(horizontalSquared)*double(-0.25f);
 // The inline x87 exp sequence subtracts rounded infinity from itself. It
 // produces NaN for nonfinite input rather than exp(-infinity)==0.
 const double fade=std::isfinite(argument)?std::exp(argument):std::numeric_limits<double>::quiet_NaN();
 const double first=(double(cameraEye[2])-root[2])*std::tanh(double(horizontalSquared)*.25);
 const double second=(double(anchorHeight)+double(0.2800000011920928955078125f))*fade;
 float measurement=1;
 if(eyePointFound){const double x=double(eyePoint[0])-root[0],y=double(eyePoint[1])-root[1],z=double(eyePoint[2])-root[2];measurement=float(std::sqrt((z*z+y*y)+x*x));}
 return {cameraEye[0],cameraEye[1],float((second+first)+root[2]),measurement};
}
}
