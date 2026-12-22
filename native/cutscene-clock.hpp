#pragma once
#include <cmath>
#include <stdexcept>
namespace slopport {
// Finite double clock-source contract; deadline stored as binary64 as in caller.
// This models the wait body, not the original GFGetTime implementation.
class CutsceneClockPause {
 double deadline_;bool finished_=false;
public:
 CutsceneClockPause(float seconds,double start):deadline_(start+double(seconds)){
  if(!std::isfinite(seconds)||!std::isfinite(start)||!std::isfinite(deadline_))throw std::runtime_error("Unsupported clock pause input");
 }
 double deadline()const{return deadline_;}
 bool finished()const{return finished_;}
 bool ready(double now){if(finished_)return false;if(!std::isfinite(now))throw std::runtime_error("Unsupported clock reading");if(!(now<deadline_)){finished_=true;return false;}return true;}
 void cancel(){finished_=true;}
};
}
