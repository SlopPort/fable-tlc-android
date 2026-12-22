#pragma once
#include "environment-policy.hpp"
#include "lighting-lookup.hpp"
namespace slopport {
struct SceneLighting {
 EnvironmentLookupPolicy policy;LightingLookup image;
 std::vector<float> row(uint32_t kind)const{if(kind>=policy.rows.size())throw std::runtime_error("Lighting kind outside policy");return image.row(policy.rows[kind]);}
};
inline SceneLighting loadSceneLighting(Input& names,Input& game,const std::string& filename,const std::vector<uint8_t>& tga){
 auto policy=readEnvironmentLookupPolicy(names,game);if(filename!=policy.texture)throw std::runtime_error("Lighting filename does not match ENVIRONMENT");auto image=decodeLightingLookup(tga);
 for(auto row:policy.rows)if(row>=image.height)throw std::runtime_error("Environment row outside loaded lighting table");
 return {std::move(policy),std::move(image)};
}
}
