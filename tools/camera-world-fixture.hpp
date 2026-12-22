#pragma once
#include "../native/camera-world-query.hpp"
struct WorldQueryFixture {
 unsigned mask=0,mode=0,hits=0,alternate=0,events=0;std::array<float,41> values{};
 bool candidate(unsigned category,const slopport::CameraPoint&,const slopport::CameraPoint&,slopport::CameraWorldCandidate& out,unsigned passedMask,unsigned passedMode){
  if(passedMask!=mask||passedMode!=mode)throw std::runtime_error("World query parameters");events=(events<<4)|(category+1);
  if(!(hits&(1u<<category)))return false;
  std::copy_n(values.begin()+17+category*6,3,out.point.begin());std::copy_n(values.begin()+20+category*6,3,out.normal.begin());out.entity=0x10203040;out.alternateMargin=alternate!=0;return true;
 }
};
inline std::array<uint32_t,10> worldQueryFixtureResult(WorldQueryFixture& host){
 slopport::CameraRayValues result;std::copy_n(host.values.begin()+6,3,result.point.begin());std::copy_n(host.values.begin()+9,3,result.normal.begin());result.offset=host.values[12];result.entity=0xdeadbeef;
 const bool clear=slopport::cameraWorldQuery({host.values[0],host.values[1],host.values[2]},{host.values[3],host.values[4],host.values[5]},result,{host.values[13],host.values[14],host.values[15],host.values[16]},host.mask,host.mode,host);
 std::array<uint32_t,10> out{};for(unsigned i=0;i<3;++i){out[i]=slopport::sphereBits(result.point[i]);out[i+3]=slopport::sphereBits(result.normal[i]);}out[6]=slopport::sphereBits(result.offset);out[7]=result.entity;out[8]=clear;out[9]=host.events;return out;
}
