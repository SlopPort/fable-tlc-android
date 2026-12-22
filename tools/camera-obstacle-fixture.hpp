#pragma once
#include "../native/camera-obstacle.hpp"
struct ObstacleFixture {
 unsigned controls=0,pattern=0,count=0,anchors=0,gates=0;std::array<float,19> values{};std::array<uint32_t,100> observed{};
 bool enabled(){++gates;return (controls&2)!=0;}
 slopport::CameraPoint anchor(){++anchors;return {values[6],values[7],values[8]};}
 bool trace(const slopport::CameraPoint& a,const slopport::CameraPoint& b,slopport::CameraPoint& out){return slopport::cameraObstacleTrace(a,b,out,(controls&4)!=0,*this);}
 bool query(const slopport::CameraPoint& a,const slopport::CameraPoint& b,slopport::CameraRayValues& response,unsigned mask,unsigned mode){
  if(count>=10)throw std::runtime_error("Unbounded camera query");unsigned at=count*10;
  for(float f:a)observed[at++]=slopport::sphereBits(f);for(float f:b)observed[at++]=slopport::sphereBits(f);
  observed[at++]=mask;observed[at++]=mode;observed[at++]=response.entity;observed[at++]=slopport::sphereBits(response.offset);
  for(unsigned i=0;i<3;++i){response.point[i]=float(double(values[12+i])+double(count+1)*double(i+1)*.125);response.normal[i]=values[15+i];}
  response.offset=float(double(values[18])+double(count)*.001);response.entity=count+1;
  return ((pattern>>count++)&1)!=0;
 }
};
inline std::array<uint32_t,106> obstacleFixtureResult(ObstacleFixture& host){
 slopport::CameraPoint eye={host.values[3],host.values[4],host.values[5]},out={host.values[9],host.values[10],host.values[11]};bool result=false;unsigned obstacle=127;
 if(host.controls&1){auto state=slopport::cameraObstacleAdjust(slopport::CameraObstacleState{eye,true},host);out=state.eye;obstacle=state.obstacle;}
 else result=host.trace({host.values[0],host.values[1],host.values[2]},eye,out);
 std::array<uint32_t,106> words{};for(unsigned i=0;i<3;++i)words[i]=slopport::sphereBits(out[i]);words[3]=result;words[4]=obstacle;words[5]=host.count;std::copy(host.observed.begin(),host.observed.end(),words.begin()+6);return words;
}
