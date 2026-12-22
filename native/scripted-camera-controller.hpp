#pragma once
#include "scripted-camera-math.hpp"
namespace slopport {
struct ScriptedCameraController {
 CameraVector eyeDelta{},targetDelta{},target{},initialEye{};
 int32_t deadline=0;float fov=0;bool stationary=true,selfTerminate=false;
 static ScriptedCameraController create(const std::array<float,12>& vectors,int32_t now,int32_t duration,float fov,bool selfTerminate){
  ScriptedCameraController out;out.fov=fov;out.selfTerminate=selfTerminate;
  for(unsigned i=0;i<3;++i){out.target[i]=vectors[i];out.initialEye[i]=vectors[6+i];}
  out.stationary=duration<=0;
  if(duration>0){const double inverse=1.0/double(duration);const float roundedInverse=float(inverse);
   for(unsigned i=0;i<3;++i){out.eyeDelta[i]=float(double(float(double(vectors[9+i])-vectors[6+i]))*inverse);
    const double difference=double(vectors[3+i])-vectors[i];out.targetDelta[i]=float((i==0?difference:double(float(difference)))*roundedInverse);}
  }
  const uint32_t deadline=uint32_t(now)+uint32_t(duration);std::memcpy(&out.deadline,&deadline,4);return out;
 }
 void update(CameraVector& ownerEye,int32_t now,const CameraVector* subject=nullptr){
  if(now<deadline){for(unsigned i=0;i<3;++i)ownerEye[i]=float(double(eyeDelta[i])+ownerEye[i]);
   if(subject)target=*subject;else for(unsigned i=0;i<3;++i)target[i]=float(double(targetDelta[i])+target[i]);
  }
 }
 // Original owner reset copies the initial eye but the current target/FOV.
 // It does not rewind the controller or restart its deadline.
 CameraVector resetEye()const{return initialEye;}
 bool finished(int32_t now)const{return !stationary&&selfTerminate&&now>deadline;}
};
}
