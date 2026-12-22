#pragma once
// Claude 2026-11-28: world time-of-day lighting (Fable ENVIRONMENT + ENVIRONMENT_THEME_DAY + lighting_colours.tga).
// Recovered layout (FableDecomp ghidra_out/def_schema.json, verified on retail ENVIRONMENT_OAKVALE: 1968/1968 bytes):
//  ENVIRONMENT (CEnvironmentDef): prefix 01 00 01 00 00, then 62 x (u32 tag + value); field 0 = cstring texture,
//   others 4 bytes. Rows used: 1 Diffuse, 2 Ambient, 3 Backlight, 6 FogColour, 8 SunColour, 16 SkyGradientBottom.
//  ENVIRONMENT_THEME_DAY (CEnvironmentThemeDaySetDef): prefix, u32 tag + u32 themeCount, themeCount x CEnvironmentThemeDef
//   (34 fields: TimeOfDay f32 hours, MoonLit u8, FogStartZ, FogEndZ, ... = 269 bytes), then 9 x (tag + 4 bytes):
//   SunTilt, SunRotate, SunHeight, MoonTilt, MoonRotate, MoonHeight, ColourLookupColumn, EditorColour, FishWeightMult.
//  Theme i uses table column ColourLookupColumn + i (Oakvale: 36..42, hours 0,4,5,12,16,20,21); colours are interpolated
//  between neighbouring themes by hour (wrapping past midnight).
#include "definition-payload.hpp"
#include "lighting-lookup.hpp"
#include <cmath>
#include <cstring>
namespace slopport {
struct WorldTheme {float hour=0,fogStart=0,fogEnd=0;bool moonLit=false;uint32_t sky0=0,sky1=0;float skyBlend=0;}; // sky0/1: textures.big ids (SkyTexture0/1, Claude 2026-11-29)
struct WorldLighting {
 LightingLookup table;std::array<uint32_t,10> rows{}; // diffuse, ambient, backlight, fog, sun, skyBottom, skyTop, cloud, skyTopAlpha, skyBottomAlpha (Claude 2026-11-29)
 std::vector<WorldTheme> themes;uint32_t column=0;std::string themeName;float sunTilt=0,sunRotate=0,sunHeight=0;
 struct Sample {std::array<float,3> diffuse,ambient,backlight,fog,sun,sky,skyTop,cloud;float skyTopAlpha=0,skyBottomAlpha=0;std::array<uint32_t,4> skyTex{};std::array<float,4> skyWeight{};float fogStart,fogEnd;std::array<float,3> sunDir;};
 std::array<float,3> colour(uint32_t row,uint32_t col)const{size_t i=(size_t(rows[row])*table.width+col)*4;return {table.rgba[i]/255.f,table.rgba[i+1]/255.f,table.rgba[i+2]/255.f};}
 Sample at(float hour)const{
  hour=std::fmod(hour,24.f);if(hour<0)hour+=24;size_t n=themes.size(),a=n-1;for(size_t i=0;i<n;++i)if(themes[i].hour<=hour)a=i;size_t b=(a+1)%n;
  float h0=themes[a].hour,h1=themes[b].hour;if(h1<=h0)h1+=24;float h=hour<h0?hour+24:hour;float k=h1>h0?(h-h0)/(h1-h0):0;k=std::min(1.f,std::max(0.f,k));
  Sample s;auto mix=[&](uint32_t row){auto x=colour(row,column+uint32_t(a)),y=colour(row,column+uint32_t(b));return std::array<float,3>{x[0]+(y[0]-x[0])*k,x[1]+(y[1]-x[1])*k,x[2]+(y[2]-x[2])*k};};
  s.diffuse=mix(0);s.ambient=mix(1);s.backlight=mix(2);s.fog=mix(3);s.sun=mix(4);s.sky=mix(5);s.skyTop=mix(6);s.cloud=mix(7);s.skyTopAlpha=mix(8)[0];s.skyBottomAlpha=mix(9)[0];
  {const auto& A=themes[a];const auto& B=themes[b];float ba=A.sky1?A.skyBlend:0.f,bb=B.sky1?B.skyBlend:0.f;s.skyTex={A.sky0,A.sky1,B.sky0,B.sky1};s.skyWeight={(1-k)*(1-ba),(1-k)*ba,k*(1-bb),k*bb};}
  s.fogStart=themes[a].fogStart+(themes[b].fogStart-themes[a].fogStart)*k;s.fogEnd=themes[a].fogEnd+(themes[b].fogEnd-themes[a].fogEnd)*k;
  // Sun direction (approximation, not the engine formula): azimuth from SunRotate (turns), elevation follows the day arc 6h..18h.
  float day=(hour-6.f)/12.f;float el=std::sin(3.14159265f*std::min(1.f,std::max(0.f,day)));el=0.25f+0.75f*el;float az=6.2831853f*(sunRotate+day*0.5f);
  float ce=std::cos(el*1.2f),se=std::sin(el*1.2f);s.sunDir={std::cos(az)*ce,std::sin(az)*ce,se};return s;}
};
inline WorldLighting loadWorldLighting(Input& names,Input& game,const std::vector<uint8_t>& tga,const std::string& themeSet){
 WorldLighting w;auto env=readDefinitionPayload(names,game,"ENVIRONMENT");if(env.size()<5||env.size()>65536)throw std::runtime_error("Environment payload size");
 size_t at=5;std::vector<uint32_t> values(62);auto u32=[](const std::vector<uint8_t>& p,size_t& pos){if(pos+4>p.size())throw std::runtime_error("Truncated lighting definition");uint32_t v;std::memcpy(&v,p.data()+pos,4);pos+=4;return v;};
 for(size_t i=0;i<62;++i){u32(env,at);if(i==0){while(at<env.size()&&env[at])++at;++at;}else values[i]=u32(env,at);}
 if(at!=env.size())throw std::runtime_error("Unexpected ENVIRONMENT layout");
 w.table=decodeLightingLookup(tga);const size_t pick[10]={1,2,3,6,8,16,14,9,15,17};for(size_t i=0;i<10;++i){w.rows[i]=values[pick[i]];if(w.rows[i]>=w.table.height)throw std::runtime_error("Lighting row outside table");}
 // Claude 2026-11-29: "REGION_*" selects the theme set through CRegionDef.EnvironmentTheme (tag CRC32("EnvironmentTheme")=0x4a59983b,
 // u32 global definition index; verified REGION_OAK_VALE -> 2355 ENVIRONMENT_OAKVALE, REGION_OAK_VALE_INTRO -> 2346 ENVIRONMENT_THEME1).
 std::vector<uint8_t> set;if(themeSet.rfind("REGION_",0)==0){auto reg=readNamedDefinitionPayload(names,game,themeSet,"REGION").payload;uint32_t idx=UINT32_MAX;
  for(size_t p=5;p+8<=reg.size();++p){uint32_t tag;std::memcpy(&tag,reg.data()+p,4);if(tag==definitionTag("EnvironmentTheme")){std::memcpy(&idx,reg.data()+p+4,4);break;}}
  if(idx==UINT32_MAX)throw std::runtime_error("Region has no EnvironmentTheme");auto rec=readIndexedDefinitionPayload(names,game,idx,"ENVIRONMENT_THEME_DAY");set=rec.payload;w.themeName=rec.name;}
 else{set=readNamedDefinitionPayload(names,game,themeSet,"ENVIRONMENT_THEME_DAY").payload;w.themeName=themeSet;}at=5;u32(set,at);auto count=u32(set,at);if(!count||count>64)throw std::runtime_error("Theme count");
 for(uint32_t i=0;i<count;++i){size_t s=at;if(s+269>set.size())throw std::runtime_error("Truncated environment theme");WorldTheme t;float f;std::memcpy(&f,set.data()+s+4,4);t.hour=f;t.moonLit=set[s+12]!=0;std::memcpy(&t.fogStart,set.data()+s+17,4);std::memcpy(&t.fogEnd,set.data()+s+25,4);std::memcpy(&t.sky0,set.data()+s+33,4);std::memcpy(&t.sky1,set.data()+s+41,4);std::memcpy(&t.skyBlend,set.data()+s+49,4);if(!std::isfinite(t.skyBlend))t.skyBlend=0;
  if(!std::isfinite(t.hour)||t.hour<0||t.hour>=24||(i&&t.hour<w.themes.back().hour))throw std::runtime_error("Invalid theme hour");w.themes.push_back(t);at+=269;}
 float tail[9];for(int i=0;i<9;++i){u32(set,at);uint32_t v=u32(set,at);std::memcpy(&tail[i],&v,4);if(i==6)w.column=v;}
 if(at!=set.size())throw std::runtime_error("Unexpected theme set layout");w.sunTilt=tail[0];w.sunRotate=tail[1];w.sunHeight=tail[2];
 if(w.column+count>w.table.width)throw std::runtime_error("Theme columns outside lighting table");return w;
}
}
