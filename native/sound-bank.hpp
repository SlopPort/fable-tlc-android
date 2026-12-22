#pragma once
// Claude 2026-11-30 (step 37): sound-effect banks data/Sound/*.lug. Layout per FableDecomp docs/formats/AUDIO.md part B (MIT), checked here:
//  "LiOnHeAd" then blocks {char[32] name, u32 size, payload}: LHFileSegmentBankInfo, LHAudioWaveData (RIFFs back to back),
//  LHAudioBankSampleTable (u16 count, u16 ?, count x 652-byte records: +260 id, +264 waveId, +268 riffSize, +272 riffOffset),
//  LHAudioBankCriteiaInfo (u32 n, n x {u32 len, tag, u32 k, k x u32 sample id}) — e.g. "SI_HERO_CHILD;SE_FOOTSTEP;MATERIAL_GRASS".
// Clips: Xbox IMA ADPCM 0x0069 (mono/stereo, block 36*ch: per channel 4-byte header, then 4-byte nibble words interleaved per
// channel; 64 samples per channel per block = header sample + 63 nibbles) or PCM16 0x0001. Output is interleaved PCM16.
#include "bigb.hpp"
#include <map>
#include <cstring>
#include <unordered_map>
#include <algorithm>
namespace slopport {
struct SoundClip {uint32_t rate=0;uint16_t channels=0;std::vector<int16_t> pcm;};
inline SoundClip decodeRiff(const std::vector<uint8_t>& b){
 if(b.size()<12||std::memcmp(b.data(),"RIFF",4)||std::memcmp(b.data()+8,"WAVE",4))throw std::runtime_error("Sound clip is not RIFF/WAVE");
 size_t p=12,data=0,dataLen=0;uint16_t fmt=0,ch=0,align=0,bits=0;uint32_t rate=0;
 while(p+8<=b.size()){uint32_t len;std::memcpy(&len,&b[p+4],4);
  if(!std::memcmp(&b[p],"fmt ",4)&&p+8+16<=b.size()){std::memcpy(&fmt,&b[p+8],2);std::memcpy(&ch,&b[p+10],2);std::memcpy(&rate,&b[p+12],4);std::memcpy(&align,&b[p+20],2);std::memcpy(&bits,&b[p+22],2);}
  if(!std::memcmp(&b[p],"data",4)){data=p+8;dataLen=std::min<size_t>(len,b.size()-data);break;}p+=8+size_t(len)+(len&1);}
 if(!data||ch<1||ch>2||rate<8000||rate>48000)throw std::runtime_error("Unsupported sound clip");SoundClip c;c.rate=rate;c.channels=ch;
 if(fmt==1&&bits==16){c.pcm.resize(dataLen/2);std::memcpy(c.pcm.data(),&b[data],c.pcm.size()*2);return c;}
 if(fmt!=0x69||align!=36*ch)throw std::runtime_error("Unsupported sound codec");
 static const int steps[89]={7,8,9,10,11,12,13,14,16,17,19,21,23,25,28,31,34,37,41,45,50,55,60,66,73,80,88,97,107,118,130,143,157,173,190,209,230,253,279,307,337,371,408,449,494,544,598,658,724,796,876,963,1060,1166,1282,1411,1552,1707,1878,2066,2272,2499,2749,3024,3327,3660,4026,4428,4871,5358,5894,6484,7132,7845,8630,9493,10442,11487,12635,13899,15289,16818,18500,20350,22385,24623,27086,29794,32767};
 static const int adj[8]={-1,-1,-1,-1,2,4,6,8};const size_t blk=36*size_t(ch);c.pcm.reserve(dataLen/blk*64*ch);std::vector<int16_t> tmp(64*size_t(ch));
 for(size_t k=data;k+blk<=data+dataLen;k+=blk){
  for(int cc=0;cc<ch;++cc){const uint8_t* h=&b[k+4*size_t(cc)];int s=int16_t(h[0]|(h[1]<<8)),si=std::min<int>(88,h[2]);tmp[size_t(cc)]=int16_t(s);
   for(int n=0;n<63;++n){size_t word=size_t(n/8),inWord=size_t(n%8);const uint8_t* wp=&b[k+4*size_t(ch)+(word*size_t(ch)+size_t(cc))*4];int nib=(wp[inWord/2]>>((inWord&1)*4))&15;
    int step=steps[si];int diff=((2*(nib&7)+1)*step)>>3;s+=nib&8?-diff:diff;s=std::max(-32768,std::min(32767,s));si=std::max(0,std::min(88,si+adj[nib&7]));tmp[size_t(n+1)*ch+size_t(cc)]=int16_t(s);}}
  c.pcm.insert(c.pcm.end(),tmp.begin(),tmp.end());}
 return c;}
struct SoundBank {Input* in;uint64_t wave=0,waveSize=0;std::map<uint32_t,std::pair<uint32_t,uint32_t>> samples; /* id -> riffOffset, riffSize */std::unordered_map<std::string,std::vector<uint32_t>> tags;
 explicit SoundBank(Input& input):in(&input){auto h=input.read(0,8);if(std::string(h.begin(),h.end())!="LiOnHeAd")throw std::runtime_error("Expected LiOnHeAd sound bank");uint64_t p=8;
  while(p+36<=input.size){auto bh=input.read(p,36);std::string name(reinterpret_cast<const char*>(bh.data()),strnlen(reinterpret_cast<const char*>(bh.data()),32));uint32_t size;std::memcpy(&size,bh.data()+32,4);uint64_t at=p+36;input.range(at,size);
   if(name=="LHAudioWaveData"){wave=at;waveSize=size;}
   else if(name=="LHAudioBankSampleTable"){auto t=input.read(at,size);if(t.size()<4)throw std::runtime_error("Invalid sample table");uint16_t n;std::memcpy(&n,t.data(),2);if(4+size_t(n)*652>t.size())throw std::runtime_error("Truncated sample table");
    for(uint16_t i=0;i<n;++i){const uint8_t* r=t.data()+4+size_t(i)*652;uint32_t id,rs,ro;std::memcpy(&id,r+260,4);std::memcpy(&rs,r+268,4);std::memcpy(&ro,r+272,4);if(rs)samples[id]={ro,rs};}}
   else if(name=="LHAudioBankCriteiaInfo"){auto t=input.read(at,size);Cursor c{t};auto n=c.u32();if(n>100000)throw std::runtime_error("Invalid criteria");for(uint32_t i=0;i<n;++i){auto tag=c.lp();auto k=c.u32();if(k>4096)throw std::runtime_error("Invalid criteria list");auto& v=tags[tag];for(uint32_t j=0;j<k;++j)v.push_back(c.u32());}}
   p=at+size;}
  if(!wave)throw std::runtime_error("Sound bank has no wave data");}
 SoundClip clip(uint32_t id)const{auto f=samples.find(id);if(f==samples.end())throw std::runtime_error("Sound sample not found");if(uint64_t(f->second.first)+f->second.second>waveSize||f->second.second>16*1024*1024)throw std::runtime_error("Invalid sound sample range");
  return decodeRiff(in->read(wave+f->second.first,f->second.second));}
};
}
