#pragma once
#include <array>
#include <vector>
#include <cstdint>
#include <cstring>
#include <stdexcept>
namespace slopport {
struct TerrainWaterDefinition {int32_t id=0,type=0;float height=0;bool available=false;};
// Checked against 0x45979B and every ordinary ENGINE_THEME in the pinned data.
inline TerrainWaterDefinition parseTerrainWaterDefinition(const std::vector<uint8_t>& p,uint32_t id){
 constexpr std::array<uint32_t,25> tags={{0x3193753fu,0xf6ff82d3u,0x7a1c6732u,0x99b491a3u,0x376340a4u,0xdf7bc15cu,0x8295bccdu,0x43b3ba9au,0x56b20794u,0x979401c3u,0x3fc3835au,0x994667d5u,0x30c806c9u,0x4323419au,0x84b65803u,0x19982564u,0x5cdbf0e5u,0x4720dd74u,0xcc726be8u,0x878dfec1u,0xc7019e65u,0x8e58a534u,0x62301b77u,0xc4d672efu,0x0a31e786u}};
 if(p.size()!=210||id>0x7fffffffu)throw std::runtime_error("Unsupported terrain water definition");
 const bool normal=p[0]==1&&p[1]==0&&p[2]==1&&p[3]==0&&p[4]==0,null=p[0]==0&&p[1]==0&&p[2]==0&&p[3]==0&&p[4]==0;
 if(!normal&&!null)throw std::runtime_error("Unsupported terrain water prefix");
 auto word=[&](size_t k){return uint32_t(p[k])|uint32_t(p[k+1])<<8|uint32_t(p[k+2])<<16|uint32_t(p[k+3])<<24;};
 for(size_t i=0;i<tags.size();++i)if(word(5+i*8)!=tags[i])throw std::runtime_error("Terrain water field tag mismatch");
 if(word(205)!=0x777a6fb3u||p[209]>1)throw std::runtime_error("Unsupported terrain passable field");
 TerrainWaterDefinition result;result.id=int32_t(id);result.type=int32_t(word(9+23*8));const uint32_t bits=word(9+22*8);std::memcpy(&result.height,&bits,4);result.available=true;return result;
}
}
