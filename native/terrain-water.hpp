#pragma once
#include <array>
#include <cstdint>
#include "terrain-march.hpp"
namespace slopport {
struct TerrainWaterCell {std::array<uint8_t,3> themes{};uint8_t first=0,second=0;};
template<class Host> struct TerrainWaterLease {
 Host& host;decltype(host.acquire(int32_t{})) handle;
 TerrainWaterLease(Host& h,int32_t id):host(h),handle(h.acquire(id)){}
 ~TerrainWaterLease(){host.release(handle);}
 TerrainWaterLease(const TerrainWaterLease&)=delete;
 TerrainWaterLease& operator=(const TerrainWaterLease&)=delete;
};
// Whole 0x81FB00: theme slots are nested, even for zero-strength layers.
template<class Host> inline bool terrainWaterCellPresent(int x,int y,Host& host){
 const auto cell=host.cell(x,y);const int32_t first=host.themeId(cell.themes[0]);if(first<=0)return false;
 TerrainWaterLease<Host> a(host,first);auto type=host.waterType(a.handle);if(type!=0&&type!=8)return true;
 const int32_t second=host.themeId(cell.themes[1]);if(second<=0)return false;
 TerrainWaterLease<Host> b(host,second);type=host.waterType(b.handle);if(type!=0&&type!=8)return true;
 const int32_t third=host.themeId(cell.themes[2]);if(third<=0)return false;
 TerrainWaterLease<Host> c(host,third);type=host.waterType(c.handle);return type!=0&&type!=8;
}
// Whole 0x81FCC0: binary32 spill after each weighted addition; the last
// weight wraps as a byte. A dry layer still contributes if another is wet.
template<class Host> inline float terrainWaterCellHeight(int x,int y,Host& host){
 if(!terrainWaterCellPresent(x,y,host))return 0;
 const auto cell=host.cell(x,y);const int32_t first=host.themeId(cell.themes[0]);if(first<=0)return 0;
 constexpr double scale=double(.0039215688593685626983642578125f);
 TerrainWaterLease<Host> a(host,first);float sum=float(double(cell.first)*host.waterHeight(a.handle)*scale);
 const int32_t second=host.themeId(cell.themes[1]);if(second<=0)return sum;
 TerrainWaterLease<Host> b(host,second);sum=float(double(cell.second)*host.waterHeight(b.handle)*scale+sum);
 const int32_t third=host.themeId(cell.themes[2]);if(third<=0)return sum;
 TerrainWaterLease<Host> c(host,third);const uint8_t last=uint8_t(255-unsigned(cell.first)-unsigned(cell.second));
 return float(double(last)*host.waterHeight(c.handle)*scale+sum);
}
// Whole 0x81FEC0: no interpolation by fractional XY. Only offsets strictly
// above 0.05 participate, with base height added and a staged float32 sum.
template<class Host> inline double terrainWaterLocalHeight(float px,float py,Host& host){
 const int x=int(px),y=int(py);unsigned count=0;float sum=0;
 for(const auto& offset:std::array<std::array<int,2>,4>{{{{0,0}},{{1,0}},{{0,1}},{{1,1}}}}){
  const int cx=x+offset[0],cy=y+offset[1];const float extra=terrainWaterCellHeight(cx,cy,host);
  if(extra>.0500000007450580596923828125f){++count;sum=float(double(extra)+host.baseAt(cx,cy)+sum);}
 }
 return count?double(sum)/count:0;
}
// Whole 0x63A420. World validation and resource lifetime belong to Host.
template<class Host> inline double terrainWaterWorldHeight(const TerrainMarchPoint& point,Host& host){
 const std::array<int,2> east={{int(double(point[0])+1),int(point[1])}},north={{int(point[0]),int(double(point[1])+1)}};
 if(!host.inside(point)||!host.integerInside(east)||!host.integerInside(north))return 0;
 const std::array<int,2> here={{int(point[0]),int(point[1])}};
 const auto id=host.resolve(here);if(!id||host.resolve(east)!=id||host.resolve(north)!=id||!host.valid(id))return 0;
 const auto local=host.localPoint(id,point);const double result=host.localHeight(id,local);
 return result>double(.0500000007450580596923828125f)?result:0;
}
}
