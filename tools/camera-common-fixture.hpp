#pragma once
#include "../native/camera-common.hpp"
struct CommonFixture {
 std::array<float,39> values{};unsigned controls=0;uint64_t events=0;std::array<float,22> observed{};
 void event(unsigned code){events=(events<<4)|code;}
 void update(slopport::CameraCommonState& s){event(1);std::copy_n(values.begin()+13,3,s.target.begin());std::copy_n(values.begin()+16,3,s.eye.begin());}
 void postUpdate(slopport::CameraCommonState& s){event(2);s.target[2]=float(double(s.target[2])+.125);s.parameters[0]=float(double(s.parameters[0])+double(.01f));}
 double parameter(unsigned i,const slopport::CameraCommonState&){event(3+i);return values[19+i];}
 double weight(){return controls&1?values[22]:0;}
 void adjustCharacter(slopport::CameraCommonState&,std::array<float,3>& eye,std::array<float,3>& target){event(6);std::copy(eye.begin(),eye.end(),observed.begin());std::copy(target.begin(),target.end(),observed.begin()+3);for(unsigned i=0;i<3;++i){eye[i]=float(double(eye[i])+values[23+i]);target[i]=float(double(target[i])+values[26+i]);}}
 void adjustEye(slopport::CameraCommonState& s,std::array<float,3>& eye){event(7);std::copy(eye.begin(),eye.end(),observed.begin()+6);for(unsigned i=0;i<3;++i)eye[i]=float(double(eye[i])+values[29+i]);s.obstacle=(controls&4)!=0;}
 void height(std::array<float,3>& eye){event(8);std::copy(eye.begin(),eye.end(),observed.begin()+9);eye[2]=float(double(eye[2])+values[32]);}
 bool collisionEnabled(const slopport::CameraCommonState&){event(9);return (controls&2)!=0;}
 bool trace(const std::array<float,3>& start,const std::array<float,3>& end,std::array<float,3>& out){event(10);std::copy(start.begin(),start.end(),observed.begin()+12);std::copy(end.begin(),end.end(),observed.begin()+15);if(controls&8)std::copy_n(values.begin()+33,3,out.begin());return (controls&8)!=0;}
 std::array<float,3> root(){event(11);return {values[36],values[37],values[38]};}
 void beforePitch(const std::array<float,3>& direction,float limit){event(12);std::copy(direction.begin(),direction.end(),observed.begin()+18);observed[21]=limit;}
};
