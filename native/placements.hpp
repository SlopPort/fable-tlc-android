#pragma once
#include "coordinates.hpp"
#include <charconv>
#include <cstdlib>
#include <iomanip>
#include <map>
#include <sstream>
#include <string>
#include <unordered_set>
#include <vector>
namespace slopport {
struct PlacementRecord {
 std::string uid,kind,section,definition,script,physics;
 coordinates::Vec3 position{},up{},forward{};
 float scale=1;bool oriented=false,scaleExplicit=false,doorOpen=false; /* step 440: CTCDoor Open TRUE */
 bool scriptedCamera=false,cameraUnsupported=false;std::map<std::string,std::string> cameraFields;std::map<std::string,std::string> splineFields; /* step 144: CTCCameraPointScriptedSpline fields */
};
inline std::string placementTrim(const std::string& s){size_t a=s.find_first_not_of(" \t\r");if(a==std::string::npos)return {};return s.substr(a,s.find_last_not_of(" \t\r")-a+1);}
inline std::string placementString(std::string s){if(s.size()>4096)throw std::runtime_error("Placement string limit");if(!s.empty()&&(s.front()=='"'||s.back()=='"')){if(s.size()<2||s.front()!='"'||s.back()!='"')throw std::runtime_error("Unbalanced placement string");s=s.substr(1,s.size()-2);}return s;}
inline float placementFloat(const std::string& s){
 size_t i=0;if(i<s.size()&&(s[i]=='+'||s[i]=='-'))++i;bool digit=false;while(i<s.size()&&s[i]>='0'&&s[i]<='9'){digit=true;++i;}if(i<s.size()&&s[i]=='.'){++i;while(i<s.size()&&s[i]>='0'&&s[i]<='9'){digit=true;++i;}}if(!digit)throw std::runtime_error("Invalid placement number");
 if(i<s.size()&&(s[i]=='e'||s[i]=='E')){++i;if(i<s.size()&&(s[i]=='+'||s[i]=='-'))++i;size_t start=i;while(i<s.size()&&s[i]>='0'&&s[i]<='9')++i;if(i==start)throw std::runtime_error("Invalid placement exponent");}if(i!=s.size())throw std::runtime_error("Invalid placement number suffix");
 char* end=nullptr;float value=std::strtof(s.c_str(),&end);if(end!=s.c_str()+s.size()||!std::isfinite(value))throw std::runtime_error("Non-finite placement number");return value;
}
inline bool placementPhysics(const std::string& s){return s=="CTCPhysicsStandard"||s=="CTCPhysicsNavigator"||s=="CTCPhysicsLight";}
inline std::vector<PlacementRecord> parsePlacements(const std::vector<uint8_t>& bytes){
 if(bytes.empty()||bytes.size()>8*1024*1024)throw std::runtime_error("Placement source limit");std::string clean;clean.reserve(bytes.size());for(auto c:bytes){if(c>126)throw std::runtime_error("Placement source must be ASCII text");if(c<32&&c!=10&&c!=13&&c!=9)continue;clean.push_back(char(c));} /* step 221: Greatwood_3.tng has one stray 0x16 byte in a GameTextDefName; control bytes are dropped */
 std::istringstream input(clean);std::string raw,section;std::vector<std::string> components;std::vector<PlacementRecord> out;std::unordered_set<std::string> uids;std::map<std::string,std::string> fields;bool version=false,inSection=false,inThing=false;PlacementRecord record;
 auto prefix=[](const std::string& s,const char* p){return s.compare(0,std::char_traits<char>::length(p),p)==0;};
 auto field=[&](const std::string& key)->const std::string&{auto found=fields.find(key);if(found==fields.end())throw std::runtime_error("Missing placement field: "+key);return found->second;};
 while(std::getline(input,raw)){
  if(raw.size()>32768)throw std::runtime_error("Placement line limit");auto line=placementTrim(raw);if(line.empty()||prefix(line,"//"))continue;
  if(!version){if(line!="Version 2;")throw std::runtime_error("Unsupported placement version");version=true;continue;}
  if(line.back()!=';')throw std::runtime_error("Placement statement missing semicolon");line.pop_back();line=placementTrim(line);
  if(prefix(line,"XXXSectionStart ")){if(inSection||inThing)throw std::runtime_error("Nested placement section");section=placementString(placementTrim(line.substr(16)));if(section.empty())throw std::runtime_error("Empty placement section");inSection=true;continue;}
  if(line=="XXXSectionEnd"){if(!inSection||inThing)throw std::runtime_error("Unbalanced placement section");inSection=false;continue;}
  if(prefix(line,"NewThing ")){if(!inSection||inThing||out.size()>=20000)throw std::runtime_error("Invalid placement Thing boundary");record=PlacementRecord{};record.kind=placementString(placementTrim(line.substr(9)));record.section=section;if(record.kind.empty())throw std::runtime_error("Missing placement kind");fields.clear();inThing=true;continue;}
  if(line=="EndThing"){
   if(!inThing||!components.empty()||record.physics.empty())throw std::runtime_error("Unbalanced or unsupported placement Thing");auto uid=field("UID");uint64_t value=0;auto parsed=std::from_chars(uid.data(),uid.data()+uid.size(),value);if(uid.empty()||uid[0]<'0'||uid[0]>'9'||parsed.ec!=std::errc{}||parsed.ptr!=uid.data()+uid.size())throw std::runtime_error("Invalid placement UID");record.uid=std::to_string(value);if(!uids.insert(record.uid).second)throw std::runtime_error("Duplicate placement UID");record.definition=placementString(field("DefinitionType"));record.script=placementString(field("ScriptName"));if(record.definition.empty())throw std::runtime_error("Empty placement definition");
   unsigned orientation=0;for(unsigned axis=0;axis<3;++axis){std::string suffix(1,"XYZ"[axis]);record.position[axis]=placementFloat(field("Position"+suffix));for(const char* direction:{"Up","Forward"}){auto found=fields.find(std::string("RHSet")+direction+suffix);if(found!=fields.end()){++orientation;auto& target=direction[0]=='U'?record.up:record.forward;target[axis]=placementFloat(found->second);}}}if(orientation!=0&&orientation!=6)throw std::runtime_error("Partial placement orientation");record.oriented=orientation==6;auto scale=fields.find("ObjectScale");if(scale!=fields.end()){record.scale=placementFloat(scale->second);record.scaleExplicit=true;}
   out.push_back(std::move(record));inThing=false;continue;
  }
  if(!inThing)throw std::runtime_error("Statement outside placement Thing");
  if(prefix(line,"StartCTC")){if(components.size()>=32)throw std::runtime_error("Placement component depth limit");auto component=placementString(line.substr(5));if(placementPhysics(component)){if(!record.physics.empty())throw std::runtime_error("Multiple placement physics components");record.physics=component;}if(component=="CTCCameraPointScripted"){if(record.scriptedCamera)record.cameraUnsupported=true;record.scriptedCamera=true;}components.push_back(component);continue;}
  if(prefix(line,"EndCTC")){if(components.empty()||components.back()!=line.substr(3))throw std::runtime_error("Unbalanced placement component");components.pop_back();continue;}
  auto split=line.find_first_of(" \t");if(split==std::string::npos)throw std::runtime_error("Invalid placement field");auto key=line.substr(0,split),value=placementTrim(line.substr(split));
  if(!components.empty()&&components.back()=="CTCCameraPointScriptedSpline"&&record.splineFields.size()<512)record.splineFields.emplace(key,value);
  if(!components.empty()&&components.back()=="CTCCameraPointScripted"){if(record.cameraFields.size()>=128||!record.cameraFields.emplace(key,value).second)record.cameraUnsupported=true;}
  if(key=="Open"&&value=="TRUE"&&!components.empty()&&components.back()=="CTCDoor")record.doorOpen=true;
  bool identity=key=="UID"||key=="DefinitionType"||key=="ScriptName"||key=="ObjectScale";
  bool transform=key=="PositionX"||key=="PositionY"||key=="PositionZ"||prefix(key,"RHSetUp")||prefix(key,"RHSetForward");
  if((identity&&components.empty())||(transform&&(components.empty()||placementPhysics(components.back())))){auto inserted=fields.emplace(key,value);if(!inserted.second&&!(key=="ScriptName"&&inserted.first->second==value))throw std::runtime_error("Conflicting or duplicate placement field: "+key);}
 }
 if(!version||inThing||inSection||!components.empty())throw std::runtime_error("Truncated placement source");return out;
}
inline std::string placementJsonString(const std::string& s){std::string out="\"";for(char c:s){if(c=='"'||c=='\\')out+='\\';if(static_cast<unsigned char>(c)<32)throw std::runtime_error("Control in placement string");out+=c;}return out+'"';}
inline std::string placementsReport(const std::vector<PlacementRecord>& records){
 std::ostringstream out;out<<std::setprecision(9)<<std::showpoint<<"{\"entities\":[";bool first=true;for(const auto& r:records){if(!first)out<<',';first=false;out<<"{\"uid\":"<<placementJsonString(r.uid)<<",\"kind\":"<<placementJsonString(r.kind)<<",\"section\":"<<placementJsonString(r.section)<<",\"definition\":"<<placementJsonString(r.definition)<<",\"script\":"<<placementJsonString(r.script)<<",\"physics\":"<<placementJsonString(r.physics);auto vector=[&](const char* name,const coordinates::Vec3& v){out<<",\""<<name<<"\":["<<v[0]<<','<<v[1]<<','<<v[2]<<']';};vector("position",r.position);if(r.oriented){vector("up",r.up);vector("forward",r.forward);}out<<",\"oriented\":"<<(r.oriented?"true":"false")<<",\"scale\":"<<r.scale<<",\"scale_explicit\":"<<(r.scaleExplicit?"true":"false")<<'}';}out<<"]}";return out.str();
}
inline std::vector<float> placementMatrices(const std::vector<PlacementRecord>& records,const coordinates::Vec3& origin,float appearance){
 coordinates::finite(origin);coordinates::finite(appearance);std::vector<float> out;for(const auto& r:records)if(r.oriented){auto matrix=coordinates::modelPlacement(coordinates::localToWorld(origin,r.position),r.up,r.forward,appearance,r.scale);out.insert(out.end(),matrix.begin(),matrix.end());}return out;
}
}
