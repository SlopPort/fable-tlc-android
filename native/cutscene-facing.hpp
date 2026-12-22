#pragma once
#include "sphere-mapping.hpp"
#include <algorithm>
namespace slopport {
using CutsceneRhs=std::array<float,6>;
constexpr double cutsceneTau=6.283185482025146484375;
constexpr double cutsceneInvTau=0.15915493667125701904296875;
inline float cutsceneTurns(double radians){float value=float(radians*cutsceneInvTau);return value<0?float(double(value)+1):value;}
inline float cutsceneHeading(float x,float y){if(!std::isfinite(x)||!std::isfinite(y))throw std::runtime_error("Nonfinite heading");return cutsceneTurns(std::atan2(double(x),double(y)));}
inline std::array<float,3> cutsceneUnit(std::array<float,3> v,bool approximate){
 const double wide=(double(v[2])*v[2]+double(v[1])*v[1])+double(v[0])*v[0];const float square=float(wide);
 if(!std::isfinite(square)||square<=0)throw std::runtime_error("Degenerate facing axis");
 double inverse;
 if(approximate){uint32_t word=sphereBits(square);const auto& table=sphereReciprocalTable();float seed=sphereFloat((((380u-((word>>23)&255u))*0x400000u)&0xff800000u)|(table[(word>>17)&127u]<<15));inverse=(3.0-double(seed)*seed*square)*seed*.5;}
 else inverse=1/std::sqrt(wide);
 for(float& x:v)x=float(double(x)*inverse);return v;
}
inline std::array<float,3> cutsceneAngles(const CutsceneRhs& rhs){
 for(float x:rhs)if(!std::isfinite(x))throw std::runtime_error("Nonfinite facing basis");
 const float yaw=cutsceneHeading(rhs[3],rhs[4]);
 const float pitch=cutsceneTurns(std::atan2(double(rhs[5]),std::sqrt(double(rhs[3])*rhs[3]+double(rhs[4])*rhs[4])));
 auto right=cutsceneUnit({float(double(rhs[4])*rhs[2]-double(rhs[5])*rhs[1]),float(double(rhs[5])*rhs[0]-double(rhs[3])*rhs[2]),float(double(rhs[3])*rhs[1]-double(rhs[4])*rhs[0])},false);
 auto reference=cutsceneUnit({float(std::cos(double(yaw)*cutsceneTau)),-float(std::sin(double(yaw)*cutsceneTau)),0},false);
 float dot=float(double(reference[1])*right[1]+double(reference[0])*right[0]+double(reference[2])*right[2]);dot=(std::max)(-1.f,(std::min)(1.f,dot));
 const float roll=float(std::acos(double(dot))*cutsceneInvTau*(right[2]>=0?1:-1));return {yaw,pitch,roll};
}
// Original Euler-turn construction with explicit binary32 staging and the
// already verified retail reciprocal-square-root seed table/Newton step.
inline CutsceneRhs cutsceneFacing(const std::array<float,3>& turns){
 for(float v:turns)if(!std::isfinite(v))throw std::runtime_error("Nonfinite facing angle");
 #include "cutscene-facing-equations.inc"
}
}
