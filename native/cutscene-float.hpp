#pragma once
#include <cmath>
#include <cstdint>
#include <cstring>
#include <limits>
#include <stdexcept>
#include <string>
namespace slopport {
namespace cutscene_float53 {
// 53-bit significand arithmetic with x87's extended exponent range.
// Normalizing operands avoids accidental binary64 exponent overflow on ARM.
struct Number {double m=0;int e=0;};
inline Number invalid(){return {-std::numeric_limits<double>::quiet_NaN(),0};}
inline Number normalize(double value,int exponent=0){
 if(!std::isfinite(value)||value==0)return {value,0};
 int shift=0;const double mantissa=std::frexp(value,&shift);exponent+=shift;
 if(exponent>16384)return {std::copysign(std::numeric_limits<double>::infinity(),value),0};
 return {mantissa,exponent};
}
inline Number multiply10(Number value){if(!std::isfinite(value.m))return value;volatile double product=value.m*10.0;return normalize(product,value.e);}
inline Number add(Number a,Number b){
 if(std::isnan(a.m))return a;if(std::isnan(b.m))return b;
 if(std::isinf(a.m)&&std::isinf(b.m)&&std::signbit(a.m)!=std::signbit(b.m))return invalid();
 if(std::isinf(a.m))return a;if(std::isinf(b.m))return b;
 if(a.m==0&&b.m==0)return normalize(a.m+b.m);
 if(a.m==0)return b;if(b.m==0)return a;
 const int exponent=a.e>b.e?a.e:b.e;
 const double left=a.e-exponent < -1075?std::copysign(0.0,a.m):std::ldexp(a.m,a.e-exponent);
 const double right=b.e-exponent < -1075?std::copysign(0.0,b.m):std::ldexp(b.m,b.e-exponent);
 volatile double sum=left+right;return normalize(sum,exponent);
}
inline Number divide(Number value,float denominator){
 if(std::isnan(value.m))return value;
 if(std::isinf(denominator))return std::isinf(value.m)?invalid():Number{std::copysign(0.0,value.m),0};
 if(std::isinf(value.m)||value.m==0)return value;
 const auto divisor=normalize(double(denominator));volatile double quotient=value.m/divisor.m;return normalize(quotient,value.e-divisor.e);
}
inline uint64_t roundRight(uint64_t value,int shift){
 if(shift>=64)return 0;if(shift<=0)return value;
 const uint64_t rounded=value>>shift,remainder=value&((uint64_t(1)<<shift)-1),half=uint64_t(1)<<(shift-1);
 return rounded+uint64_t(remainder>half||(remainder==half&&(rounded&1)));
}
inline uint32_t bits(Number value){
 const uint32_t sign=std::signbit(value.m)?0x80000000u:0u;
 if(std::isnan(value.m))return sign|0x7fc00000u;if(std::isinf(value.m))return sign|0x7f800000u;if(value.m==0)return sign;
 uint64_t raw;std::memcpy(&raw,&value.m,8);const uint64_t significand=(raw&0xfffffffffffffu)|(uint64_t(1)<<52);
 int exponent=value.e-1;if(exponent>127)return sign|0x7f800000u;
 if(exponent>=-126){uint64_t rounded=roundRight(significand,29);if(rounded==(uint64_t(1)<<24)){rounded>>=1;++exponent;}if(exponent>127)return sign|0x7f800000u;return sign|(uint32_t(exponent+127)<<23)|(uint32_t(rounded)&0x7fffffu);}
 return sign|uint32_t(roundRight(significand,-(value.e+96)));
}
}
inline float cutsceneFloat53(const std::string& token){
 if(token.size()>32768)throw std::runtime_error("Cutscene float token limit");
 for(unsigned char c:token)if(c!='\t'&&(c<32||c>126))throw std::runtime_error("Unsupported cutscene float character");
 using namespace cutscene_float53;Number integer,fraction;float denominator=1;bool fractional=false,negative=false;
 for(unsigned char c:token){
  if(c=='-'){negative=true;continue;}if(c=='.'){fractional=true;continue;}
  const auto digit=normalize(double(int(c)-int('0')));
  if(!fractional)integer=add(multiply10(integer),digit);
  else{fraction=add(multiply10(fraction),digit);denominator=float(double(denominator)*10.0);}
 }
 uint32_t raw=bits(add(integer,divide(fraction,denominator)));if(negative)raw^=0x80000000u;float out;std::memcpy(&out,&raw,4);return out;
}
}
