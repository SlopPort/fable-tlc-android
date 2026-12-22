#pragma once
#include "../native/terrain-surface.hpp"
#include "../native/sphere-mapping.hpp"
#include <vector>
struct SurfaceFixture {
 uint32_t mode=0,failure=0,hash=0,roots=0,insideCalls=0,validCalls=0,bases=0,extras=0,normals=0;
 double base=0,extra=0;std::array<float,12> values{};
 void event(uint32_t tag){hash=(hash*16777619u)^tag;}
 void event(uint32_t tag,const slopport::TerrainMarchPoint& p){event(tag);for(float x:p)event(slopport::sphereBits(x));}
 void begin(){++roots;event(1);}
 bool inside(const slopport::TerrainMarchPoint& p){event(2,p);return ++insideCalls!=failure;}
 uint32_t resolve(const slopport::TerrainMarchPoint& p){event(3,p);return insideCalls;}
 bool valid(uint32_t id){++validCalls;event(4);event(id);return id+2!=failure;}
 double baseHeight(const slopport::TerrainMarchPoint& p){++bases;event(5,p);return base;}
 double extraHeight(const slopport::TerrainMarchPoint& p){++extras;event(6,p);return extra;}
 slopport::TerrainMarchPoint normal(const slopport::TerrainMarchPoint& p){++normals;event(7,p);return {0,0,1};}
};
inline std::array<uint32_t,15> surfaceResult(const SurfaceFixture& host,bool hit,const slopport::TerrainMarchPoint& p,const slopport::TerrainMarchPoint& n){std::array<uint32_t,15> out{};for(unsigned i=0;i<3;++i){out[i]=slopport::sphereBits(p[i]);out[i+3]=slopport::sphereBits(n[i]);}out[6]=hit;out[7]=host.roots;out[8]=host.insideCalls;out[9]=host.validCalls;out[10]=host.bases;out[11]=host.extras;out[12]=host.normals;out[13]=host.hash;out[14]=host.mode;return out;}
inline std::array<uint32_t,15> surfaceFixtureResult(SurfaceFixture& host){slopport::TerrainMarchPoint p={host.values[6],host.values[7],host.values[8]},n={host.values[9],host.values[10],host.values[11]};bool hit=slopport::terrainSurface({host.values[0],host.values[1],host.values[2]},{host.values[3],host.values[4],host.values[5]},p,n,host.mode,host);return surfaceResult(host,hit,p,n);}
