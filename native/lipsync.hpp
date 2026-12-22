#pragma once
// Claude 2026-11-30 (step 34): lipsync from lang/<Language>/dialogue.big (BIGB v100, bank LIPSYNC_ENGLISH_MAIN, entry Dialogue_<N>,
// N = the .lut soundID). Payload (verified on all 12134 entries: parse ends exactly at the payload end, fps always 43):
//   u32 visemeCount; visemeCount x {u8 id, cstring name ("AH","EE","OH","SZ"...)}; u32 fps (=43 = 22050/512); u32 frames;
//   frames x {u8 n; n x {u8 visemeId, u8 weight 0..255}}.
// The names select the speaker's ANIM_<SET>_PHONEME_<NAME> single-frame pose anims (graphics.big type 9).
#include "bigb.hpp"
#include <unordered_map>
namespace slopport {
struct Lipsync {std::vector<std::string> visemes;uint32_t fps=43;std::vector<std::vector<float>> frames; /* frames[f][viseme] 0..1 */
 /* step 337: 0xa48f10 - the weight goes evenly from this frame to the next one, the last frame stays */
 float weight(float seconds,size_t v)const{if(frames.empty())return 0;float x=std::max(0.f,seconds)*fps;size_t f=std::min(size_t(x),frames.size()-1),g=std::min(f+1,frames.size()-1);float k=x-std::floor(x);return frames[f][v]+(frames[g][v]-frames[f][v])*k;}
 float duration()const{return fps?float(frames.size())/fps:0.f;}};
inline Lipsync parseLipsync(const std::vector<uint8_t>& p){Lipsync l;Cursor c{p};auto nv=c.u32();if(nv>32)throw std::runtime_error("Invalid lipsync visemes");std::vector<uint8_t> ids;
 for(uint32_t v=0;v<nv;++v){c.need(1);ids.push_back(p[c.pos++]);l.visemes.push_back(c.terminated());}
 l.fps=c.u32();auto fr=c.u32();if(!l.fps||l.fps>240||fr>100000)throw std::runtime_error("Invalid lipsync timing");l.frames.assign(fr,std::vector<float>(nv,0.f));
 for(uint32_t f=0;f<fr;++f){c.need(1);uint8_t n=p[c.pos++];c.need(size_t(n)*2);for(uint8_t k=0;k<n;++k){uint8_t id=p[c.pos],w=p[c.pos+1];c.pos+=2;for(size_t v=0;v<ids.size();++v)if(ids[v]==id)l.frames[f][v]=w/255.f;}}
 if(c.pos!=p.size())throw std::runtime_error("Unexpected lipsync bytes");return l;}
struct LipsyncBank {Input* in;std::unordered_map<uint32_t,std::pair<uint32_t,uint32_t>> byId; // entry id (= N) -> offset,length
 LipsyncBank(Input& input,const std::string& bankName):in(&input){auto header=input.read(0,16);Cursor h{header};if(h.string(4)!="BIGB"||h.u32()!=100)throw std::runtime_error("Expected lipsync BIGB v100");auto footer=h.u32(),size=h.u32();if(footer<16||size>1024*1024)throw std::runtime_error("Invalid lipsync directory");
  auto bytes=input.read(footer,size);Cursor d{bytes};auto banks=d.u32();if(banks>16)throw std::runtime_error("Invalid lipsync banks");bool found=false;
  for(uint32_t b=0;b<banks;++b){auto name=d.terminated();d.u32();auto count=d.u32(),offset=d.u32(),length=d.u32();d.u32();if(name!=bankName)continue;found=true;if(count>200000||offset<16||offset>footer||length>footer-offset)throw std::runtime_error("Invalid lipsync bank range");
   auto toc=input.read(offset,length);Cursor c{toc};auto stats=c.u32();if(stats>16)throw std::runtime_error("Invalid lipsync statistics");for(uint32_t j=0;j<stats;++j){c.u32();c.u32();}
   for(uint32_t i=0;i<count;++i){if(c.u32()!=42)throw std::runtime_error("Invalid lipsync marker");auto id=c.u32();c.u32();auto len=c.u32(),off=c.u32();c.u32();c.lp();c.u32();auto deps=c.u32();if(deps>4096)throw std::runtime_error("Too many lipsync dependencies");for(uint32_t j=0;j<deps;++j)c.lp();auto is=c.u32();c.skip(is);
    if(off>footer||len>footer-off)throw std::runtime_error("Invalid lipsync payload range");byId[id]={off,len};}}
  if(!found)throw std::runtime_error("Lipsync bank not found: "+bankName);}
 Lipsync get(uint32_t id)const{auto f=byId.find(id);if(f==byId.end())throw std::runtime_error("Lipsync entry not found");if(f->second.second>1024*1024)throw std::runtime_error("Lipsync entry too large");return parseLipsync(in->read(f->second.first,f->second.second));}
};
}
