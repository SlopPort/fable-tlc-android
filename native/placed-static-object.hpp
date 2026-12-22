#pragma once
#include "static-object.hpp"
#include "map-placements.hpp"
namespace slopport {
struct PlacedStaticObject {WorldMapRecord map;PlacementRecord record;StaticMesh mesh;coordinates::Mat4 model;};
inline PlacedStaticObject loadPlacedStaticObject(Input& wad,Input& names,Input& game,Input& graphics,const WorldLayout& layout,const std::string& level,const std::string& uid,const std::string& bank,float appearance){
 coordinates::finite(appearance);if(appearance<=0||uid.empty()||uid.size()>20||uid.find_first_not_of("0123456789")!=std::string::npos)throw std::runtime_error("Invalid placed OBJECT query");
 auto map=loadMapPlacements(wad,layout,level);const PlacementRecord* selected=nullptr;for(const auto& r:map.records)if(r.uid==uid){if(selected)throw std::runtime_error("Ambiguous placed UID");selected=&r;}
 if(!selected||selected->kind!="Object"||!selected->oriented)throw std::runtime_error("Expected oriented OBJECT placement");
 auto source=resolveStaticObject(names,game,graphics,selected->definition,bank);PlacedStaticObject out;out.map=map.map;out.record=*selected;out.mesh=loadStaticMesh(graphics,source.mesh);out.model=coordinates::modelPlacement(coordinates::localToWorld(out.map.origin,out.record.position),out.record.up,out.record.forward,appearance,out.record.scale);return out;
}
inline std::string placedStaticObjectReport(const PlacedStaticObject& p){std::ostringstream s;s<<std::setprecision(9)<<"{\"level\":"<<placementJsonString(p.map.level)<<",\"placement\":"<<placementsReport({p.record})<<",\"mesh_name\":"<<placementJsonString(p.mesh.name)<<",\"mesh\":"<<staticMeshReport(p.mesh)<<",\"model\":[";for(size_t i=0;i<16;++i){if(i)s<<',';s<<p.model[i];}s<<"]}";return s.str();}
}
