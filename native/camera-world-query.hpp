#pragma once
#include "camera-obstacle.hpp"
namespace slopport {
struct CameraWorldCandidate {CameraPoint point{},normal{};uint32_t entity=0;bool alternateMargin=false;};
inline bool cameraWorldCloser(const CameraPoint& candidate,const CameraPoint& previous,const CameraPoint& start){
 const double cx=double(candidate[0])-start[0],cy=double(candidate[1])-start[1],cz=double(candidate[2])-start[2];
 const double px=double(previous[0])-start[0],py=double(previous[1])-start[1],pz=float(double(previous[2])-start[2]);
 return (cz*cz+cy*cy)+cx*cx < (pz*pz+py*py)+px*px;
}
// Whole0x877840 arbitration. Category intersection and excluded-entity
// resolution remain host protocols, not substitutes for engine geometry.
template<class Host> inline bool cameraWorldQuery(const CameraPoint& start,const CameraPoint& end,CameraRayValues& output,const std::array<float,4>& margins,unsigned mask,unsigned mode,Host& host){
 const double x=double(start[0])-end[0],y=double(start[1])-end[1],z=double(start[2])-end[2];
 constexpr double epsilon=double(.0000999999974737875163555145263671875f);
 if((z*z+x*x)+y*y<=epsilon*epsilon)return true;
 bool found=false;CameraRayValues selected{};selected.entity=0;
 for(unsigned category=0;category<4;++category){if(!(mask&(category==0?9:category==1?4:category==2?16:2)))continue;
  CameraWorldCandidate candidate;
  if(!host.candidate(category,start,end,candidate,mask,mode))continue;
  if(category==0){selected.point=candidate.point;selected.normal=candidate.normal;selected.entity=candidate.entity;selected.offset=margins[(candidate.alternateMargin&&(mask&8))?1:0];found=true;}
  else {if(!found||cameraWorldCloser(candidate.point,selected.point,start)){selected.point=candidate.point;selected.normal=candidate.normal;selected.offset=margins[category==3?2:3];}found=true;}
 }
 if(!found)return true;output=selected;return false;
}
}
