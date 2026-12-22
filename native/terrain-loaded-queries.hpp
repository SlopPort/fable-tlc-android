#pragma once
#include "terrain-themes.hpp"
#include "terrain-height.hpp"
#include "terrain-normal.hpp"
#include "terrain-surface.hpp"
namespace slopport {
struct TerrainLoadedMap {const Terrain* terrain=nullptr;const TerrainThemes* themes=nullptr;TerrainMarchPoint origin{};bool unitScale=true;};
inline bool terrainIntegerDomain(float x){return std::isfinite(x)&&double(x)>=-2147483648.0&&double(x)+1<2147483648.0;}
// Immutable loaded-data adapter. Unknown maps/definitions remain unavailable;
// this is not the original global map manager or intrusive resource lifetime.
template<class Source> struct TerrainLoadedQueries {
 Source& source;
 uint32_t find(double x,double y){for(uint32_t id=1;id<=source.mapCount();++id){const auto m=source.map(id);if(m.terrain&&x>=m.origin[0]&&y>=m.origin[1]&&x<double(m.origin[0])+m.terrain->width&&y<double(m.origin[1])+m.terrain->height){if(!m.unitScale)throw TerrainWaterUnavailable{};return id;}}throw TerrainWaterUnavailable{};}
 void begin(){if(!source.mapCount()||!source.map(1).terrain)throw TerrainWaterUnavailable{};}
 bool inside(const TerrainMarchPoint& p){return find(p[0],p[1])!=0;}
 bool integerInside(const std::array<int,2>& p){return find(p[0],p[1])!=0;}
 uint32_t resolve(const std::array<int,2>& p){return find(p[0],p[1]);}
 uint32_t resolve(const TerrainMarchPoint& p){if(!terrainIntegerDomain(p[0])||!terrainIntegerDomain(p[1]))throw TerrainWaterUnavailable{};return resolve(std::array<int,2>{{int(p[0]),int(p[1])}});}
 bool valid(uint32_t id){const auto m=source.map(id);if(!m.terrain||!m.unitScale)throw TerrainWaterUnavailable{};return true;}
 TerrainMarchPoint localPoint(uint32_t id,const TerrainMarchPoint& p){const auto m=source.map(id);return {{float(double(p[0])-m.origin[0]),float(double(p[1])-m.origin[1]),p[2]}};}
 double localHeight(uint32_t id,const TerrainMarchPoint& p){const auto m=source.map(id);if(!m.terrain||!m.themes)throw TerrainWaterUnavailable{};TerrainWaterSnapshot snapshot{*m.terrain,*m.themes};return terrainWaterLocalHeight(p[0],p[1],snapshot);}
 float baseHeight(const TerrainMarchPoint& p){inside(p);const auto id=resolve(p);valid(id);const auto m=source.map(id);const auto local=localPoint(id,p);return terrainHeight(*m.terrain,local[0],local[1]);}
 double extraHeight(const TerrainMarchPoint& p){if(!terrainIntegerDomain(p[0])||!terrainIntegerDomain(p[1]))throw TerrainWaterUnavailable{};return terrainWaterWorldHeight(p,*this);}
 TerrainMarchPoint normal(const TerrainMarchPoint& p){inside(p);const auto id=resolve(p);valid(id);const auto local=localPoint(id,p);return terrainNormal(*source.map(id).terrain,local[0],local[1]);}
};
}
