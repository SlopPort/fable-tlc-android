#pragma once
#include "level.hpp"
#include "terrain-cell-flags.hpp"
#include <cmath>
#include <cstring>
#include <algorithm>

namespace slopport {
struct TerrainChunk {uint32_t x,y,width,height;float minZ,maxZ;};
struct Terrain {
 uint32_t width=0,height=0;
 std::vector<float> heights;
 std::vector<int16_t> cellFlags; // Runtime bits1..4, -1 if source record is unsupported.
 std::vector<TerrainChunk> chunks;
 float minZ=0,maxZ=0;
 float at(uint32_t x,uint32_t y) const {
  if(x>width||y>height)throw std::runtime_error("Terrain sample outside grid");
  return heights[size_t(y)*(width+1)+x];
 }
};
inline Terrain readTerrain(const std::vector<uint8_t>& bytes) {
 LevelLayout layout{};inspectLevel(bytes,&layout);Terrain result;result.width=layout.width;result.height=layout.height;
 size_t count=size_t(layout.width+1)*(layout.height+1);result.heights.reserve(count);
 result.cellFlags.reserve(count);
 for(size_t i=0;i<count;++i){
  const uint8_t* p=bytes.data()+layout.gridOffset+i*21+5;
  uint32_t bits=uint32_t(p[0])|(uint32_t(p[1])<<8)|(uint32_t(p[2])<<16)|(uint32_t(p[3])<<24);float raw;std::memcpy(&raw,&bits,4);float world=raw*2048.0f;
  if(!std::isfinite(raw)||!std::isfinite(world))throw std::runtime_error("Non-finite terrain height");result.heights.push_back(world);
  const uint8_t* cell=p-5;result.cellFlags.push_back(cell[0]==21&&cell[1]==0&&cell[2]==0&&cell[3]==0&&cell[4]==7?int16_t(terrainCellFlags(cell)):int16_t(-1));
 }
 auto bounds=std::minmax_element(result.heights.begin(),result.heights.end());result.minZ=*bounds.first;result.maxZ=*bounds.second;
 for(uint32_t y=0;y<result.height;y+=16)for(uint32_t x=0;x<result.width;x+=16){
  TerrainChunk chunk{x,y,std::min(16u,result.width-x),std::min(16u,result.height-y),result.at(x,y),result.at(x,y)};
  for(uint32_t cy=0;cy<=chunk.height;++cy)for(uint32_t cx=0;cx<=chunk.width;++cx){float z=result.at(x+cx,y+cy);chunk.minZ=std::min(chunk.minZ,z);chunk.maxZ=std::max(chunk.maxZ,z);}result.chunks.push_back(chunk);
 }
 return result;
}
struct TerrainMesh {std::vector<float> vertices;std::vector<uint16_t> indices;};
inline TerrainMesh terrainMesh(const Terrain& terrain,const TerrainChunk& c) {
 if(!c.width||!c.height||c.width>16||c.height>16||c.x>terrain.width||c.y>terrain.height||c.width>terrain.width-c.x||c.height>terrain.height-c.y)throw std::runtime_error("Invalid terrain chunk");
 TerrainMesh mesh;mesh.vertices.reserve(size_t(c.width+1)*(c.height+1)*6);mesh.indices.reserve(size_t(c.width)*c.height*6);
 for(uint32_t y=0;y<=c.height;++y)for(uint32_t x=0;x<=c.width;++x){uint32_t gx=c.x+x,gy=c.y+y;float z=terrain.at(gx,gy),t=float((double(z)-terrain.minZ)/std::max(1.0,double(terrain.maxZ)-terrain.minZ));double dx=double(terrain.at(std::min(gx+1,terrain.width),gy))-terrain.at(gx?gx-1:0,gy);float light=float(0.75+0.2/std::sqrt(1+dx*dx));
  mesh.vertices.insert(mesh.vertices.end(),{float(c.x+x),float(c.y+y),z,(0.2f+0.35f*t)*light,(0.35f+0.35f*t)*light,(0.18f+0.3f*t)*light});
 }
 for(uint32_t y=0;y<c.height;++y)for(uint32_t x=0;x<c.width;++x){uint16_t a=uint16_t(y*(c.width+1)+x),b=uint16_t(a+1),d=uint16_t(a+c.width+1),e=uint16_t(d+1);mesh.indices.insert(mesh.indices.end(),{a,b,e,a,e,d});}
 return mesh;
}
inline std::string terrainReport(const Terrain& terrain) {
 uint64_t totalVertices=0,totalIndices=0;
 for(const auto& c:terrain.chunks){auto mesh=terrainMesh(terrain,c);size_t count=mesh.vertices.size()/6;
  if(count!=size_t(c.width+1)*(c.height+1)||mesh.indices.size()!=size_t(c.width)*c.height*6)throw std::runtime_error("Terrain topology size mismatch");
  for(size_t i=0;i<count;++i){uint32_t x=c.x+uint32_t(i%(c.width+1)),y=c.y+uint32_t(i/(c.width+1));if(mesh.vertices[i*6]!=float(x)||mesh.vertices[i*6+1]!=float(y)||mesh.vertices[i*6+2]!=terrain.at(x,y))throw std::runtime_error("Terrain vertex mismatch");}
  for(auto index:mesh.indices)if(index>=count)throw std::runtime_error("Terrain index outside chunk");
  for(size_t i=0;i<mesh.indices.size();i+=3){size_t a=mesh.indices[i]*6,b=mesh.indices[i+1]*6,d=mesh.indices[i+2]*6;float cross=(mesh.vertices[b]-mesh.vertices[a])*(mesh.vertices[d+1]-mesh.vertices[a+1])-(mesh.vertices[b+1]-mesh.vertices[a+1])*(mesh.vertices[d]-mesh.vertices[a]);if(cross<=0)throw std::runtime_error("Terrain winding mismatch");}
  totalVertices+=count;totalIndices+=mesh.indices.size();
 }
 std::ostringstream out;out.precision(9);out<<"{\"width\":"<<terrain.width<<",\"height\":"<<terrain.height<<",\"samples\":"<<terrain.heights.size()<<",\"min_z\":"<<terrain.minZ<<",\"max_z\":"<<terrain.maxZ<<",\"chunks\":[";
 for(size_t i=0;i<terrain.chunks.size();++i){auto c=terrain.chunks[i];if(i)out<<',';out<<"{\"x\":"<<c.x<<",\"y\":"<<c.y<<",\"width\":"<<c.width<<",\"height\":"<<c.height<<",\"min_z\":"<<c.minZ<<",\"max_z\":"<<c.maxZ<<",\"vertices\":"<<(c.width+1)*(c.height+1)<<",\"indices\":"<<c.width*c.height*6<<'}';}
 out<<"],\"mesh_vertices\":"<<totalVertices<<",\"mesh_indices\":"<<totalIndices<<",\"mesh_verified\":true}";return out.str();
}
}
