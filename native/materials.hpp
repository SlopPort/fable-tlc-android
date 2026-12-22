#pragma once
#include "mesh.hpp"
#include "textures.hpp"
#include "material-mode.hpp"
#include <map>
#include <set>

namespace slopport {
using MaterialImages=std::map<uint32_t,TextureImage>;
inline MaterialImages loadMaterialImages(Input& input,const StaticMesh& mesh){
 std::set<uint32_t> wanted;
 for(const auto& p:mesh.primitives)for(auto slot:p.triangleMaterials){if(slot>=mesh.materials.size())throw std::runtime_error("Material slot outside mesh");auto m=mesh.materials[slot];if(m.degenerate)continue;if(m.maps[0]||m.maps[2]||m.maps[4])throw std::runtime_error("Additional material maps not implemented");if(m.maps[3]&&materialMode(m.features,0)!=7)throw std::runtime_error("Unsupported reflection material mode");if(!m.maps[1])throw std::runtime_error("Visible material has no diffuse map");wanted.insert(m.maps[1]);if(m.maps[3])wanted.insert(m.maps[3]);}
 if(wanted.size()>16)throw std::runtime_error("Material texture count limit");auto entries=textureIndex(input);MaterialImages images;size_t total=0;
 for(auto id:wanted){auto image=loadTexture(input,worldTextureEntry(entries,id),512);if((image.width&(image.width-1))||(image.height&(image.height-1)))throw std::runtime_error("Repeat sampling requires POT texture in current GLES2 profile");total+=image.rgba.size();if(total>16*1024*1024)throw std::runtime_error("Material RGBA memory limit");images.emplace(id,std::move(image));}
 return images;
}
struct MaterialGroup {uint32_t slot;std::vector<uint16_t> indices;};
inline std::vector<MaterialGroup> materialGroups(const StaticMesh& mesh,const StaticPrimitive& p){
 if(p.indices.size()!=p.triangleMaterials.size()*3)throw std::runtime_error("Material routing shape mismatch");std::map<uint32_t,std::vector<uint16_t>> groups;
 for(size_t i=0;i<p.triangleMaterials.size();++i){uint32_t slot=p.triangleMaterials[i];if(slot>=mesh.materials.size())throw std::runtime_error("Material group outside mesh");if(mesh.materials[slot].degenerate)continue;auto& indices=groups[slot];indices.insert(indices.end(),p.indices.begin()+i*3,p.indices.begin()+i*3+3);}
 std::vector<MaterialGroup> out;for(auto& item:groups)out.push_back({item.first,std::move(item.second)});return out;
}
}
