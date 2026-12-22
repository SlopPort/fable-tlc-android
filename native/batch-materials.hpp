#pragma once
// Claude 2026-11-27: diffuse textures for a whole placed batch (map population).
// Each GBANK_MAIN_PC texture is decoded once for the whole map, at the largest mip
// not exceeding `maxDimension` (memory/bandwidth budget for weak GPUs). Only the
// diffuse map (maps[1]) is used; other maps are ignored in this diagnostic path.
// Textures that fail to load or are not power-of-two are reported and skipped
// (their triangles keep a neutral fallback texture).
#include "materials.hpp"
#include "placed-static-batch.hpp"
namespace slopport {
struct BatchMaterials {MaterialImages images;size_t rgbaBytes=0;std::vector<std::pair<uint32_t,std::string>> skipped;size_t wanted=0;};
inline BatchMaterials loadBatchMaterials(Input& textures,const PlacedStaticBatch& batch,int maxDimension,const std::set<uint32_t>& extra={}){
 if(maxDimension<1||maxDimension>1024)throw std::runtime_error("Batch texture size limit");
 std::set<uint32_t> wanted;
 for(const auto& mesh:batch.assets)for(const auto& p:mesh.primitives)for(auto slot:p.triangleMaterials){if(slot>=mesh.materials.size())throw std::runtime_error("Material slot outside mesh");const auto& m=mesh.materials[slot];if(!m.degenerate&&m.maps[1])wanted.insert(m.maps[1]);}
 for(auto id:extra)if(id)wanted.insert(id);
 BatchMaterials out;out.wanted=wanted.size();if(wanted.empty())return out;auto entries=textureIndex(textures);
 for(auto id:wanted){try{auto image=loadTexture(textures,worldTextureEntry(entries,id),maxDimension);
   if((image.width&(image.width-1))||(image.height&(image.height-1)))throw std::runtime_error("non power-of-two");
   if(image.rgba.size()>64*1024*1024-out.rgbaBytes)throw std::runtime_error("batch RGBA budget");
   out.rgbaBytes+=image.rgba.size();out.images.emplace(id,std::move(image));
  }catch(const std::exception& e){out.skipped.emplace_back(id,e.what());}}
 return out;
}
inline std::string batchMaterialsReport(const BatchMaterials& m){std::ostringstream s;s<<"{\"wanted\":"<<m.wanted<<",\"loaded\":"<<m.images.size()<<",\"rgba_bytes\":"<<m.rgbaBytes<<",\"skipped\":[";for(size_t i=0;i<m.skipped.size();++i){if(i)s<<',';s<<"{\"id\":"<<m.skipped[i].first<<",\"reason\":"<<placementJsonString(m.skipped[i].second)<<'}';}s<<"]}";return s.str();}
}
