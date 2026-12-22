#pragma once
#include "coordinates.hpp"
#include <cstdint>
#include <algorithm>

namespace slopport {
// Port policy, not a recovered retail physics scheduler. Integer phase represents
// nanoseconds * 60 so the 1/60 s step does not accumulate timestamp rounding.
class Simulation {
 uint64_t last_=0,phase_=0;
 bool anchored_=false;
 coordinates::Vec3 previous_{},current_{};
 uint64_t ticks_=0,dropped_=0,clamped_=0;
 unsigned steps_=0;
public:
 static constexpr uint64_t frequency=60,second=1000000000,maxDelta=250000000;
 static constexpr unsigned maxSteps=8;
 void resetClock() {anchored_=false;phase_=0;steps_=0;previous_=current_;}
 void frame(uint64_t now) {
  if(anchored_&&now<last_)throw std::runtime_error("Simulation timestamp moved backwards");
  steps_=0;
  if(!anchored_){anchored_=true;last_=now;return;}
  const uint64_t elapsed=now-last_;last_=now;
  const uint64_t accepted=std::min(elapsed,maxDelta);
  // Diagnostic counters saturate rather than wrapping after repeated large gaps.
  const uint64_t loss=elapsed-accepted;
  clamped_+=std::min(loss,UINT64_MAX-clamped_);
  phase_+=accepted*frequency;
  const uint64_t available=phase_/second;
  steps_=unsigned(std::min<uint64_t>(available,maxSteps));
  dropped_+=std::min(available-steps_,UINT64_MAX-dropped_);
  phase_%=second;
  for(unsigned i=0;i<steps_;++i){
   previous_=current_;
   // Synthetic motion in world units/s. Gameplay/physics will own this update later.
   constexpr coordinates::Vec3 velocity{3,-1.5f,0.75f};
   for(size_t axis=0;axis<3;++axis)current_[axis]+=velocity[axis]*(1.0f/60.0f);
   ++ticks_;
  }
 }
 std::array<double,8> snapshot() const {
  return {double(ticks_),current_[0],current_[1],current_[2],double(phase_)/second,double(steps_),double(dropped_),double(clamped_)};
 }
 coordinates::Vec3 interpolated() const {
  const float alpha=float(double(phase_)/second);coordinates::Vec3 result{};
  for(size_t i=0;i<3;++i)result[i]=previous_[i]+(current_[i]-previous_[i])*alpha;
  return result;
 }
};
}
