#pragma once
#include "placements.hpp"
namespace slopport {
struct ScriptedCameraPoint {
 // FOV, TransitionTime, CoordBase, AxisUp, AxisFwd, LookDirection,
 // LookDirectionEnd, StartPos, EndPos, local parent position, map origin,
 // world parent position, parent Up and parent Forward:38 binary32 values.
 std::array<float,38> values{};unsigned flags=0;
};
inline coordinates::Vec3 cameraCoord(const std::string& value){
 const std::string prefix="C3DCoordF(";if(value.compare(0,prefix.size(),prefix)!=0||value.back()!=')')throw std::runtime_error("Invalid camera coordinate syntax");
 auto body=value.substr(prefix.size(),value.size()-prefix.size()-1);coordinates::Vec3 out{};size_t start=0;
 for(size_t i=0;i<3;++i){auto end=body.find(',',start);if((i<2&&end==std::string::npos)||(i==2&&end!=std::string::npos))throw std::runtime_error("Camera coordinate arity");out[i]=placementFloat(placementTrim(body.substr(start,end==std::string::npos?end:end-start)));start=end+1;}return out;
}
inline ScriptedCameraPoint decodeScriptedCameraPoint(const PlacementRecord& record,const coordinates::Vec3& origin){
 if(!record.scriptedCamera||!record.oriented||record.cameraUnsupported)throw std::runtime_error("Supported oriented scripted camera source required");
 const auto& fields=record.cameraFields;if(fields.size()!=25)throw std::runtime_error("Unsupported scripted camera field schema");
 auto field=[&](const std::string& name)->const std::string&{auto it=fields.find(name);if(it==fields.end())throw std::runtime_error("Missing scripted camera field: "+name);return it->second;};
 ScriptedCameraPoint point;size_t index=0;
 for(const char* name:{"CutInto","CutOutOf","TestAngleBeforeActivation","SelfTerminate","HeroIsSubject","IsCoordBaseRelativeToParent","UsingRelativeCoords","UsingRelativeOrientation"}){const auto& value=field(name);if(value!="TRUE"&&value!="FALSE")throw std::runtime_error("Invalid camera Boolean");if(value=="TRUE")point.flags|=1u<<index;++index;}
 point.values[0]=placementFloat(field("FOV"));point.values[1]=placementFloat(field("TransitionTime"));index=2;
 for(const char* name:{"CoordBase","CoordAxisUp","CoordAxisFwd"}){auto vector=cameraCoord(field(name));for(float value:vector)point.values[index++]=value;}
 for(const char* name:{"LookDirection","LookDirectionEnd","StartPos","EndPos"})for(char axis:std::string("XYZ"))point.values[index++]=placementFloat(field(std::string(name)+"."+axis));
 for(const auto& vector:{record.position,origin,coordinates::localToWorld(origin,record.position),record.up,record.forward})for(float value:vector)point.values[index++]=value;
 if(index!=38)throw std::runtime_error("Camera field layout");return point;
}
}
