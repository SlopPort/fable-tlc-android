#pragma once
// Claude 2026-11-27: one-pass indexes for bulk map loading.
// readDefinitionRecord()/meshEntryById() re-read and re-validate names.bin, the
// game.bin table and the whole MBANK TOC for every query (~13 s for one map on
// the Huawei). These indexes perform the same structural validation once and
// answer repeated queries with the same results/errors for the same inputs.
#include "definition-payload.hpp"
#include "mesh.hpp"
#include <map>
#include <set>
namespace slopport {
class DefinitionIndex {
 Input& game;
 std::unordered_map<std::string,uint32_t> refByName;std::set<std::string> duplicateNames;std::unordered_map<uint32_t,std::string> nameByRef;
 struct Entry{uint32_t type,name,local;};std::vector<Entry> entries;std::unordered_map<uint32_t,std::vector<uint32_t>> byNameRef;
 struct Chunk{uint32_t first,end,offset,stop;};std::vector<Chunk> chunks;uint64_t base=0;std::map<size_t,std::vector<uint8_t>> inflated;
public:
 DefinitionIndex(Input& names,Input& g):game(g){
  if(names.size<20||names.size>8*1024*1024||game.size<17||game.size>64*1024*1024)throw std::runtime_error("Definition file size limit");
  auto bytes=names.read(0,size_t(names.size));Cursor n{bytes};n.u32();if(n.u32()!=0xa8e36c34)throw std::runtime_error("Invalid definition names magic");
  auto count=n.u32();auto declared=n.u32();if(!count||count>100000||declared!=bytes.size()-16||n.u32())throw std::runtime_error("Invalid definition names header");
  for(uint32_t i=0;i<count;++i){auto crc=n.u32();size_t ref=n.pos-20;std::string value;
   for(;;){n.need(1);auto c=bytes[n.pos++];if(!c)break;if(c<32||c>126||value.size()>=65536)throw std::runtime_error("Invalid definition name");value+=char(c);}
   if(definitionTag(value)!=crc)throw std::runtime_error("Definition name CRC mismatch");
   nameByRef.emplace(uint32_t(ref),value);if(!refByName.emplace(value,uint32_t(ref)).second)duplicateNames.insert(value);
  }
  if(n.pos!=bytes.size())throw std::runtime_error("Missing selected name/class or trailing names bytes");
  auto header=game.read(0,13);Cursor h{header};h.skip(1);h.u32();if(header[0]||h.u32()!=0xa8e36c34)throw std::runtime_error("Invalid compiled definitions header");
  auto total=h.u32();if(!total||total>100000)throw std::runtime_error("Definition count limit");
  auto table=game.read(13,size_t(total)*12);Cursor t{table};entries.reserve(total);
  for(uint32_t i=0;i<total;++i){auto type=t.u32(),name=t.u32(),local=t.u32();if(!nameByRef.count(type)||(name!=UINT32_MAX&&!nameByRef.count(name)))throw std::runtime_error("Invalid definition table name reference");entries.push_back({type,name,local});byNameRef[name].push_back(i);}
  uint64_t at=13+uint64_t(total)*12;auto cb=game.read(at,4);Cursor c{cb};auto count2=c.u32();if(count2<2||count2>total+1)throw std::runtime_error("Definition chunk count limit");
  auto raw=game.read(at+4,size_t(count2)*8+4);Cursor ct{raw};base=at+8+uint64_t(count2)*8;game.range(base,0);
  uint32_t first=ct.u32(),offset=ct.u32();if(first||offset)throw std::runtime_error("Invalid first definition chunk");
  for(uint32_t i=1;i<count2;++i){auto end=ct.u32(),stop=ct.u32();if(end<=first||end>total||stop<=offset||stop>game.size-base)throw std::runtime_error("Invalid definition chunk ranges");chunks.push_back({first,end,offset,stop});first=end;offset=stop;}
  if(first!=total||offset!=game.size-base||ct.u32()!=offset)throw std::runtime_error("Invalid definition chunk sentinel");
 }
 DefinitionPayloadRecord named(const std::string& wanted,const std::string& expectedClass){
  auto query=[](const std::string& value){if(value.empty()||value.size()>256)throw std::runtime_error("Invalid definition query");for(unsigned char c:value)if(c<32||c>126)throw std::runtime_error("Definition query must be ASCII");};
  query(expectedClass);query(wanted);
  if(duplicateNames.count(wanted))throw std::runtime_error("Duplicate selected name");
  if(duplicateNames.count(expectedClass))throw std::runtime_error("Duplicate selected class name");
  auto n=refByName.find(wanted),k=refByName.find(expectedClass);if(n==refByName.end()||k==refByName.end())throw std::runtime_error("Missing selected name/class or trailing names bytes");
  auto list=byNameRef.find(n->second);if(list==byNameRef.end()||list->second.empty())throw std::runtime_error("Missing selected definition");
  if(list->second.size()>1)throw std::runtime_error("Ambiguous selected definition");
  uint32_t selected=list->second[0];if(entries[selected].type!=k->second)throw std::runtime_error("Selected definition class mismatch");
  return extract(selected);
 }
 // Claude 2026-11-30: global index -> type name ("" if out of range), and payload by global index with a class check.
 std::string typeOf(uint32_t index)const{if(index>=entries.size())return "";auto f=nameByRef.find(entries[index].type);return f==nameByRef.end()?"":f->second;}
 DefinitionPayloadRecord indexed(uint32_t index,const std::string& expectedClass){if(typeOf(index)!=expectedClass)throw std::runtime_error("Indexed definition class mismatch");return extract(index);}
private:
 DefinitionPayloadRecord extract(uint32_t selected){const auto& e=entries[selected];
  DefinitionPayloadRecord out;out.name=e.name==UINT32_MAX?std::string():nameByRef.at(e.name);out.type=nameByRef.at(e.type);out.globalIndex=selected;out.classIndex=e.local;
  size_t ci=0;while(ci<chunks.size()&&!(chunks[ci].first<=selected&&selected<chunks[ci].end))++ci;
  if(ci==chunks.size()||chunks[ci].stop-chunks[ci].offset>1024*1024)throw std::runtime_error("Invalid definition chunk sentinel");
  const auto& ch=chunks[ci];auto cached=inflated.find(ci);
  if(cached==inflated.end()){
   auto packed=game.read(base+ch.offset,ch.stop-ch.offset);std::vector<uint8_t> raw(65537);z_stream stream{};
   stream.next_in=packed.data();stream.avail_in=uInt(packed.size());stream.next_out=raw.data();stream.avail_out=uInt(raw.size());
   if(inflateInit(&stream)!=Z_OK)throw std::runtime_error("Definition zlib initialization failed");
   int result=inflate(&stream,Z_FINISH);auto length=stream.total_out;auto consumed=stream.total_in;inflateEnd(&stream);
   if(result!=Z_STREAM_END||consumed!=packed.size()||length>65536)throw std::runtime_error("Invalid or oversized definition zlib stream");
   raw.resize(size_t(length));cached=inflated.emplace(ci,std::move(raw)).first;
  }
  const auto& raw=cached->second;size_t payloads=ch.end-ch.first;if(payloads*2>raw.size())throw std::runtime_error("Truncated definition offsets");
  std::vector<size_t> offsets;offsets.reserve(payloads+1);for(size_t i=0;i<payloads;++i)offsets.push_back(size_t(raw[i*2])|(size_t(raw[i*2+1])<<8));offsets.push_back(raw.size());
  if(offsets[0]!=payloads*2)throw std::runtime_error("Invalid first payload offset");
  for(size_t i=0;i<payloads;++i)if(offsets[i]>offsets[i+1])throw std::runtime_error("Unordered payload offsets");
  size_t local=selected-ch.first;out.payload.assign(raw.begin()+offsets[local],raw.begin()+offsets[local+1]);return out;
 }
public:
};
class MeshBankIndex {
 std::unordered_map<uint32_t,MeshEntry> byId;std::set<uint32_t> ambiguous;
public:
 MeshBankIndex(Input& input,const std::string& wantedBank){
  if(wantedBank.empty()||wantedBank.size()>256)throw std::runtime_error("Invalid mesh query");
  auto header=input.read(0,16);Cursor h{header};if(h.string(4)!="BIGB"||h.u32()!=100)throw std::runtime_error("Expected mesh BIGB v100");
  auto footer=h.u32(),size=h.u32();if(footer<16||size>1024*1024)throw std::runtime_error("Invalid mesh directory");
  auto bytes=input.read(footer,size);Cursor d{bytes};auto banks=d.u32();if(banks>1024)throw std::runtime_error("Too many mesh banks");
  for(uint32_t bank=0;bank<banks;++bank){
   auto name=d.terminated();d.u32();auto count=d.u32(),offset=d.u32(),length=d.u32(),align=d.u32();
   if(count>20000||offset<16||offset>footer||length>footer-offset||length>8*1024*1024||!align||(align&(align-1)))throw std::runtime_error("Invalid mesh bank range");
   if(name.compare(0,6,"MBANK_")!=0||name!=wantedBank)continue;
   auto toc=input.read(offset,length);Cursor c{toc};auto stats=c.u32();
   if(stats==42)c.pos=0;else{if(stats>=1000)throw std::runtime_error("Invalid mesh statistics");uint64_t sum=0;for(uint32_t j=0;j<stats;++j){c.u32();sum+=c.u32();}if(sum!=count)throw std::runtime_error("Mesh count mismatch");}
   for(uint32_t i=0;i<count;++i){
    if(c.u32()!=42)throw std::runtime_error("Invalid mesh marker");
    auto id=c.u32(),kind=c.u32(),payloadLength=c.u32(),payload=c.u32();c.u32();auto entryName=c.lp();c.u32();auto deps=c.u32();
    if(deps>4096)throw std::runtime_error("Too many mesh dependencies");for(uint32_t j=0;j<deps;++j)c.lp();auto infoSize=c.u32();c.need(infoSize);
    if(payload<16||payload>footer||payloadLength>footer-payload)throw std::runtime_error("Invalid mesh payload range");
    MeshEntry e{entryName,id,kind,payload,payloadLength,std::vector<uint8_t>(toc.begin()+c.pos,toc.begin()+c.pos+infoSize)};
    if(!byId.emplace(id,std::move(e)).second)ambiguous.insert(id);c.skip(infoSize);
   }
   if(c.pos!=toc.size())throw std::runtime_error("Unexpected mesh TOC bytes");
  }
  if(d.pos!=bytes.size())throw std::runtime_error("Mesh directory mismatch or entry not found");
 }
 template<class F> void each(F f)const{for(const auto& kv:byId)f(kv.second);} /* step 148 */
 const MeshEntry& get(uint32_t id)const{if(ambiguous.count(id))throw std::runtime_error("Ambiguous mesh name");auto f=byId.find(id);if(f==byId.end())throw std::runtime_error("Mesh directory mismatch or entry not found");return f->second;}
};
}
