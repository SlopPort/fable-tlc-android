#pragma once
// Claude 2026-11-30 (step 32): game text from lang/<Language>/text.big (BIGB v100, one bank TEXT_<LANG>_MAIN).
// TOC: u32 stat count, then {u32 type, u32 n} pairs (type 0 = line, 1 = group, 2 = [NarratorList]); then per entry the usual
// BIGB record {42, id, type, length, offset, crc, lp name, u32, deps, info}. Payloads:
//  * type 0 (line): UTF-16LE text, 0-terminated, then lp source file ("ScriptDialogue.lug"), lp speaker/voice ("AM1", "AF2",
//    "LEV1GRD1", "NONE"...), lp identifier.
//  * type 1 (group): u32 count + count u32 line ids (variants, e.g. TEXT_AI_OPINION_ACT_GREET_TO_HERO_ASBOY: 36 lines, 3 per voice).
// Text is game content read from the user's own install at run time (nothing is copied into the repository).
#include "bigb.hpp"
#include <unordered_map>
namespace slopport {
struct TextLine {uint32_t id=0;std::string name,speaker,text;};
struct TextBank {
 struct Entry{uint32_t id,type,length,offset;std::string name;};
 Input* in=nullptr;std::vector<Entry> entries;std::unordered_map<std::string,size_t> byName;std::unordered_map<uint32_t,size_t> byId;
 explicit TextBank(Input& input):in(&input){
  auto header=input.read(0,16);Cursor h{header};if(h.string(4)!="BIGB"||h.u32()!=100)throw std::runtime_error("Expected text BIGB v100");auto footer=h.u32(),size=h.u32();if(footer<16||size>1024*1024)throw std::runtime_error("Invalid text directory");
  auto bytes=input.read(footer,size);Cursor d{bytes};auto banks=d.u32();if(banks<1||banks>16)throw std::runtime_error("Invalid text bank count");
  d.terminated();d.u32();auto count=d.u32(),offset=d.u32(),length=d.u32();d.u32();if(count>200000||offset<16||offset>footer||length>footer-offset)throw std::runtime_error("Invalid text bank range");
  auto toc=input.read(offset,length);Cursor c{toc};auto stats=c.u32();if(stats>16)throw std::runtime_error("Invalid text statistics");for(uint32_t j=0;j<stats;++j){c.u32();c.u32();}
  entries.reserve(count);
  for(uint32_t i=0;i<count;++i){if(c.u32()!=42)throw std::runtime_error("Invalid text marker");Entry e;e.id=c.u32();e.type=c.u32();e.length=c.u32();e.offset=c.u32();c.u32();e.name=c.lp();c.u32();auto deps=c.u32();if(deps>4096)throw std::runtime_error("Too many text dependencies");for(uint32_t j=0;j<deps;++j)c.lp();auto is=c.u32();c.skip(is);
   if(e.offset<16||e.offset>footer||e.length>footer-e.offset)throw std::runtime_error("Invalid text payload range");byName.emplace(e.name,entries.size());byId.emplace(e.id,entries.size());entries.push_back(std::move(e));}}
 static void utf8(std::string& o,uint32_t c){if(c<0x80)o+=char(c);else if(c<0x800){o+=char(0xC0|c>>6);o+=char(0x80|(c&63));}else if(c<0x10000){o+=char(0xE0|c>>12);o+=char(0x80|((c>>6)&63));o+=char(0x80|(c&63));}else{o+=char(0xF0|c>>18);o+=char(0x80|((c>>12)&63));o+=char(0x80|((c>>6)&63));o+=char(0x80|(c&63));}}
 TextLine line(const Entry& e)const{if(e.type!=0)throw std::runtime_error("Not a text line: "+e.name);auto p=in->read(e.offset,e.length);TextLine t;t.id=e.id;t.name=e.name;size_t k=0;
  while(k+1<p.size()){uint32_t v=p[k]|(p[k+1]<<8);k+=2;if(!v)break;if(v>=0xD800&&v<0xDC00&&k+1<p.size()){uint32_t lo=p[k]|(p[k+1]<<8);if(lo>=0xDC00&&lo<0xE000){k+=2;v=0x10000+((v-0xD800)<<10)+(lo-0xDC00);}}utf8(t.text,v);}
  Cursor q{p};q.pos=k;try{q.lp();t.speaker=q.lp();}catch(const std::exception&){}return t;}
 // A line name gives one line; a group name gives all its variants.
 std::vector<TextLine> lines(const std::string& name)const{auto f=byName.find(name);if(f==byName.end())throw std::runtime_error("Text not found: "+name);const auto& e=entries[f->second];
  if(e.type==0)return {line(e)};if(e.type!=1)throw std::runtime_error("Unsupported text entry: "+name);auto p=in->read(e.offset,e.length);Cursor q{p};auto n=q.u32();if(n>4096)throw std::runtime_error("Text group too large");
  std::vector<TextLine> out;for(uint32_t i=0;i<n;++i){auto id=q.u32();auto g=byId.find(id);if(g!=byId.end()&&entries[g->second].type==0)out.push_back(line(entries[g->second]));}return out;}
};
}
