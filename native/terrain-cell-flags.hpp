#pragma once
#include <cstdint>
namespace slopport {
// Current serialized21-byte/version7 cell, already read by0x8275B0.
// Low bits are copied literally; nonzero is not a substitute for bit0.
inline uint8_t terrainCellFlags(const uint8_t* cell,uint8_t previous=8){
 uint8_t result=uint8_t((previous&0xe1u)|((cell[15]&1u)<<1)|((cell[16]&1u)<<3)|((cell[19]&1u)<<2)|((cell[20]&1u)<<4));
 if(result&2)result|=8;return result;
}
}
