#pragma once
#include <cstdint>

namespace slopport {
// Retail BA17BE selector. Runtime flags include shadow eligibility; they are not
// material feature bits. Returning a mode does not establish renderer support.
inline constexpr uint32_t materialMode(uint32_t features,uint32_t runtimeFlags){
 if(!(features&1u))return 1;
 const uint32_t remaining=features&~1u;
 if(runtimeFlags&0x200u){
  if(runtimeFlags&0x10u)return ((features&4u)|0x30u)>>2;
  return remaining==2u||remaining==6u?11u:remaining==4u?10u:9u;
 }
 return remaining==2u||remaining==6u?8u:remaining==4u?7u:4u;
}
}
