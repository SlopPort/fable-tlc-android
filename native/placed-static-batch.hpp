#pragma once
#include "placed-static-object.hpp"
#include <map>
#include <set>
#include <chrono>
namespace slopport {
struct PlacedStaticBatch {
 struct Marker{PlacementRecord record;coordinates::Vec3 position;};
 std::vector<Marker> markers;
 struct Instance{PlacementRecord record;coordinates::Mat4 model;size_t asset;float fade=0;long inner=-1;}; /* step 426: inner = asset of the interior mesh; this instance is a shell that is not drawn while the hero is inside */ /* step 137: OBJECT RenderFadeDistance (0 = none/building) */
 WorldMapRecord map;std::vector<StaticMesh> assets;std::vector<Instance> instances;size_t geometryBytes=0;
 // Full source name coverage, including entities not represented by meshes.
 struct SourceRecord{PlacementRecord record;coordinates::Vec3 origin;};
 bool sourceRecordsKnown=false;std::vector<SourceRecord> sourceRecords;
};
inline PlacedStaticBatch loadPlacedStaticBatch(Input& wad,Input& names,Input& game,Input& graphics,const WorldLayout& layout,const std::string& level,const std::vector<std::string>& uids,const std::string& bank,float appearance){
 coordinates::finite(appearance);if(appearance<=0||uids.empty()||uids.size()>1024)throw std::runtime_error("Placed batch size/appearance limit");std::set<std::string> selected;
 for(const auto& uid:uids)if(uid.empty()||uid.size()>20||uid.find_first_not_of("0123456789")!=std::string::npos||!selected.insert(uid).second)throw std::runtime_error("Invalid or duplicate placed batch UID");
 auto map=loadMapPlacements(wad,layout,level);PlacedStaticBatch out;out.map=map.map;std::map<std::string,const PlacementRecord*> records;for(const auto& r:map.records)records.emplace(r.uid,&r);
 std::map<std::string,size_t> definitions;std::map<uint32_t,size_t> meshes;std::map<std::string,float> fades;
 for(const auto& uid:uids){auto found=records.find(uid);if(found==records.end()||found->second->kind!="Object"||!found->second->oriented)throw std::runtime_error("Expected oriented OBJECT batch UID");const auto& r=*found->second;size_t asset;
  auto cached=definitions.find(r.definition);if(cached!=definitions.end())asset=cached->second;else{
   auto source=resolveStaticObject(names,game,graphics,r.definition,bank);fades[r.definition]=objectFadeDistance(source.parameters);auto shared=meshes.find(source.mesh.id);
   if(shared!=meshes.end())asset=shared->second;else{auto mesh=loadStaticMesh(graphics,source.mesh);size_t bytes=0;for(const auto& p:mesh.primitives)bytes+=(p.positions.size()+p.normals.size()+p.uv.size()+p.tangents.size())*sizeof(float)+p.indices.size()*sizeof(uint16_t)+p.triangleMaterials.size()*sizeof(uint32_t);if(bytes>64*1024*1024-out.geometryBytes)throw std::runtime_error("Placed batch geometry budget");out.geometryBytes+=bytes;asset=out.assets.size();out.assets.push_back(std::move(mesh));meshes.emplace(source.mesh.id,asset);}definitions.emplace(r.definition,asset);
  }out.instances.push_back({r,coordinates::modelPlacement(coordinates::localToWorld(out.map.origin,r.position),r.up,r.forward,appearance,r.scale),asset,fades.count(r.definition)?fades[r.definition]:0.f});
 }return out;
}
inline std::string placedStaticBatchReport(const PlacedStaticBatch& batch){std::ostringstream s;s<<std::setprecision(9)<<"{\"level\":"<<placementJsonString(batch.map.level)<<",\"geometry_bytes\":"<<batch.geometryBytes<<",\"assets\":[";for(size_t i=0;i<batch.assets.size();++i){if(i)s<<',';s<<"{\"name\":"<<placementJsonString(batch.assets[i].name)<<",\"mesh\":"<<staticMeshReport(batch.assets[i])<<'}';}s<<"],\"instances\":[";for(size_t i=0;i<batch.instances.size();++i){if(i)s<<',';const auto& r=batch.instances[i];s<<"{\"uid\":"<<placementJsonString(r.record.uid)<<",\"definition\":"<<placementJsonString(r.record.definition)<<",\"asset\":"<<r.asset<<",\"model\":[";for(size_t j=0;j<16;++j){if(j)s<<',';s<<r.model[j];}s<<"]}";}s<<"]}";return s.str();}
// Full-map population (Claude, 2026-11-27): every oriented OBJECT and BUILDING record of the
// selected TNG is attempted in source order. Records whose definition cannot be
// resolved/decoded in the caller-selected bank are skipped and reported with the
// error text; this is diagnostic coverage, not original runtime bank dispatch.
// Step 426: a BUILDING may consist of several meshes. The definition has a component (first field "Meshes") that lists them: {"Mesh" id,
// flag tag 1507a97c: 1 = outer shell (checked against all 60 lists of the game: always the exterior of a house with an interior), ...}.
// The port drew only the "Graphic" mesh: houses had no interior, the prison passage three of four parts missing.
struct BuildingPart{uint32_t mesh;bool shell;};
inline std::vector<BuildingPart> buildingParts(DefinitionIndex& index,const std::vector<uint8_t>& p){std::vector<BuildingPart> out;auto u=[](const std::vector<uint8_t>& b,size_t i){return uint32_t(b[i])|uint32_t(b[i+1])<<8|uint32_t(b[i+2])<<16|uint32_t(b[i+3])<<24;};
 if(p.size()<5)return out;const uint32_t meshesTag=definitionTag("Meshes"),meshTag=definitionTag("Mesh");
 for(size_t c=0;c<p[3]&&17+c*12<=p.size();++c){if(u(p,5+c*12)!=0xa237caa5u)continue;uint32_t d=u(p,9+c*12);auto q=index.indexed(d,index.typeOf(d)).payload;if(q.size()<11||u(q,3)!=meshesTag)continue;
  for(size_t i=11;i+13<=q.size();++i)if(u(q,i)==meshTag){out.push_back({u(q,i+4),q[i+12]!=0});i+=12;}}
 return out;}
// Parts without any list in the definitions (the original has them baked in FinalAlbion_RT.stb). Found by name; tools/host/mesh_bounds.cpp shows
// that the parts of each family lie side by side in one common frame, so they are pieces and not variants.
inline std::vector<std::string> buildingNamedParts(const std::string& d){static const struct{const char* d;const char* stem;int from,to;} T[]={
 {"BUILDING_PRISON_COURTYARD_01","MESH_PRISON_COURTYARD",2,12},{"BUILDING_PRISON_CELL_BLOCK_01","MESH_PRISON_CELL_BLOCK",2,5},{"BUILDING_HERO_ARENA_CELLS_INTERIOR_01","MESH_HERO_ARENA_CELLS_INTERIOR",2,7},
 {"BUILDING_HERO_ARENA_HALL_OF_HEROES_01","MESH_ARENA_HALL_OF_HEROES",2,6},{"BUILDING_HOBBE_CAVE_CAVE_SMALL_01","MESH_HOBBE_CAVE_CAVE_SMALL",2,2},{"BUILDING_HOBBE_CAVE_FINAL_CORRIDOR","MESH_HOBBE_CAVE_FINAL_CORRIDOR",2,2},
 {"BUILDING_HOBBE_CAVE_NYMPH_CHAMBER_01","MESH_HOBBE_CAVE_NYMPH_CHAMBER",2,7},{"BUILDING_HOBBE_CAVE_SECTION_01","MESH_HOBBE_CAVE_SECTION",2,5},{"BUILDING_LPDD_CHAMBER","MESH_LPDD_CHAMBER",2,7},
 {"BUILDING_WATERFALL_CAVERN","MESH_WATERFALL_CAVERN",2,7},{"BUILDING_BS_MAYORS_HOUSE_HALLWAY","MESH_CASTLE_HALLWAY",2,4}};
 std::vector<std::string> out;for(const auto& t:T)if(d==t.d)for(int i=t.from;i<=t.to;++i)out.push_back(std::string(t.stem)+(i<10?"_0":"_")+std::to_string(i));return out;}
struct PlacedPopulation {PlacedStaticBatch batch;std::string parts;size_t considered=0;double indexMs=0,resolveMs=0,decodeMs=0;std::vector<std::pair<std::string,std::string>> skipped;};
inline PlacedPopulation loadPlacedStaticPopulation(Input& wad,Input& names,Input& game,Input& graphics,const WorldLayout& layout,const std::string& level,const std::string& bank,float appearance,bool allowEmpty=false,DefinitionIndex* sharedIndex=nullptr,MeshBankIndex* sharedBank=nullptr){
 coordinates::finite(appearance);if(appearance<=0)throw std::runtime_error("Population appearance");
 using Clock=std::chrono::steady_clock;auto ms=[](Clock::time_point a){return std::chrono::duration<double,std::milli>(Clock::now()-a).count();};
 auto map=loadMapPlacements(wad,layout,level);PlacedPopulation out;out.batch.map=map.map;out.batch.sourceRecordsKnown=true;for(const auto& record:map.records)out.batch.sourceRecords.push_back({record,map.map.origin});for(const auto& record:map.records)if(record.kind=="Marker")out.batch.markers.push_back({record,coordinates::localToWorld(map.map.origin,record.position)});auto ti=Clock::now();std::unique_ptr<DefinitionIndex> ownIndex;std::unique_ptr<MeshBankIndex> ownBank;if(!sharedIndex){ownIndex=std::make_unique<DefinitionIndex>(names,game);sharedIndex=ownIndex.get();}if(!sharedBank){ownBank=std::make_unique<MeshBankIndex>(graphics,bank);sharedBank=ownBank.get();}DefinitionIndex& index=*sharedIndex;MeshBankIndex& bankIndex=*sharedBank;out.indexMs=ms(ti);std::map<std::string,long> definitions;std::map<uint32_t,size_t> meshes;std::map<std::string,std::string> failures;
 struct PartSet{std::vector<std::pair<size_t,bool>> more;long inner=-1;};std::map<std::string,PartSet> partSets;std::vector<PlacedStaticBatch::Instance> extra;
 auto addMesh=[&](const MeshEntry& e)->long{auto f=meshes.find(e.id);if(f!=meshes.end())return long(f->second);auto mesh=loadStaticMesh(graphics,e);size_t bytes=0;for(const auto& p:mesh.primitives)bytes+=(p.positions.size()+p.normals.size()+p.uv.size()+p.tangents.size())*sizeof(float)+p.indices.size()*sizeof(uint16_t)+p.triangleMaterials.size()*sizeof(uint32_t);
  if(bytes>64*1024*1024-out.batch.geometryBytes)throw std::runtime_error("Placed population geometry budget");out.batch.geometryBytes+=bytes;out.batch.assets.push_back(std::move(mesh));meshes.emplace(e.id,out.batch.assets.size()-1);return long(out.batch.assets.size()-1);};
 std::map<std::string,float> popFades;for(const auto& r:map.records){bool building=r.kind=="Building";if((r.kind!="Object"&&!building)||!r.oriented)continue;++out.considered;long asset=-1;
  auto cached=definitions.find(r.definition);if(cached!=definitions.end())asset=cached->second;else{
   try{auto t0=Clock::now();auto source=building?resolveStaticBuilding(index,bankIndex,r.definition):resolveStaticObject(index,bankIndex,r.definition,bank);out.resolveMs+=ms(t0);if(!building)popFades[r.definition]=objectFadeDistance(source.parameters);auto shared=meshes.find(source.mesh.id);
    if(shared!=meshes.end())asset=long(shared->second);else{auto t1=Clock::now();auto mesh=loadStaticMesh(graphics,source.mesh);out.decodeMs+=ms(t1);size_t bytes=0;for(const auto& p:mesh.primitives)bytes+=(p.positions.size()+p.normals.size()+p.uv.size()+p.tangents.size())*sizeof(float)+p.indices.size()*sizeof(uint16_t)+p.triangleMaterials.size()*sizeof(uint32_t);if(bytes>64*1024*1024-out.batch.geometryBytes)throw std::runtime_error("Placed population geometry budget");out.batch.geometryBytes+=bytes;asset=long(out.batch.assets.size());out.batch.assets.push_back(std::move(mesh));meshes.emplace(source.mesh.id,size_t(asset));}
    if(building){PartSet set;auto list=buildingParts(index,source.definition.payload);std::vector<std::pair<const MeshEntry*,bool>> all;std::vector<MeshEntry> named;bool own=list.empty();
     for(const auto& b:list)try{const MeshEntry& e=bankIndex.get(b.mesh);if(e.id==source.mesh.id)own=true;all.push_back({&e,b.shell});}catch(const std::exception& x){out.parts+=r.definition+" part "+std::to_string(b.mesh)+": "+x.what()+"; ";}
     if(list.empty())for(const auto& n:buildingNamedParts(r.definition))try{named.push_back(meshEntry(graphics,n));}catch(const std::exception& x){out.parts+=n+": "+x.what()+"; ";}
     for(const auto& n:named)all.push_back({&n,false});long shellAsset=-1;
     for(const auto& a:all)try{long id=addMesh(*a.first);if(a.second)shellAsset=id;else if(shellAsset<0&&set.inner<0&&all.size()>1)set.inner=id;if(a.first->id!=source.mesh.id)set.more.push_back({size_t(id),a.second});}catch(const std::exception& x){out.parts+=a.first->name+": "+x.what()+"; ";}
     if(shellAsset<0)set.inner=-1;else if(!own){asset=shellAsset;for(size_t i=0;i<set.more.size();++i)if(set.more[i].second){set.more.erase(set.more.begin()+long(i));break;}} /* the list replaces Graphic (posh house 02) */
     if(!set.more.empty()){out.parts+=r.definition+" +"+std::to_string(set.more.size())+(set.inner>=0?" interior; ":"; ");partSets[r.definition]=set;}}
   }catch(const std::exception& e){failures[r.definition]=e.what();}
   definitions.emplace(r.definition,asset);}
  if(asset<0){out.skipped.emplace_back(r.uid,r.definition);continue;}
  if(out.batch.instances.size()>=4096)throw std::runtime_error("Placed population instance limit");
  out.batch.instances.push_back({r,coordinates::modelPlacement(coordinates::localToWorld(out.batch.map.origin,r.position),r.up,r.forward,appearance,r.scale),size_t(asset),popFades.count(r.definition)?popFades[r.definition]:0.f});
  if(building){auto ps=partSets.find(r.definition);if(ps!=partSets.end()){out.batch.instances.back().inner=ps->second.inner;for(const auto& m:ps->second.more){auto c=out.batch.instances.back();c.asset=m.first;c.inner=m.second?ps->second.inner:-1;extra.push_back(std::move(c));}}}
 }
 for(auto& e:extra)out.batch.instances.push_back(std::move(e)); /* after all placed records, so their indices stay */
 if(out.batch.instances.empty()&&!allowEmpty)throw std::runtime_error("Placed population resolved no instances");
 for(auto& s:out.skipped)s.second+=": "+failures[s.second];return out;
}
inline std::string placedPopulationReport(const PlacedPopulation& p){auto s=placedStaticBatchReport(p.batch);s.pop_back();std::ostringstream o;o<<",\"considered\":"<<p.considered<<",\"index_ms\":"<<p.indexMs<<",\"resolve_ms\":"<<p.resolveMs<<",\"decode_ms\":"<<p.decodeMs<<",\"parts\":"<<placementJsonString(p.parts)<<",\"skipped\":[";for(size_t i=0;i<p.skipped.size();++i){if(i)o<<',';o<<"{\"uid\":"<<placementJsonString(p.skipped[i].first)<<",\"reason\":"<<placementJsonString(p.skipped[i].second)<<'}';}o<<"]}";return s+o.str();}
}
