#pragma once
// Claude 2026-11-27: LEV ground themes -> diffuse texture IDs (diagnostic terrain texturing).
// LEV header at +47: 256 x {char name[128]; u32 value}. Each name is an ENGINE_THEME definition.
// Cell record (21 B): theme layer indices at +10..12, stored strengths for layers 0/1 at +13..14,
// layer 2 = 255-s0-s1 (layout from upstream FableDecomp tools/lev_rw.py, pinned 3a03a83e).
// ENGINE_THEME payload: 5-byte prefix, then {u32 fieldCrc, u32 value} pairs. Observed on the PC data:
//   field 0x3193753f -> flat ground texture (GROUND_GRASS_GREEN: UNASSIGNED_GRASS_PLAIN 4216,
//                       GROUND_PATH_DRYMUD_GREEN: UNASSIGNED_PATH_DRYMUD, BEACH_SAND: UNASSIGNED_SAND_FINE)
//   field 0x7a1c6732 -> cliff texture (UNASSIGNED_CLIFF_LAYERED_01 / BW_CLIFF_EARTH)
// Field names are not recovered (CRC only). Blending weights and the original terrain shader are NOT
// reproduced exactly: each cell blends its two strongest themes (summed over its 4 corners) with
// per-vertex weights; steep triangles use the cliff texture of the strongest theme.
#include "load-index.hpp"
#include "terrain.hpp"
#include "terrain-water.hpp"
#include "terrain-water-definition.hpp"
#include <array>
namespace slopport {
struct TerrainThemes {std::vector<uint8_t> dominant;std::vector<std::array<uint8_t,6>> layers; // per sample: theme idx x3, strength x3
 std::array<TerrainWaterDefinition,256> water{};std::vector<TerrainWaterCell> waterCells;
 std::array<uint32_t,256> flat{},cliff{};std::array<std::string,256> names; /* Claude 2026-11-30 step 38: ENGINE_THEME name per index */size_t resolved=0;std::vector<std::string> missing;};
inline TerrainThemes readTerrainThemes(const std::vector<uint8_t>& lev,DefinitionIndex& defs){
 LevelLayout layout{};inspectLevel(lev,&layout);TerrainThemes out;
 for(size_t i=0;i<256;++i){size_t at=47+i*132;size_t len=0;while(len<128&&lev[at+len])++len;if(!len){out.water[i].available=true;continue;}std::string name(reinterpret_cast<const char*>(lev.data()+at),len);out.names[i]=name;
  try{auto record=defs.named(name,"ENGINE_THEME");const auto& p=record.payload;if(p.size()<5)throw std::runtime_error("short theme");
   for(size_t k=5;k+8<=p.size();k+=8){uint32_t tag=uint32_t(p[k])|uint32_t(p[k+1])<<8|uint32_t(p[k+2])<<16|uint32_t(p[k+3])<<24,v=uint32_t(p[k+4])|uint32_t(p[k+5])<<8|uint32_t(p[k+6])<<16|uint32_t(p[k+7])<<24;
    if(tag==0x3193753fu&&!out.flat[i])out.flat[i]=v;else if(tag==0x7a1c6732u&&!out.cliff[i])out.cliff[i]=v;}
   try{out.water[i]=parseTerrainWaterDefinition(p,record.globalIndex);}catch(const std::exception&){}
   if(out.flat[i])++out.resolved;else out.missing.push_back(name);
  }catch(const std::exception&){out.missing.push_back(name);}}
 size_t count=size_t(layout.width+1)*(layout.height+1);out.dominant.resize(count);out.layers.resize(count);out.waterCells.reserve(count);
 for(size_t i=0;i<count;++i){const uint8_t* c=lev.data()+layout.gridOffset+i*21;out.waterCells.push_back({{{c[10],c[11],c[12]}},c[13],c[14]});int s0=c[13],s1=c[14],s2=255-s0-s1;int best=0,w=s0;if(s1>w){best=1;w=s1;}if(s2>w)best=2;out.dominant[i]=c[10+best];out.layers[i]={c[10],c[11],c[12],uint8_t(s0),uint8_t(s1),uint8_t(std::max(0,s2))};}
 return out;
}
struct TerrainWaterUnavailable {unsigned reason=0;};
struct TerrainWaterSnapshot {
 const Terrain& terrain;const TerrainThemes& themes;
 TerrainWaterCell cell(int x,int y)const{if(x<0||y<0||unsigned(x)>terrain.width||unsigned(y)>terrain.height)throw TerrainWaterUnavailable{};const size_t index=size_t(y)*(terrain.width+1)+unsigned(x);if(index>=themes.waterCells.size()||index>=terrain.cellFlags.size()||terrain.cellFlags[index]<0)throw TerrainWaterUnavailable{};return themes.waterCells[index];}
 float baseAt(int x,int y)const{return terrain.at(unsigned(x),unsigned(y));}
 int32_t themeId(uint8_t index)const{const auto& theme=themes.water[index];if(!theme.available)throw TerrainWaterUnavailable{};return theme.id;}
 const TerrainWaterDefinition* acquire(int32_t id)const{for(const auto& theme:themes.water)if(theme.available&&theme.id==id)return &theme;throw TerrainWaterUnavailable{};}
 // Immutable cached values: no claim to reproduce original intrusive lifetime.
 void release(const TerrainWaterDefinition*)const{}
 int32_t waterType(const TerrainWaterDefinition* definition)const{return definition->type;}
 float waterHeight(const TerrainWaterDefinition* definition)const{return definition->height;}
};
}
