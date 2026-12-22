#pragma once
#include "sphere-mapping.hpp"
namespace slopport {
template<class Grid> inline std::array<float,3> terrainNormal(const Grid& terrain,float x,float y){
 if(!std::isfinite(x)||!std::isfinite(y)||x<0||y<0||x>=terrain.width||y>=terrain.height)throw std::runtime_error("Normal outside terrain cells");
 const uint32_t ix=uint32_t(x),iy=uint32_t(y);const double fx=double(x)-ix,fy=double(y)-iy;
 const double a=terrain.at(ix,iy),b=terrain.at(ix+1,iy),c=terrain.at(ix,iy+1),d=terrain.at(ix+1,iy+1);
 double dx,dy;
 if((ix+iy)&1){if(fx+fy<=1){dx=b-a;dy=c-a;}else{dx=d-c;dy=d-b;}}
 else if(fx<fy){dx=d-c;dy=c-a;}else{dx=b-a;dy=d-b;}
 const float nx=float(0.0*dy-dx),ny=float(dx*0.0-dy);const float square=float((double(ny)*ny+double(nx)*nx)+1.0);
 const uint32_t word=sphereBits(square);const auto& table=sphereReciprocalTable();const float seed=sphereFloat((((380u-((word>>23)&255u))*0x400000u)&0xff800000u)|(table[(word>>17)&127u]<<15));
 const double inverse=((3.0-double(seed)*seed*square)*seed)*.5;
 return {float(double(nx)*inverse),float(double(ny)*inverse),float(inverse)};
}
}
