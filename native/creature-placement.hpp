#pragma once
#include "creatures.hpp"
#include "cutscene-facing.hpp"
namespace slopport {
inline bool sameCreatureBasis(const coordinates::Mat4& a,const coordinates::Mat4& b){for(size_t i:{0u,1u,2u,4u,5u,6u,8u,9u,10u})if(a[i]!=b[i])return false;return true;}
inline coordinates::Mat4 creaturePlacement(const coordinates::Vec3& position,const CutsceneRhs& rhs,float scale){
 if(!std::isfinite(scale)||scale<=0)throw std::runtime_error("Invalid independent creature scale");
 (void)cutsceneAngles(rhs);return coordinates::placement(position,rhs,scale);
}
inline void assignCreatureModel(CreatureSpawn& actor,const coordinates::Mat4& model){
 if(!sameCreatureBasis(actor.model,model))actor.placementKnown=false;
 actor.model=model;
}
inline void setCreaturePlacement(CreatureSpawn& actor,const coordinates::Vec3& position,const CutsceneRhs& rhs,float scale){
 auto model=creaturePlacement(position,rhs,scale);actor.model=model;actor.placementRhs=rhs;actor.placementScale=scale;actor.placementKnown=true;
}
}
