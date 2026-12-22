#pragma once
#include "cutscene-float.hpp"
namespace slopport {
struct ScriptedCameraConfig {int32_t duration=0;float fovTurns=0;};
// float32 * signed32 has at most56 significant bits. Represent the product
// exactly, round its significand to the selected retail x87 precision, then
// emulate the truncating int64 CRT conversion and its low32 return value.
inline int32_t cameraDuration(float transition,int32_t frequency,unsigned precision){
 if(!std::isfinite(transition)||(precision!=53&&precision!=64))throw std::runtime_error("Unsupported camera duration input");
 uint32_t raw;std::memcpy(&raw,&transition,4);const unsigned exponent=(raw>>23)&255;
 uint64_t significand=(raw&0x7fffff)|(exponent?0x800000:0);
 const bool negative=((raw>>31)!=0)^(frequency<0);
 const uint64_t ticks=frequency<0?uint64_t(-int64_t(frequency)):uint64_t(frequency);
 significand*=ticks;int shift=exponent?int(exponent)-150:-149;
 if(!significand)return 0;
 unsigned width=0;for(uint64_t n=significand;n;n>>=1)++width;
 if(width>precision){const unsigned drop=width-precision;significand=cutscene_float53::roundRight(significand,drop);shift+=int(drop);}
 uint64_t integer=0;
 if(shift>=0){if(shift>=64||significand>(uint64_t(0x8000000000000000ull)>>shift))return 0;integer=significand<<shift;}
 else if(shift>-64)integer=significand>>(-shift);
 if(integer>0x8000000000000000ull||(!negative&&integer==0x8000000000000000ull))return 0;
 const uint32_t word=negative?uint32_t(0u-uint32_t(integer)):uint32_t(integer);int32_t result;std::memcpy(&result,&word,4);return result;
}
inline ScriptedCameraConfig cameraConfig(float sourceFov,float transition,float overrideFov,int32_t frequency,unsigned precision=53){
 if(!std::isfinite(sourceFov))throw std::runtime_error("Nonfinite source camera FOV");
 const float chosen=overrideFov>0&&overrideFov<180?overrideFov:sourceFov;
 return {cameraDuration(transition,frequency,precision),float(double(chosen)*double(0.00277777784503996372222900390625f))};
}
}
