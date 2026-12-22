#pragma once
#include "camera-view.hpp"
namespace slopport {
struct CameraViewInstallation {
 CameraViewWords current{},history{},saved{};bool aimed=false;
 float measurement=1;unsigned entityReads=0,measurementReads=0;
};
// Numerical/value effects of the wrapper's initialization hook. Actual owner
// links, resource lifetime, manager queue and renderer activation are separate.
inline CameraViewInstallation cameraStageView(CameraViewWords current,const std::array<float,3>& eye,const std::array<float,3>& target,uint32_t fov,float roll,bool entityPresent,uint8_t entityFlags,uint8_t entityType,float entityMeasurement){
 CameraViewInstallation out;out.saved=current;
 const double x=double(target[0])-eye[0],y=double(target[1])-eye[1],z=double(target[2])-eye[2];
 const double length=(z*z+x*x)+y*y;constexpr double epsilon=double(0.0000999999974737875163555145263671875f);
 for(unsigned i=0;i<3;++i)current[i]=sphereBits(eye[i]);
 out.aimed=epsilon*epsilon<length;
 if(out.aimed){auto direction=cameraViewUnit({float(x),float(y),float(z)});std::array<float,3> point{};for(unsigned i=0;i<3;++i)point[i]=float(double(direction[i])+eye[i]);current=cameraViewRoll(cameraViewPointAt(current,point),roll);}
 out.current=cameraViewFov(current,fov,0);out.history=out.current;
 out.entityReads=1;
 if(entityPresent&&!(entityFlags&1)){++out.entityReads;if(entityType&8){++out.entityReads;++out.measurementReads;out.measurement=entityMeasurement;}}
 return out;
}
inline std::array<uint32_t,47> cameraInstallationWords(const CameraViewInstallation& value){
 std::array<uint32_t,47> out{};std::copy(value.current.begin(),value.current.end(),out.begin());std::copy(value.history.begin(),value.history.end(),out.begin()+14);std::copy(value.saved.begin(),value.saved.end(),out.begin()+28);out[42]=value.aimed;out[43]=1;out[44]=sphereBits(value.measurement);out[45]=value.entityReads;out[46]=value.measurementReads;return out;
}
}
