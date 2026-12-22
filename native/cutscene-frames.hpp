#pragma once
#include <cstdint>
#include <climits>
#include <string>
#include <stdexcept>
namespace slopport {
inline int32_t cutsceneInteger(const std::string& token){
 if(token.size()>32768)throw std::runtime_error("Cutscene integer token limit");
 for(unsigned char c:token)if(c!='\t'&&(c<32||c>126))throw std::runtime_error("Unsupported cutscene integer character");
 uint32_t value=0;bool negative=false;
 for(unsigned char c:token){if(c=='.')break;if(c=='-')negative=true;else if(c>='0'&&c<='9')value=value*10u+uint32_t(c-'0');}
 if(negative)value=0u-value;
 return value<=uint32_t(INT32_MAX)?int32_t(value):-1-int32_t(UINT32_MAX-value);
}
// DoScriptFrame: no mandatory initial pump for nonpositive counts and no local skip poll.
// A true advance requests one sound/timecode pump; script pumping is caller-controlled.
class CutsceneFrames {
 int32_t remaining_;
public:
 explicit CutsceneFrames(const std::string& token):remaining_(token.empty()?1:cutsceneInteger(token)){if(remaining_<0)remaining_=0;}
 bool finished()const{return remaining_==0;}
 int32_t remaining()const{return remaining_;}
 bool advance(){if(!remaining_)return false;--remaining_;return true;}
};
}
