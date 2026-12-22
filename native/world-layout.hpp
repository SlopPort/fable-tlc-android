#pragma once
#include "world.hpp"
#include "placements.hpp"
#include <set>
namespace slopport {
struct WorldMapRecord {uint32_t id=0,uid=0;std::string level,script;coordinates::Vec3 origin{};bool sea=false,proximity=false;};
struct WorldRegionRecord {uint32_t id=0;std::string name;std::vector<std::string> contains,sees;};
struct WorldLayout {uint32_t mapUidCount=0,thingManagerUidCount=0;std::vector<std::string> initialQuests;std::vector<WorldMapRecord> maps;std::vector<WorldRegionRecord> regions;};
inline uint32_t layoutUInt(const std::string& s){uint32_t value=0;auto result=std::from_chars(s.data(),s.data()+s.size(),value);if(s.empty()||s.front()<'0'||s.front()>'9'||result.ec!=std::errc{}||result.ptr!=s.data()+s.size())throw std::runtime_error("Invalid WLD unsigned value");return value;}
inline std::string layoutLevelKey(std::string name){
 name=worldKey(placementString(name));if(name.compare(0,12,"data/levels/")==0)name.erase(0,12);if(name.empty()||name.front()=='/'||name.find(':')!=std::string::npos||name.size()>4096||name.size()<5||name.substr(name.size()-4)!=".lev")throw std::runtime_error("Expected relative WLD level path");
 size_t begin=0;while(begin<name.size()){size_t end=name.find('/',begin);if(end==std::string::npos)end=name.size();auto part=name.substr(begin,end-begin);if(part.empty()||part=="."||part=="..")throw std::runtime_error("Invalid WLD level path segment");begin=end+1;}return name;
}
inline WorldLayout parseWorldLayout(const std::vector<uint8_t>& bytes){
 if(bytes.empty()||bytes.size()>4*1024*1024)throw std::runtime_error("WLD source limit");for(auto c:bytes)if((c<32&&c!='\n'&&c!='\r'&&c!='\t')||c>126)throw std::runtime_error("WLD must be ASCII text");
 WorldLayout out;std::istringstream input(std::string(bytes.begin(),bytes.end()));std::string raw;unsigned block=0;bool quests=false,questSeen=false;uint32_t id=0;std::map<std::string,std::string> fields,root;std::vector<std::string> contains,sees;std::set<uint32_t> mapIds,mapUids,regionIds;std::set<std::string> levelKeys,regionNames;
 auto prefix=[](const std::string& s,const char* p){return s.compare(0,std::char_traits<char>::length(p),p)==0;};
 auto field=[&](const char* key)->const std::string&{auto found=fields.find(key);if(found==fields.end())throw std::runtime_error(std::string("Missing WLD field: ")+key);return found->second;};
 auto boolean=[](const std::string& s){if(s=="TRUE")return true;if(s=="FALSE")return false;throw std::runtime_error("Invalid WLD boolean");};
 while(std::getline(input,raw)){
  if(raw.size()>32768)throw std::runtime_error("WLD line limit");auto line=placementTrim(raw);if(line.empty()||prefix(line,"//"))continue;if(line.back()!=';')throw std::runtime_error("WLD statement missing semicolon");line.pop_back();line=placementTrim(line);
  if(line=="START_INITIAL_QUESTS"){if(block||quests||questSeen)throw std::runtime_error("Invalid WLD quest boundary");quests=true;questSeen=true;continue;}
  if(line=="END_INITIAL_QUESTS"){if(!quests)throw std::runtime_error("Unbalanced WLD quests");quests=false;continue;}
  if(quests){if(out.initialQuests.size()>=1024||line.empty()||line.size()>4096)throw std::runtime_error("WLD initial quest limit");for(char c:line)if(!((c>='A'&&c<='Z')||(c>='a'&&c<='z')||(c>='0'&&c<='9')||c=='_'))throw std::runtime_error("Invalid WLD initial quest name");out.initialQuests.push_back(line);continue;}
  if(prefix(line,"NewMap ")||prefix(line,"NewRegion ")){if(block)throw std::runtime_error("Nested WLD block");block=prefix(line,"NewMap ")?1:2;id=layoutUInt(placementTrim(line.substr(block==1?7:10)));fields.clear();contains.clear();sees.clear();continue;}
  if(line=="EndMap"||line=="EndRegion"){
   if(block!=(line=="EndMap"?1u:2u))throw std::runtime_error("Mismatched WLD block");
   if(block==1){WorldMapRecord m;m.id=id;m.uid=layoutUInt(field("MapUID"));m.origin={placementFloat(field("MapX")),placementFloat(field("MapY")),0};m.level=placementString(field("LevelName"));m.script=placementString(field("LevelScriptName"));m.sea=boolean(field("IsSea"));m.proximity=boolean(field("LoadedOnPlayerProximity"));auto key=layoutLevelKey(m.level);if(out.maps.size()>=4096||!mapIds.insert(m.id).second||!mapUids.insert(m.uid).second||!levelKeys.insert(key).second)throw std::runtime_error("Duplicate or excessive WLD map");out.maps.push_back(std::move(m));}
   else {WorldRegionRecord r;r.id=id;r.name=placementString(field("RegionName"));r.contains=std::move(contains);r.sees=std::move(sees);if(r.name.empty()||out.regions.size()>=4096||!regionIds.insert(r.id).second||!regionNames.insert(worldKey(r.name)).second)throw std::runtime_error("Duplicate or excessive WLD region");out.regions.push_back(std::move(r));}block=0;continue;
  }
  auto split=line.find_first_of(" \t");auto key=line.substr(0,split);std::string value=split==std::string::npos?"":placementTrim(line.substr(split));
  if(!block){if((key!="MapUIDCount"&&key!="ThingManagerUIDCount")||!root.emplace(key,value).second)throw std::runtime_error("Unsupported or duplicate WLD header field");layoutUInt(value);continue;}
  if(block==2&&(key=="ContainsMap"||key=="SeesMap")){auto path=placementString(value);layoutLevelKey(path);auto& list=key=="ContainsMap"?contains:sees;if(list.size()>=4096)throw std::runtime_error("WLD reference limit");for(const auto& old:list)if(layoutLevelKey(old)==layoutLevelKey(path))throw std::runtime_error("Duplicate WLD region reference");list.push_back(path);continue;}
  bool retained=block==1||key=="RegionName";if(retained){if(block==1&&key!="MapX"&&key!="MapY"&&key!="LevelName"&&key!="LevelScriptName"&&key!="MapUID"&&key!="IsSea"&&key!="LoadedOnPlayerProximity")throw std::runtime_error("Unsupported WLD map field");if(!fields.emplace(key,value).second)throw std::runtime_error("Duplicate WLD field");}
 }
 if(block||quests||out.maps.empty()||root.size()!=2)throw std::runtime_error("Incomplete WLD source");out.mapUidCount=layoutUInt(root.at("MapUIDCount"));out.thingManagerUidCount=layoutUInt(root.at("ThingManagerUIDCount"));
 for(const auto& r:out.regions)for(const auto* list:{&r.contains,&r.sees})for(const auto& level:*list)if(!levelKeys.count(layoutLevelKey(level)))throw std::runtime_error("WLD region references missing map");return out;
}
inline const WorldMapRecord& worldLayoutMap(const WorldLayout& layout,const std::string& query){auto key=layoutLevelKey(query);for(const auto& map:layout.maps)if(layoutLevelKey(map.level)==key)return map;throw std::runtime_error("WLD map not found");}
inline std::string worldLayoutReport(const WorldLayout& layout){
 std::ostringstream out;out<<std::setprecision(9)<<std::showpoint<<"{\"map_uid_count\":"<<layout.mapUidCount<<",\"thing_manager_uid_count\":"<<layout.thingManagerUidCount;auto list=[&](const std::vector<std::string>& values){out<<'[';for(size_t i=0;i<values.size();++i){if(i)out<<',';out<<placementJsonString(values[i]);}out<<']';};out<<",\"initial_quests\":";list(layout.initialQuests);out<<",\"maps\":[";for(size_t i=0;i<layout.maps.size();++i){if(i)out<<',';auto& m=layout.maps[i];out<<"{\"id\":"<<m.id<<",\"uid\":"<<m.uid<<",\"level\":"<<placementJsonString(m.level)<<",\"script\":"<<placementJsonString(m.script)<<",\"origin\":["<<m.origin[0]<<','<<m.origin[1]<<','<<m.origin[2]<<"],\"sea\":"<<(m.sea?"true":"false")<<",\"proximity\":"<<(m.proximity?"true":"false")<<'}';}out<<"],\"regions\":[";for(size_t i=0;i<layout.regions.size();++i){if(i)out<<',';auto& r=layout.regions[i];out<<"{\"id\":"<<r.id<<",\"name\":"<<placementJsonString(r.name)<<",\"contains\":";list(r.contains);out<<",\"sees\":";list(r.sees);out<<'}';}out<<"]}";return out.str();
}
}
