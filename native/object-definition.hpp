#pragma once
#include "definition-payload.hpp"
#include <cmath>
#include <cstring>
#include <iomanip>
#include <sstream>
namespace slopport {
struct ObjectGraphic {uint32_t type,bankIndex;float animStep,renderSizeX;bool additiveAlpha;};
struct ObjectParameters {
 uint16_t referenceTriplets;uint32_t components;ObjectGraphic graphic;
 struct Field {std::string name;uint32_t bits;bool floating,boolean;};
 std::vector<Field> fields;
};
inline float objectFloat(uint32_t bits){float value;std::memcpy(&value,&bits,4);if(!std::isfinite(value))throw std::runtime_error("Nonfinite OBJECT value");return value;}
inline ObjectParameters parseObjectParameters(const std::vector<uint8_t>& raw){
 if(raw.size()>65536)throw std::runtime_error("OBJECT size limit");Cursor c{raw};c.need(5);
 if(raw[0]!=1||raw[1]!=0||raw[2]!=1)throw std::runtime_error("Unsupported OBJECT prefix");
 ObjectParameters out{};out.referenceTriplets=uint16_t(raw[3])|(uint16_t(raw[4])<<8);c.pos=5;
 if(out.referenceTriplets>4096)throw std::runtime_error("OBJECT reference limit");c.skip(size_t(out.referenceTriplets)*12);
 auto tag=[&](const char* name){if(c.u32()!=definitionTag(name))throw std::runtime_error(std::string("OBJECT field order/tag mismatch: ")+name);};
 auto boolean=[&](const char* name){tag(name);c.need(1);auto value=raw[c.pos++];if(value>1)throw std::runtime_error("Noncanonical OBJECT boolean");out.fields.push_back({name,value,false,true});};
 auto scalar=[&](const char* name,bool floating){tag(name);auto bits=c.u32();if(floating)objectFloat(bits);out.fields.push_back({name,bits,floating,false});};
 tag("Components");out.components=c.u32();if(out.components>4096)throw std::runtime_error("OBJECT component limit");c.skip(size_t(out.components)*9);c.skip(4);
 const char* base[]={"AvailableInEditor","GameStatePersisted","LevelLess","IsDrawable","AlwaysFrameUpdate","InMapSearches","StartKillLocked","IsLoadableGlobal","CanComeBetweenCameraAndObservedThing","IsVulnerableToMelee","Damageable","ForceNoSerialise","DrawWeaponTrails","DrawProjectileWeaponTrails","AlwaysIncludeInObjectStrikeScans","DisableOcclusionTesting","DrawAfterWater","ForceRenderedLastFrameOverride","AddToComboMultiplierOnHit","GiveHeroStatChangesOnBeingHit"};for(auto name:base)boolean(name);
 scalar("GroupDef",false);scalar("RenderFadeDistance",true);scalar("PersistenceFlags",false);
 for(auto name:{"Health","MinHealth","MeshHeightOffset","MeshHeight","MeshRadius","ApproxMaxMeshHeight"})scalar(name,true);
 scalar("DefaultScriptName",false);scalar("DefaultScriptData",false);
 tag("Graphic");out.graphic.type=c.u32();out.graphic.bankIndex=c.u32();out.graphic.animStep=objectFloat(c.u32());out.graphic.renderSizeX=objectFloat(c.u32());c.need(1);auto additive=raw[c.pos++];if(additive>1)throw std::runtime_error("Noncanonical OBJECT graphic alpha");out.graphic.additiveAlpha=additive!=0;
 scalar("RotationTime",true);for(auto name:{"Material","FloorMaterial","OnDeathObject","Property","DieOffTimer"})scalar(name,false);
 for(auto name:{"IsFragile","IsClothing","IsSelfIlluminating","UseHighDetailQuadTree","Electrocutable"})boolean(name);
 if(c.pos!=raw.size())throw std::runtime_error("Trailing OBJECT bytes");return out;
}
inline float objectFadeDistance(const ObjectParameters& p){for(const auto& f:p.fields)if(f.name=="RenderFadeDistance")return objectFloat(f.bits);return 0;}
inline std::string objectParametersJson(const ObjectParameters& p){
 std::ostringstream s;s.imbue(std::locale::classic());s<<std::setprecision(9)<<"{\"reference_triplets\":"<<p.referenceTriplets<<",\"components\":"<<p.components;
 for(const auto& f:p.fields){s<<",\""<<f.name<<"\":";if(f.boolean)s<<(f.bits?"true":"false");else if(f.floating)s<<objectFloat(f.bits);else s<<f.bits;}
 const auto& g=p.graphic;s<<",\"Graphic\":{\"type\":"<<g.type<<",\"bank_index\":"<<g.bankIndex<<",\"anim_step\":"<<g.animStep<<",\"render_size_x\":"<<g.renderSizeX<<",\"additive_alpha\":"<<(g.additiveAlpha?"true":"false")<<"}}";return s.str();
}
}
