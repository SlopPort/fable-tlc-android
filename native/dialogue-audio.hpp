#pragma once
// Claude 2026-11-30 (step 33): voice clips for text lines. Formats per FableDecomp docs/formats/AUDIO.md (MIT), checked here:
//  * data/Defs/<bank>snds.bin: u32 count + count x {u32 crc, u32 soundID}, crc = CRC-32 (poly 0xEDB88320, seed 0, no final xor)
//    of "SND_" + text entry name (= definitionTag). Text lines with SpeechBank "Dialogue.lug" -> dialoguesnds.bin + Dialogue.lut.
//  * <Bank>.lut ("LiOnHeAdLHAudioBankCompData"): u32 TocOffset at +0x28; marker "LHAudioBankLookupTable" at TocOffset+44,
//    then {dataSize, maxEntries, count, flag, lookupOffset, 0} and (count-1) x {index, recordSize, offset-from-0x2c};
//    clip 1 is implicit at 0x2c. Clip record = u32 index + 32-byte header + RIFF/WAVE (fmt 0x0069 Xbox IMA ADPCM, mono 22050, block 36).
//  * Xbox IMA ADPCM block (mono): int16 s0, u8 step index, u8 0, 32 bytes nibbles (low first). Output 64 samples: s0 + 63 expansions
//    (the 64th nibble is discarded). diff = ((2*(n&7)+1)*step)>>3.
#include "bigb.hpp"
#include "definition-payload.hpp"
#include <algorithm>
#include <map>
namespace slopport {
struct SoundIndex {std::vector<std::pair<uint32_t,uint32_t>> pairs; /* sorted by crc */
 explicit SoundIndex(const std::vector<uint8_t>& b){Cursor c{b};auto n=c.u32();if(n>200000)throw std::runtime_error("Invalid snds.bin");pairs.reserve(n);for(uint32_t i=0;i<n;++i){auto k=c.u32();auto v=c.u32();pairs.push_back({k,v});}std::sort(pairs.begin(),pairs.end());}
 long find(const std::string& textName)const{uint32_t k=definitionTag("SND_"+textName);auto it=std::lower_bound(pairs.begin(),pairs.end(),std::make_pair(k,0u));return it!=pairs.end()&&it->first==k?long(it->second):-1;}
};
struct VoiceBank {
 Input* in;std::map<uint32_t,std::pair<uint32_t,uint32_t>> clips; // index -> (file offset of record, record size)
 explicit VoiceBank(Input& input):in(&input){auto h=input.read(0,0x2c);if(std::string(h.begin(),h.begin()+8)!="LiOnHeAd")throw std::runtime_error("Expected LiOnHeAd audio bank");
  uint32_t toc;std::memcpy(&toc,h.data()+0x28,4);uint64_t at=uint64_t(toc)+0x2c;auto m=input.read(at,32+24);if(std::string(reinterpret_cast<const char*>(m.data()))!="LHAudioBankLookupTable")throw std::runtime_error("Audio lookup table not found");
  Cursor c{m};c.pos=32;auto dataSize=c.u32();c.u32();auto count=c.u32();if(count==0||count>100000||dataSize!=20+(count-1)*12)throw std::runtime_error("Invalid audio lookup table");
  auto t=input.read(at+32+24,size_t(count-1)*12);Cursor r{t};uint32_t firstSize=0;
  std::vector<std::array<uint32_t,3>> recs;for(uint32_t i=1;i<count;++i){auto idx=r.u32(),sz=r.u32(),off=r.u32();recs.push_back({idx,sz,off});}
  firstSize=recs.empty()?toc:recs.front()[2];clips[1]={0x2c,firstSize};for(auto& e:recs)clips[e[0]]={e[2]+0x2c,e[1]};}
 // Decoded PCM16 mono 22050 Hz.
 std::vector<int16_t> pcm(uint32_t index)const{auto f=clips.find(index);if(f==clips.end())throw std::runtime_error("Voice clip not found");if(f->second.second>8*1024*1024)throw std::runtime_error("Voice clip too large");
  auto b=in->read(f->second.first,f->second.second);uint32_t idx;std::memcpy(&idx,b.data(),4);if(idx!=index)throw std::runtime_error("Voice clip index mismatch");
  size_t p=36;if(b.size()<p+12||std::memcmp(&b[p],"RIFF",4)||std::memcmp(&b[p+8],"WAVE",4))throw std::runtime_error("Voice clip is not RIFF/WAVE");p+=12;
  uint16_t fmt=0,ch=0,align=0;size_t data=0,dataLen=0;
  while(p+8<=b.size()){uint32_t len;std::memcpy(&len,&b[p+4],4);if(!std::memcmp(&b[p],"fmt ",4)&&p+8+16<=b.size()){std::memcpy(&fmt,&b[p+8],2);std::memcpy(&ch,&b[p+10],2);std::memcpy(&align,&b[p+20],2);}
   if(!std::memcmp(&b[p],"data",4)){data=p+8;dataLen=std::min<size_t>(len,b.size()-data);break;}p+=8+len+(len&1);}
  if(fmt!=0x69||ch!=1||align!=36||!data)throw std::runtime_error("Unsupported voice clip format");
  static const int steps[89]={7,8,9,10,11,12,13,14,16,17,19,21,23,25,28,31,34,37,41,45,50,55,60,66,73,80,88,97,107,118,130,143,157,173,190,209,230,253,279,307,337,371,408,449,494,544,598,658,724,796,876,963,1060,1166,1282,1411,1552,1707,1878,2066,2272,2499,2749,3024,3327,3660,4026,4428,4871,5358,5894,6484,7132,7845,8630,9493,10442,11487,12635,13899,15289,16818,18500,20350,22385,24623,27086,29794,32767};
  static const int adj[8]={-1,-1,-1,-1,2,4,6,8};std::vector<int16_t> out;out.reserve(dataLen/36*64);
  for(size_t k=data;k+36<=data+dataLen;k+=36){int s=int16_t(b[k]|(b[k+1]<<8)),si=std::min<int>(88,b[k+2]);out.push_back(int16_t(s));
   for(int n=0;n<63;++n){int nib=(b[k+4+n/2]>>((n&1)*4))&15;int step=steps[si];int diff=((2*(nib&7)+1)*step)>>3;s+=nib&8?-diff:diff;s=std::max(-32768,std::min(32767,s));si=std::max(0,std::min(88,si+adj[nib&7]));out.push_back(int16_t(s));}}
  return out;}
};
}
