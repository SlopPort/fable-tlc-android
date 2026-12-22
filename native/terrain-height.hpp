#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <stdexcept>
namespace slopport {
inline uint32_t terrainHeightCell(float coordinate,uint32_t cells){
 if(!cells||!std::isfinite(coordinate))throw std::runtime_error("Invalid terrain height coordinate");
 //0x81EA50 spills (coordinate+.5) to binary32 before FISTP nearest-even.
 const double roundedInput=float(double(coordinate)+.5);const double base=std::floor(roundedInput),fraction=roundedInput-base;
 const double nearest=base+((fraction>.5||(fraction==.5&&std::fmod(std::abs(base),2.0)==1))?1:0);
 return uint32_t(std::max(0.0,std::min(double(cells-1),nearest-1)));
}
inline float terrainHeightTriangle(float x,float y,uint32_t ix,uint32_t iy,float a,float b,float c,float d){
 const double fx=double(x)-ix,fy=double(y)-iy;
 // Corners: a=(0,0),b=(1,0),c=(0,1),d=(1,1). The retail grid
 // alternates its diagonal; this is not bilinear interpolation.
 if((ix+iy)&1){if(fx+fy>1)return float(((1-fx)*(double(c)-d)+(1-fy)*(double(b)-d))+d);return float(((double(b)-a)*fx+(double(c)-a)*fy)+a);}
 if(fx<=fy)return float((double(a)+(double(c)-a)*fy)+(double(d)-c)*fx);
 return float(((double(b)-a)*fx+(double(d)-b)*fy)+a);
}
template<class Grid> inline float terrainHeight(const Grid& terrain,float x,float y){
 const uint32_t ix=terrainHeightCell(x,terrain.width),iy=terrainHeightCell(y,terrain.height);
 return terrainHeightTriangle(x,y,ix,iy,terrain.at(ix,iy),terrain.at(ix+1,iy),terrain.at(ix,iy+1),terrain.at(ix+1,iy+1));
}
}
