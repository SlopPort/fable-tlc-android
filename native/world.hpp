#pragma once
#include "bigb.hpp"
#include <unordered_set>

namespace slopport {
inline std::string worldKey(std::string name) {
 for(char& c:name){if(c=='\\')c='/';else if(c>='A'&&c<='Z')c=char(c-'A'+'a');}
 return name;
}
struct WadEntry {std::string name;uint32_t offset,length;};
inline std::string wadFilename(Cursor& c) {
 uint32_t length=c.u32();if(length>65536)throw std::runtime_error("Oversized WAD filename");c.need(length);
 bool terminated=false;
 for(size_t i=0;i<length;++i){auto value=c.data[c.pos+i];if(!value)terminated=true;else if(terminated||value<32||value>126)throw std::runtime_error("Invalid WAD filename");}
 return c.string(length);
}
inline std::vector<WadEntry> wadIndex(Input& input) {
 auto header=input.read(0,32);Cursor h{header};
 if(h.string(4)!="BBBB"||h.u32()!=115)throw std::runtime_error("Unsupported WAD header");
 h.u32();h.u32();uint32_t align=h.u32(),count=h.u32(),second=h.u32(),footer=h.u32();
 if(count!=second||count>1000000)throw std::runtime_error("WAD entry count mismatch");
 if(!align||(align&(align-1))||footer<32||footer>input.size||input.size-footer>16*1024*1024)throw std::runtime_error("Invalid WAD directory");
 auto bytes=input.read(footer,size_t(input.size-footer));Cursor c{bytes};uint32_t stats=c.u32();
 if(stats>=1000)throw std::runtime_error("Invalid WAD statistics");
 uint64_t tally=0;for(uint32_t i=0;i<stats;++i){c.u32();tally+=c.u32();}
 if(tally!=count)throw std::runtime_error("WAD statistics mismatch");
 std::vector<WadEntry> entries;std::unordered_set<std::string> names;
 for(uint32_t i=0;i<count;++i) {
  if(c.u32()!=42)throw std::runtime_error("Invalid WAD entry marker");
  c.u32();c.u32();uint32_t length=c.u32(),offset=c.u32();c.u32();
  if(offset<32||offset>footer||length>footer-offset||(length&&offset%align))throw std::runtime_error("Invalid WAD payload range");
  auto name=wadFilename(c);c.u32();auto deps=c.u32();
  if(deps>4096)throw std::runtime_error("Too many WAD dependencies");
  for(uint32_t j=0;j<deps;++j)c.lp();auto info=c.u32();c.skip(info);
  if(!names.insert(worldKey(name)).second)throw std::runtime_error("Duplicate WAD filename");
  entries.push_back({std::move(name),offset,length});
 }
 if(c.pos!=bytes.size())throw std::runtime_error("Unexpected WAD footer bytes");
 return entries;
}
inline std::vector<uint8_t> readWadEntry(Input& input,const std::string& name) {
 auto entries=wadIndex(input);auto wanted=worldKey(name);
 for(const auto& e:entries)if(worldKey(e.name)==wanted) {
  if(e.length>8*1024*1024)throw std::runtime_error("WAD entry exceeds read limit");
  return input.read(e.offset,e.length);
 }
 throw std::runtime_error("WAD entry not found");
}
}
