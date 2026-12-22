#pragma once
#include "bigb.hpp"
#include <zlib.h>
#include <unordered_map>
namespace slopport {
inline uint32_t definitionTag(const std::string& name){
 uint32_t crc=0;for(unsigned char c:name){crc^=c;for(unsigned i=0;i<8;++i)crc=(crc>>1)^((crc&1)?0xedb88320u:0u);}return crc;
}
struct DefinitionPayloadRecord {std::string name,type;uint32_t globalIndex=0,classIndex=0;std::vector<uint8_t> payload;};
inline DefinitionPayloadRecord readDefinitionRecord(Input& names,Input& game,const std::string& wanted,const std::string& expectedClass,uint32_t index=UINT32_MAX){
 bool byName=!wanted.empty();auto query=[](const std::string& value){if(value.empty()||value.size()>256)throw std::runtime_error("Invalid definition query");for(unsigned char c:value)if(c<32||c>126)throw std::runtime_error("Definition query must be ASCII");};query(expectedClass);if(byName)query(wanted);else if(index==UINT32_MAX)throw std::runtime_error("Invalid definition index");
 if(names.size<20||names.size>8*1024*1024||game.size<17||game.size>64*1024*1024)throw std::runtime_error("Definition file size limit");
 auto bytes=names.read(0,size_t(names.size));Cursor n{bytes};n.u32();if(n.u32()!=0xa8e36c34)throw std::runtime_error("Invalid definition names magic");auto count=n.u32();auto declared=n.u32();if(!count||count>100000||declared!=bytes.size()-16||n.u32())throw std::runtime_error("Invalid definition names header");
 uint32_t selectedRef=0,classRef=0;bool nameFound=false,classFound=false;std::unordered_map<uint32_t,std::string> knownNames;
 for(uint32_t i=0;i<count;++i){auto crc=n.u32();size_t ref=n.pos-20;std::string value;
  for(;;){n.need(1);auto c=bytes[n.pos++];if(!c)break;if(c<32||c>126||value.size()>=65536)throw std::runtime_error("Invalid definition name");value+=char(c);}
  if(definitionTag(value)!=crc)throw std::runtime_error("Definition name CRC mismatch");knownNames.emplace(uint32_t(ref),value);
  if(byName&&value==wanted){if(nameFound)throw std::runtime_error("Duplicate selected name");nameFound=true;selectedRef=uint32_t(ref);}
  if(value==expectedClass){if(classFound)throw std::runtime_error("Duplicate selected class name");classFound=true;classRef=uint32_t(ref);}
 }if(!classFound||(byName&&!nameFound)||n.pos!=bytes.size())throw std::runtime_error("Missing selected name/class or trailing names bytes");
 auto header=game.read(0,13);Cursor h{header};h.skip(1);h.u32();if(header[0]||h.u32()!=0xa8e36c34)throw std::runtime_error("Invalid compiled definitions header");auto entries=h.u32();if(!entries||entries>100000)throw std::runtime_error("Definition count limit");
 if(!byName&&index>=entries)throw std::runtime_error("Definition index outside table");
 auto table=game.read(13,size_t(entries)*12);Cursor t{table};uint32_t selected=0;bool found=false;DefinitionPayloadRecord out;
 for(uint32_t i=0;i<entries;++i){auto type=t.u32(),name=t.u32(),local=t.u32();if(!knownNames.count(type)||(name!=UINT32_MAX&&!knownNames.count(name)))throw std::runtime_error("Invalid definition table name reference");if((byName&&name==selectedRef)||(!byName&&i==index)){if(found)throw std::runtime_error("Ambiguous selected definition");if(type!=classRef)throw std::runtime_error("Selected definition class mismatch");found=true;selected=i;out.name=name==UINT32_MAX?"":knownNames.at(name);out.type=knownNames.at(type);out.globalIndex=i;out.classIndex=local;}}

 if(!found)throw std::runtime_error("Missing selected definition");uint64_t at=13+uint64_t(entries)*12;auto cb=game.read(at,4);Cursor c{cb};auto chunks=c.u32();if(chunks<2||chunks>entries+1)throw std::runtime_error("Definition chunk count limit");
 auto rawTable=game.read(at+4,size_t(chunks)*8+4);Cursor ct{rawTable};uint64_t base=at+8+uint64_t(chunks)*8;game.range(base,0);uint32_t first=ct.u32(),offset=ct.u32();if(first||offset)throw std::runtime_error("Invalid first definition chunk");
 uint32_t selectedFirst=0,selectedEnd=0,selectedOffset=0,selectedStop=0;
 for(uint32_t i=1;i<chunks;++i){auto end=ct.u32(),stop=ct.u32();if(end<=first||end>entries||stop<=offset||stop>game.size-base)throw std::runtime_error("Invalid definition chunk ranges");if(first<=selected&&selected<end){selectedFirst=first;selectedEnd=end;selectedOffset=offset;selectedStop=stop;}first=end;offset=stop;}
 if(first!=entries||offset!=game.size-base||ct.u32()!=offset||!selectedEnd||selectedStop-selectedOffset>1024*1024)throw std::runtime_error("Invalid definition chunk sentinel");
 auto packed=game.read(base+selectedOffset,selectedStop-selectedOffset);std::vector<uint8_t> raw(65537);z_stream stream{};
 stream.next_in=packed.data();stream.avail_in=uInt(packed.size());stream.next_out=raw.data();stream.avail_out=uInt(raw.size());if(inflateInit(&stream)!=Z_OK)throw std::runtime_error("Definition zlib initialization failed");int result=inflate(&stream,Z_FINISH);auto length=stream.total_out;auto consumed=stream.total_in;inflateEnd(&stream);
 if(result!=Z_STREAM_END||consumed!=packed.size()||length>65536)throw std::runtime_error("Invalid or oversized definition zlib stream");raw.resize(size_t(length));
 size_t payloads=selectedEnd-selectedFirst;if(payloads*2>raw.size())throw std::runtime_error("Truncated definition offsets");std::vector<size_t> offsets;offsets.reserve(payloads+1);for(size_t i=0;i<payloads;++i)offsets.push_back(size_t(raw[i*2])|(size_t(raw[i*2+1])<<8));offsets.push_back(raw.size());
 if(offsets[0]!=payloads*2)throw std::runtime_error("Invalid first payload offset");for(size_t i=0;i<payloads;++i)if(offsets[i]>offsets[i+1])throw std::runtime_error("Unordered payload offsets");
 size_t local=selected-selectedFirst,start=offsets[local],end=offsets[local+1];out.payload.assign(raw.begin()+start,raw.begin()+end);return out;
}
inline DefinitionPayloadRecord readNamedDefinitionPayload(Input& names,Input& game,const std::string& name,const std::string& type){if(name.empty())throw std::runtime_error("Missing definition name");return readDefinitionRecord(names,game,name,type);}
inline DefinitionPayloadRecord readIndexedDefinitionPayload(Input& names,Input& game,uint32_t index,const std::string& type){return readDefinitionRecord(names,game,"",type,index);}
inline std::vector<uint8_t> readDefinitionPayload(Input& names,Input& game,const std::string& wanted){return readNamedDefinitionPayload(names,game,wanted,wanted).payload;}
}
