#pragma once
#include "definition-payload.hpp"
#include <array>
namespace slopport {
inline constexpr std::array<const char*,8> cutsceneFields={
 "Macro","SkipCond","SetupCond","Lights","LightScene","Sound","Answer0","Answer1"
};
using CutsceneArrays=std::array<std::vector<std::string>,8>;
// Full CCutsceneDef records: tagged vectors of NUL-terminated command strings.
// Tags are verified; donor object offsets are never used as file offsets.
inline CutsceneArrays parseCutscene(const std::vector<uint8_t>& bytes){
 if(bytes.size()<5||bytes.size()>65536)throw std::runtime_error("Cutscene payload size limit");
 const uint8_t prefix[]={1,0,1,0,0};
 bool full=true,emptyDefault=true;for(size_t i=0;i<5;++i){full=full&&bytes[i]==prefix[i];emptyDefault=emptyDefault&&bytes[i]==0;}
 if(!full&&!emptyDefault)throw std::runtime_error("Unsupported cutscene definition prefix");
 Cursor cursor{bytes};cursor.skip(5);CutsceneArrays out;
 for(size_t field=0;field<out.size();++field){
  if(cursor.u32()!=definitionTag(cutsceneFields[field]))throw std::runtime_error("Unexpected cutscene field tag/order");
  const uint32_t count=cursor.u32();
  if(emptyDefault&&count!=0)throw std::runtime_error("Unsupported nonempty default cutscene");
  if(count>4096)throw std::runtime_error("Cutscene command count limit");
  // Every entry needs at least its terminating NUL before any allocation.
  cursor.need(count);out[field].reserve(count);
  for(uint32_t i=0;i<count;++i){
   std::string command;
   for(;;){
    cursor.need(1);const auto c=bytes[cursor.pos++];if(!c)break;
    if(command.size()>=32768)throw std::runtime_error("Cutscene command length limit");
    if(c!='\t'&&(c<32||c>126))throw std::runtime_error("Unsupported cutscene command character");
    command.push_back(char(c));
   }
   out[field].push_back(std::move(command));
  }
 }
 if(cursor.pos!=bytes.size())throw std::runtime_error("Trailing cutscene payload bytes");
 return out;
}
}
