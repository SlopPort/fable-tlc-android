#pragma once
#include <cmath>
#include <stdexcept>
namespace slopport {
// Non-clock GamePause, recovered from 0x00CC89F4..0x00CC8A8A.
// A true advance result requests one sound/timecode pump; script-frame pumping
// is separately enabled by the caller. This does not select a wall-clock frequency.
class CutscenePause {
 float limit_,counter_=0;
 bool initial_=true,finished_=false;
public:
 explicit CutscenePause(float seconds):limit_(seconds*15.f){
  if(!std::isfinite(seconds)||!std::isfinite(limit_)||limit_>16777216.f)
   throw std::runtime_error("Unsupported cutscene pause duration");
 }
 bool needsSkipCheck()const{return !initial_&&!finished_;}
 bool finished()const{return finished_;}
 bool advance(bool skipped){
  if(finished_)return false;
  if(initial_){initial_=false;if(!(counter_<limit_))finished_=true;return true;}
  if(skipped){finished_=true;return false;}
  counter_+=1.f;if(!(counter_<limit_))finished_=true;return true;
 }
};
}
