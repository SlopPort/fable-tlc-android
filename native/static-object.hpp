#pragma once
#include "object-definition.hpp"
#include "mesh.hpp"
#include "load-index.hpp"
namespace slopport {
struct StaticObjectSource {DefinitionPayloadRecord definition;ObjectParameters parameters;MeshEntry mesh;};
inline StaticObjectSource resolveStaticObject(Input& names,Input& game,Input& graphics,const std::string& wanted,const std::string& bank){
 if(wanted.empty()||bank.size()>256||bank.compare(0,6,"MBANK_")!=0)throw std::runtime_error("Invalid static object query");
 StaticObjectSource out;out.definition=readNamedDefinitionPayload(names,game,wanted,"OBJECT");out.parameters=parseObjectParameters(out.definition.payload);
 if(out.parameters.graphic.type!=5||!out.parameters.graphic.bankIndex)throw std::runtime_error("Unsupported static OBJECT graphic");
 out.mesh=meshEntryById(graphics,bank,out.parameters.graphic.bankIndex);if(out.mesh.kind!=1&&out.mesh.kind!=5)throw std::runtime_error("Unsupported OBJECT mesh kind "+std::to_string(out.mesh.kind));return out;
}
// Indexed variant (Claude 2026-11-27): same checks/outcome as above, shared indexes.
inline StaticObjectSource resolveStaticObject(DefinitionIndex& definitions,const MeshBankIndex& meshes,const std::string& wanted,const std::string& bank){
 if(wanted.empty()||bank.size()>256||bank.compare(0,6,"MBANK_")!=0)throw std::runtime_error("Invalid static object query");
 StaticObjectSource out;out.definition=definitions.named(wanted,"OBJECT");out.parameters=parseObjectParameters(out.definition.payload);
 if((out.parameters.graphic.type!=5&&out.parameters.graphic.type!=4)||!out.parameters.graphic.bankIndex)throw std::runtime_error("Unsupported static OBJECT graphic type "+std::to_string(out.parameters.graphic.type)+" bank "+std::to_string(out.parameters.graphic.bankIndex)+" components "+std::to_string(out.parameters.components));
 out.mesh=meshes.get(out.parameters.graphic.bankIndex);if(out.mesh.kind!=1&&out.mesh.kind!=5)throw std::runtime_error("Unsupported OBJECT mesh kind "+std::to_string(out.mesh.kind));return out;
}
// Claude 2026-11-27: BUILDING definitions (houses, tavern, shops). Their payload layout before the
// graphic is not decoded; the "Graphic" field is located by its tag (CRC32 of "Graphic") which must
// occur exactly once and be followed by type 5 and a nonzero mesh bank index (same encoding as OBJECT).
// Diagnostic: tag scanning, not a strict BUILDING reader.
inline StaticObjectSource resolveStaticBuilding(DefinitionIndex& definitions,const MeshBankIndex& meshes,const std::string& wanted){
 StaticObjectSource out;out.definition=definitions.named(wanted,"BUILDING");const auto& p=out.definition.payload;const uint32_t tag=definitionTag("Graphic");size_t at=0,hits=0;
 for(size_t i=0;i+12<=p.size();++i){uint32_t v=uint32_t(p[i])|uint32_t(p[i+1])<<8|uint32_t(p[i+2])<<16|uint32_t(p[i+3])<<24;if(v==tag){++hits;at=i;}}
 if(hits!=1)throw std::runtime_error("BUILDING graphic tag not unique");
 auto u=[&](size_t i){return uint32_t(p[i])|uint32_t(p[i+1])<<8|uint32_t(p[i+2])<<16|uint32_t(p[i+3])<<24;};
 out.parameters.graphic.type=u(at+4);out.parameters.graphic.bankIndex=u(at+8);
 if(out.parameters.graphic.type!=5||!out.parameters.graphic.bankIndex)throw std::runtime_error("Unsupported BUILDING graphic");
 out.mesh=meshes.get(out.parameters.graphic.bankIndex);if(out.mesh.kind!=1)throw std::runtime_error("Unsupported BUILDING mesh kind");return out;
}
}
