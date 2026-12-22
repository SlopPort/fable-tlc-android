#pragma once
#include "definition-payload.hpp"
#include <array>
#include <cmath>
#include <cstring>
namespace slopport {
struct EnvironmentLookupPolicy{std::string texture;std::array<uint32_t,4> rows{};};
inline EnvironmentLookupPolicy readEnvironmentLookupPolicy(Input& names,Input& game){
 auto raw=readDefinitionPayload(names,game,"ENVIRONMENT");if(raw.size()<5||raw.size()>65536)throw std::runtime_error("Environment payload size limit");
 const uint8_t prefix[]={1,0,1,0,0};if(std::memcmp(raw.data(),prefix,5))throw std::runtime_error("Unsupported environment prefix");
 struct Field{const char* name;bool floating;};const Field fields[]={
 {"ColourLookupTexture",false},
 {"DiffuseLookupRow",false},
 {"AmbientLookupRow",false},
 {"BacklightLookupRow",false},
 {"ReflectionLookupRow",false},
 {"MistEffectColourLookupRow",false},
 {"FogColourLookupRow",false},
 {"FogAlphaLookupRow",false},
 {"SunColourLookupRow",false},
 {"CloudColourLookupRow",false},
 {"MoonColourLookupRow",false},
 {"StarsColourLookupRow",false},
 {"SunFlareColourLookupRow",false},
 {"LensFlareColourLookupRow",false},
 {"SkyGradientTopLookupRow",false},
 {"SkyGradientTopAlphaLookupRow",false},
 {"SkyGradientBottomLookupRow",false},
 {"SkyGradientBottomAlphaLookupRow",false},
 {"SunlightAttenuatorColourLookupRow",false},
 {"DiffuseClampAngle",true},
 {"SunlightAttenuatorAngleFadeStart",true},
 {"SunlightAttenuatorAngleFadeEnd",true},
 {"WaterColourLookupRow",false},
 {"SeaColourLookupRow",false},
 {"GlowThresholdColourLookupRow",false},
 {"GlowBloomColourLookupRow",false},
 {"SeaTexture",false},
 {"SeaRadius",false},
 {"SeaFlatSectionStart",false},
 {"SeaFlatSectionEnd",false},
 {"DayStartTime",true},
 {"DaySpeed",true},
 {"MistAlphaGraphic",false},
 {"MistAlphaGraphicPC",false},
 {"IceBumpMap",false},
 {"IceBumpMapPC",false},
 {"IceTexture",false},
 {"WaterEdgeAlphaMap",false},
 {"WaterSurfMap",false},
 {"WaterBumpMapPC",false},
 {"WaterBumpMap",false},
 {"WaterBumpMap2",false},
 {"SeaBumpMapPC",false},
 {"SeaBumpMap",false},
 {"SeaBumpMap2",false},
 {"WaterEnvMapOverlayTexture",false},
 {"RainTexture",false},
 {"RainTexturePC",false},
 {"SnowTexture",false},
 {"RainSplashParticle",false},
 {"LightningFadeInDuration",true},
 {"LightningFadeOutDuration",true},
 {"LightningFlashDuration",true},
 {"LightningRainThreshold",true},
 {"LightningTheme",false},
 {"CloudSpeedMultiplier",true},
 {"CloudMaxSpeed",true},
 {"CloudTextureCoordMultiplier",true},
 {"CloudTextureCoordOffset",true},
 {"CloudHeightOffset",true},
 {"WaterLakeMinimumFlowSpeed",true},
 {"WaterLakeMaximumFlowSpeed",true}
 };
 Cursor c{raw,5};EnvironmentLookupPolicy policy;
 for(size_t i=0;i<62;++i){if(c.u32()!=definitionTag(fields[i].name))throw std::runtime_error("Environment field tag/order mismatch");
  if(i==0){for(;;){c.need(1);uint8_t value=raw[c.pos++];if(!value)break;if(policy.texture.size()>=128||!((value>='a'&&value<='z')||(value>='A'&&value<='Z')||(value>='0'&&value<='9')||value=='_'||value=='-'||value=='.'))throw std::runtime_error("Unsafe lighting texture name");policy.texture+=char(value);}if(policy.texture.empty()||policy.texture.find("..")!=std::string::npos)throw std::runtime_error("Invalid lighting texture name");}
  else{auto value=c.u32();if(fields[i].floating){float number;std::memcpy(&number,&value,4);if(!std::isfinite(number))throw std::runtime_error("Nonfinite environment field");}if(i<=4){if(value>1023)throw std::runtime_error("Environment row outside supported bounds");policy.rows[i-1]=value;}}
 }
 if(c.pos!=raw.size())throw std::runtime_error("Trailing environment payload bytes");return policy;
}
}
