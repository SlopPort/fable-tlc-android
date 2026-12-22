#pragma once
#include "camera-view.hpp"
namespace slopport {
inline std::array<float,3> cameraLimitPitch(std::array<float,3> direction,float limit){
 const bool upward=direction[2]>0;const float minimum=float(cameraAxisCos(double(limit)*cutsceneTau));
 const auto full=cameraViewUnit(direction);auto horizontal=cameraViewUnit({full[0],full[1],0});
 const std::array<float,3> axis={horizontal[1],-horizontal[0],0};
 const double wide=(double(horizontal[2])*full[2]+double(horizontal[0])*full[0])+double(horizontal[1])*full[1];
 float dot=float(wide);if(wide<minimum)dot=minimum;if(dot<-1)dot=-1;else if(dot>1)dot=1;
 const float turns=float(std::acos(double(dot))*cutsceneInvTau*(upward?-1:1));return cameraAxisRotate(horizontal,axis,turns);
}
struct CameraCommonState {
 CameraViewWords view{};std::array<float,3> eye{},target{},parameters{};
 std::array<float,4> transient{};bool obstacle=false;
};
// Host boundaries retain the unresolved character/obstacle/owner protocols.
// They must be resolved by a real adapter before using this for live views.
template<class Host> inline CameraCommonState cameraCommonUpdate(CameraCommonState state,Host& host){
 const auto previousTarget=state.target;host.update(state);host.postUpdate(state);
 const auto previousParameters=state.parameters;double lastParameter=0;
 for(unsigned i=0;i<3;++i){const double requested=host.parameter(i,state);const double wide=(double(previousParameters[i])*3.0+requested)*.25;state.parameters[i]=float(wide);lastParameter=wide;}
 const double weight=host.weight();const double inverse=1.0/(weight+1.0);std::array<float,3> target{};
 for(unsigned i=0;i<3;++i){double product=double(previousTarget[i])*weight;if(i==2)product=float(product);const float sum=float(product+state.target[i]);target[i]=float(double(sum)*inverse);}
 target[2]=float(double(target[2])+lastParameter);
 auto eye=state.eye;host.adjustCharacter(state,eye,target);host.adjustEye(state,eye);
 std::array<float,3> direction{};for(unsigned i=0;i<3;++i)direction[i]=float(double(target[i])-eye[i]);
 auto candidate=eye;host.height(candidate);float limit=.24f;
 if(host.collisionEnabled(state)&&state.obstacle){std::array<float,3> hit{};if(host.trace(eye,candidate,hit))candidate=hit;eye=candidate;const auto root=host.root();const double x=double(eye[0])-root[0],y=double(eye[1])-root[1];const double argument=(y*y+x*x)*double(-.20000000298023223876953125f);const double fade=std::isfinite(argument)?std::exp(argument):std::numeric_limits<double>::quiet_NaN();limit=float((1.0-fade)*double(.23999999463558197021484375));}
 host.beforePitch(direction,limit);direction=cameraLimitPitch(direction,limit);
 for(unsigned i=0;i<3;++i)state.view[i]=sphereBits(eye[i]);
 const double length=(double(direction[2])*direction[2]+double(direction[1])*direction[1])+double(direction[0])*direction[0];constexpr double epsilon=double(.0000999999974737875163555145263671875f);
 if(epsilon*epsilon<length){const auto unit=cameraViewUnit(direction);std::array<float,3> point{};for(unsigned i=0;i<3;++i)point[i]=float(double(unit[i])+eye[i]);state.view=cameraViewRoll(cameraViewPointAt(state.view,point),state.parameters[1]);}
 state.view=cameraViewFov(state.view,sphereBits(state.parameters[0]),0);state.transient.fill(0);return state;
}
}
