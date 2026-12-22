#pragma once
#include "definition-payload.hpp"
#include <array>
namespace slopport {
struct EnginePolicy{uint8_t primitiveAlphaRef,localDetailAlphaRef;};
inline EnginePolicy readEnginePolicy(Input& names,Input& game){
 auto raw=readDefinitionPayload(names,game,"ENGINE");
 size_t start=0,end=raw.size();if(end-start!=141)throw std::runtime_error("Unsupported ENGINE payload length");const std::array<uint8_t,5> prefix{1,0,1,0,0};for(size_t i=0;i<5;++i)if(raw[start+i]!=prefix[i])throw std::runtime_error("Unsupported ENGINE prefix");
 const char* fields[]={"LODErrorTolerance","CharacterLODErrorTolerance","LODErrorFactor","SeaHeight","LocalDetailBooleanAlphaDefaultAlphaRef","DefaultPrimitiveAlphaRef","GamePrimitiveDefaultFadeStart","GamePrimitiveDefaultFadeRangeRatio","LocalDetailDefaultFadeStart","LocalDetailDefaultFadeRangeRatio","TestStaticMesh","TestAnimatedMesh","TestAnim","TestGraphic","FOV_2D","InvalidTextureStandin","InvalidThemeStandin"};
 Cursor field{raw,start+5};uint32_t detail=0,primitive=0;
 for(unsigned i=0;i<17;++i){if(field.u32()!=definitionTag(fields[i]))throw std::runtime_error("ENGINE field tag/order mismatch");auto value=field.u32();if(i==4)detail=value;if(i==5)primitive=value;}
 if(primitive>255||detail>255||field.pos!=end)throw std::runtime_error("ENGINE alpha reference outside byte range");return {uint8_t(primitive),uint8_t(detail)};
}
}
