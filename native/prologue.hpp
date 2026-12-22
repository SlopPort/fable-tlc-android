#pragma once
#include <cstdint>
#include <vector>
#include <stdexcept>

namespace slopport {
// Recovered boundary of NOVI_LiveFather (Q_NewOakValeIntro): parent byte +0x52.
// Gate at 0x00DB878A; commit at 0x00DB891E, after the initial cutscene calls.
// Engine scheduling, dialogue execution and cancellation are outside this contract.
struct FatherIntroResult {bool needsIntro;uint8_t flagAfter;bool needsIntroAfter;};
inline FatherIntroResult fatherIntroBoundary(uint8_t flag,bool reachedCommitBoundary) {
 const bool needsIntro=flag==0;
 if(needsIntro&&reachedCommitBoundary)flag=1;
 return {needsIntro,flag,flag==0};
}
struct FatherIntroFrame {uint32_t step;uint8_t before;bool reached;FatherIntroResult result;};
inline std::vector<FatherIntroFrame> replayFatherIntro(uint8_t initial,const std::vector<uint8_t>& inputs) {
 if(inputs.size()>4096)throw std::runtime_error("Replay exceeds 4096 events");
 for(uint8_t input:inputs)if(input>1)throw std::runtime_error("Unknown father replay input");
 std::vector<FatherIntroFrame> trace;trace.reserve(inputs.size());
 uint8_t state=initial;
 for(size_t i=0;i<inputs.size();++i) {
  const auto result=fatherIntroBoundary(state,inputs[i]!=0);
  trace.push_back({uint32_t(i),state,inputs[i]!=0,result});state=result.flagAfter;
 }
 return trace;
}
}
