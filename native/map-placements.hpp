#pragma once
#include "world-layout.hpp"
namespace slopport {
struct MapPlacements {WorldMapRecord map;std::string tng;size_t sourceBytes=0;std::vector<PlacementRecord> records;};
inline MapPlacements loadMapPlacements(Input& wad,const WorldLayout& layout,const std::string& level){
 MapPlacements out;out.map=worldLayoutMap(layout,level);auto key=layoutLevelKey(out.map.level);out.tng="Data/Levels/"+key.substr(0,key.size()-4)+".tng";
 auto bytes=readWadEntry(wad,out.tng);out.sourceBytes=bytes.size();out.records=parsePlacements(bytes);return out;
}
inline std::string mapPlacementsReport(const MapPlacements& loaded){
 std::ostringstream out;out<<std::setprecision(9)<<std::showpoint<<"{\"level\":"<<placementJsonString(loaded.map.level)<<",\"tng\":"<<placementJsonString(loaded.tng)<<",\"map_id\":"<<loaded.map.id<<",\"map_uid\":"<<loaded.map.uid<<",\"source_bytes\":"<<loaded.sourceBytes<<",\"origin\":["<<loaded.map.origin[0]<<','<<loaded.map.origin[1]<<','<<loaded.map.origin[2]<<"],\"placements\":"<<placementsReport(loaded.records)<<'}';return out.str();
}
}
