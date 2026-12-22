#pragma once
#include "../native/terrain-water.hpp"
#include "../native/sphere-mapping.hpp"
#include <stdexcept>
struct WaterFixture {
 std::array<uint32_t,52> values{};unsigned acquired=0,destroyed=0,neighbors=0,resolves=0;uint32_t hash=0;std::array<unsigned,12> refs{};
 void event(uint32_t tag,unsigned id){hash=(hash*16777619u)^tag;hash=(hash*16777619u)^id;}
 void reset(){refs.fill(values[50]);}
 bool inside(const slopport::TerrainMarchPoint&){event(3,0);return values[51]!=1;}
 bool integerInside(const std::array<int,2>& p){event(4,uint32_t(p[0]));event(4,uint32_t(p[1]));++neighbors;return values[51]!=neighbors+1;}
 uint32_t resolve(const std::array<int,2>& p){event(5,uint32_t(p[0]));event(5,uint32_t(p[1]));++resolves;if(values[51]==resolves+3)return resolves==1?0:2;return 1;}
 bool valid(uint32_t id){event(6,id);return values[51]!=7;}
 slopport::TerrainMarchPoint localPoint(uint32_t id,const slopport::TerrainMarchPoint& p){event(7,id);return p;}
 double localHeight(uint32_t id,const slopport::TerrainMarchPoint& p){event(8,id);return slopport::terrainWaterLocalHeight(p[0],p[1],*this);}

 slopport::TerrainWaterCell cell(int x,int y)const{if(x<0||y<0||x>1||y>1)throw std::runtime_error("Water fixture outside grid");size_t p=size_t(y*2+x)*6;return {{{uint8_t(values[p+1]),uint8_t(values[p+2]),uint8_t(values[p+3])}},uint8_t(values[p+4]),uint8_t(values[p+5])};}
 float baseAt(int x,int y)const{return slopport::sphereFloat(values[size_t(y*2+x)*6]);}
 int32_t themeId(uint8_t index)const{if(index>13)throw std::runtime_error("Water fixture theme index");return index==13?-1:index;}
 unsigned acquire(int32_t id){if(id<1||id>12)throw std::runtime_error("Water fixture theme id");++acquired;event(1,unsigned(id));++refs[unsigned(id)-1];return unsigned(id);}
 void release(unsigned id){if(!refs[id-1])throw std::runtime_error("Water refcount underflow");if(!--refs[id-1]){++destroyed;event(2,id);}}
 int32_t waterType(unsigned id)const{return int32_t(values[24+(id-1)*2]);}
 float waterHeight(unsigned id)const{return slopport::sphereFloat(values[25+(id-1)*2]);}
};
inline std::array<uint32_t,19> waterResult(const WaterFixture& host,bool present,float cell,double average,double world){std::array<uint32_t,19> result{};result[0]=uint32_t(present);result[1]=slopport::sphereBits(cell);result[2]=slopport::sphereBits(float(average));result[3]=host.acquired;result[4]=host.destroyed;result[5]=host.hash;result[18]=slopport::sphereBits(float(world));for(unsigned i=0;i<12;++i)result[6+i]=host.refs[i];return result;}
inline std::array<uint32_t,19> waterFixtureResult(WaterFixture& host){const bool present=slopport::terrainWaterCellPresent(0,0,host);const float cell=slopport::terrainWaterCellHeight(0,0,host);const double average=slopport::terrainWaterLocalHeight(slopport::sphereFloat(host.values[48]),slopport::sphereFloat(host.values[49]),host);const double world=slopport::terrainWaterWorldHeight({slopport::sphereFloat(host.values[48]),slopport::sphereFloat(host.values[49]),0},host);return waterResult(host,present,cell,average,world);}
