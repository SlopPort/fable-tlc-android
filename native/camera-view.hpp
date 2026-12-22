#pragma once
#include "cutscene-facing.hpp"
namespace slopport {
// Retail14-word view value: eye, Up, Forward and five metadata words.
// This raw numerical kernel preserves degenerate IEEE results. It does not
// manufacture a usable direction when the original would produce NaNs.
using CameraViewWords=std::array<uint32_t,14>;
inline std::array<float,3> cameraViewUnit(std::array<float,3> value){
 const double square=(double(value[2])*value[2]+double(value[1])*value[1])+double(value[0])*value[0];
 const double inverse=1.0/std::sqrt(square);for(float& x:value)x=float(double(x)*inverse);return value;
}
inline CameraViewWords cameraViewPointAt(CameraViewWords view,const std::array<float,3>& target){
 std::array<float,3> forward={float(double(target[0])-sphereFloat(view[0])),float(double(target[1])-sphereFloat(view[1])),((view[9]>>8)&255)?0.f:float(double(target[2])-sphereFloat(view[2]))};
 forward=cameraViewUnit(forward);
 const double dot=(double(forward[1])+forward[0])*0.0+forward[2];
 std::array<float,3> up={float(-(dot*forward[0])),-float(dot*forward[1]),float(1.0-double(float(dot*forward[2])))};
 up=cameraViewUnit(up);forward=cameraViewUnit(forward);
 for(unsigned i=0;i<3;++i){view[3+i]=sphereBits(up[i]);view[6+i]=sphereBits(forward[i]);}return view;
}
inline CameraViewWords cameraViewFov(CameraViewWords view,uint32_t fov,uint32_t auxiliary){
 view[11]=fov;view[12]=auxiliary;view[10]=sphereFloat(auxiliary)>0?3:1;return view;
}
inline double cameraAxisSin(double radians){return std::isfinite(radians)&&std::abs(radians)>=9223372036854775808.0?radians:std::sin(radians);}
inline double cameraAxisCos(double radians){return std::isfinite(radians)&&std::abs(radians)>=9223372036854775808.0?radians:std::cos(radians);}
inline std::array<float,12> cameraAxisMatrix(const std::array<float,3>& axis,float turns){
 #include "camera-axis-equations.inc"
}
inline std::array<float,3> cameraAxisRotate(const std::array<float,3>& value,const std::array<float,3>& axis,float turns){
 const auto matrix=cameraAxisMatrix(axis,turns);std::array<float,3> out{};
 for(unsigned i=0;i<3;++i)out[i]=float((double(matrix[6+i])*value[2]+double(matrix[3+i])*value[1])+double(matrix[i])*value[0]);return out;
}
// Internal wrapper stage, after pointAt. Direct arbitrary unnormalized Forward
// is outside the accepted contract; the retained raw diagnostic exposes this.
inline CameraViewWords cameraViewRoll(CameraViewWords view,float turns){
 std::array<float,3> forward={sphereFloat(view[6]),sphereFloat(view[7]),sphereFloat(view[8])};
 const double denominator=double(forward[1])*forward[1]+double(forward[0])*forward[0];
 const double ratio=double(forward[2])/denominator;std::array<float,3> up{};up[2]=1;
 if(std::abs(forward[0])>std::abs(forward[1])){up[0]=float(-(ratio*forward[0]));up[1]=float((double(up[0])/forward[0])*forward[1]);}
 else {up[1]=float(-(ratio*forward[1]));up[0]=float((double(up[1])/forward[1])*forward[0]);}
 up=cameraViewUnit(up);up=cameraAxisRotate(up,forward,turns);up=cameraViewUnit(up);forward=cameraViewUnit(forward);
 for(unsigned i=0;i<3;++i){view[3+i]=sphereBits(up[i]);view[6+i]=sphereBits(forward[i]);}return view;
}
}
