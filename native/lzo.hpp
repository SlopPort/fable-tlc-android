#pragma once
#include "bigb.hpp"

namespace slopport {
// Own bounded implementation of the standard LZO1X token grammar documented in
// FableDecomp LIONHEAD_LZ.md. Every input, output and back-reference is checked.
inline std::vector<uint8_t> decodeLzo(const std::vector<uint8_t>& src,size_t capacity) {
 if(capacity>4*1024*1024)throw std::runtime_error("LZO output exceeds limit");
 size_t ip=0;std::vector<uint8_t> out;
 auto byte=[&]()->uint32_t {if(ip>=src.size())throw std::runtime_error("Truncated LZO stream");return src[ip++];};
 auto extend=[&](size_t base)->size_t {
  uint32_t next;
  while((next=byte())==0){if(base>capacity||capacity-base<255)throw std::runtime_error("LZO length exceeds output");base+=255;}
  if(base>capacity||next>capacity-base)throw std::runtime_error("LZO length exceeds output");
  return base+next;
 };
 auto literals=[&](size_t count) {
  if(count>src.size()-ip||count>capacity-out.size())throw std::runtime_error("LZO literal overrun");
  out.insert(out.end(),src.begin()+ip,src.begin()+ip+count);ip+=count;
 };
 auto match=[&](size_t distance,size_t count) {
  if(!distance||distance>out.size()||count>capacity-out.size())throw std::runtime_error("Invalid LZO back-reference");
  for(size_t i=0;i<count;++i)out.push_back(out[out.size()-distance]);
 };
 enum class State { Literal, AfterLiteral, Match };
 State state=State::Literal;
 if(src.empty())throw std::runtime_error("Empty LZO stream");
 if(src[0]>17){size_t count=byte()-17;literals(count);state=count<4?State::Match:State::AfterLiteral;}
 for(;;) {
  uint32_t token=byte();
  if(state==State::Literal&&token<16) {
   size_t count=token?token:extend(15);literals(count+3);state=State::AfterLiteral;continue;
  }
  size_t distance,count;
  if(state==State::AfterLiteral&&token<16) {distance=2049+(token>>2)+(byte()<<2);count=3;}
  else if(token>=64) {distance=1+((token>>2)&7)+(byte()<<3);count=(token>>5)+1;}
  else if(token>=32) {
   count=token&31;if(!count)count=extend(31);count+=2;
   uint32_t low=byte(),high=byte();distance=1+((low|(high<<8))>>2);
  } else if(token>=16) {
   count=token&7;if(!count)count=extend(7);count+=2;
   uint32_t low=byte(),high=byte();size_t encoded=((token&8)<<11)+((low|(high<<8))>>2);
   if(!encoded){if(count!=3||ip!=src.size())throw std::runtime_error("Invalid LZO end marker or trailing bytes");return out;}
   distance=encoded+16384;
  } else {distance=1+(token>>2)+(byte()<<2);count=2;}
  match(distance,count);
  size_t tail=src[ip-2]&3;
  if(tail){literals(tail);state=State::Match;}else state=State::Literal;
 }
}

// MipSize0 includes the chunk headers, streams, and three ORIGINAL raw bytes.
// Never zero-pad that tail: several retail textures have nonzero tail bytes.
inline std::vector<uint8_t> decodeFableMip(const std::vector<uint8_t>& region,size_t expected) {
 if(expected<3||expected>4*1024*1024||region.size()<5)throw std::runtime_error("Invalid compressed mip size");
 size_t ip=0,end=region.size()-3;std::vector<uint8_t> out;
 auto take=[&](size_t n)->size_t {if(ip>end||n>end-ip)throw std::runtime_error("Truncated Fable LZO framing");size_t at=ip;ip+=n;return at;};
 while(ip<end) {
  auto at=take(2);uint32_t length=uint32_t(region[at])|(uint32_t(region[at+1])<<8);
  if(length==65535){at=take(4);length=uint32_t(region[at])|(uint32_t(region[at+1])<<8)|(uint32_t(region[at+2])<<16)|(uint32_t(region[at+3])<<24);}
  size_t remaining=expected-3-out.size();
  if(!remaining)throw std::runtime_error("Excess Fable mip chunks");
  if(!length) {at=take(remaining);out.insert(out.end(),region.begin()+at,region.begin()+at+remaining);}
  else {
   at=take(length);std::vector<uint8_t> stream(region.begin()+at,region.begin()+at+length);
   auto raw=decodeLzo(stream,remaining);if(raw.empty())throw std::runtime_error("Empty Fable LZO chunk");out.insert(out.end(),raw.begin(),raw.end());
  }
 }
 if(out.size()!=expected-3)throw std::runtime_error("Fable mip output size mismatch");
 out.insert(out.end(),region.end()-3,region.end());return out;
}
}
