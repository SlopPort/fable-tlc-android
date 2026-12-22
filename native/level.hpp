#pragma once
#include "bigb.hpp"
#include <sstream>
#include <unordered_set>

namespace slopport {
struct LevelLayout {uint32_t width,height;size_t gridOffset;};
inline std::string inspectLevel(const std::vector<uint8_t>& data,LevelLayout* layout=nullptr) {
 if(data.size()<47||data.size()>8*1024*1024)throw std::runtime_error("LEV size outside limits");
 auto need=[&](uint64_t offset,uint64_t size){if(offset>data.size()||size>data.size()-offset)throw std::runtime_error("LEV range outside file");};
 auto u32=[&](uint64_t offset)->uint32_t{need(offset,4);return uint32_t(data[offset])|(uint32_t(data[offset+1])<<8)|(uint32_t(data[offset+2])<<16)|(uint32_t(data[offset+3])<<24);};
 auto quote=[](const std::string& value){std::string out="\"";for(char c:value){if(c=='"'||c=='\\')out+='\\';out+=c;}return out+'"';};
 std::ostringstream spans,sections;bool first=true;
 auto span=[&](const char* kind,uint64_t offset,uint64_t length){need(offset,length);if(!first)spans<<',';first=false;spans<<"{\"kind\":\""<<kind<<"\",\"offset\":"<<offset<<",\"length\":"<<length<<'}';};
 if(u32(0)!=25||(uint32_t(data[4])|(uint32_t(data[5])<<8))!=6404)throw std::runtime_error("Unsupported LEV header");
 if(data[26]!=8||(data[29]!=8&&data[29]!=9))throw std::runtime_error("Unsupported LEV map version");
 uint32_t width=u32(38),height=u32(42);if(width>4096||height>4096)throw std::runtime_error("LEV dimension outside limits");
 uint32_t obs=u32(13),nav=u32(21);
 span("header",0,25);span("map_header",25,22);span("ground_theme_table",47,33792);
 uint64_t pos=47+33792;
 if(u32(pos)!=3)throw std::runtime_error("Unsupported LEV cell version");
 uint32_t themes=u32(pos+4);if(themes<1||themes>1024)throw std::runtime_error("LEV theme count outside limits");
 span("cell_metadata",pos,8);pos+=8;span("palette_opaque",pos,33792);pos+=33792;
 if(data[29]==9){span("subversion_extra_opaque",pos,4);pos+=4;}
 auto name=[&](uint64_t& at){uint32_t length=u32(at);at+=4;if(length<1||length>4096)throw std::runtime_error("LEV name length outside limits");need(at,length);std::string result;for(uint32_t i=0;i<length;++i){auto c=data[at+i];if(c<32||c>126)throw std::runtime_error("Invalid LEV name");result+=char(c);}at+=length;return result;};
 auto start=pos;for(uint32_t i=1;i<themes;++i)name(pos);span("sound_theme_names",start,pos-start);
 uint64_t cells=uint64_t(width+1)*(height+1);size_t gridOffset=size_t(pos);span("cell_grid",pos,cells*21);pos+=cells*21;
 if(pos>obs||uint64_t(obs)+4>nav||nav>data.size()-8)throw std::runtime_error("Invalid LEV obstacle/navigation offsets");
 span("post_grid_opaque",pos,obs-pos);
 if(u32(obs)!=nav-obs)throw std::runtime_error("LEV obstacle length mismatch");span("obstacle_opaque",obs,nav-obs);
 uint32_t directoryEnd=u32(nav),count=u32(uint64_t(nav)+4);
 if(count>256||directoryEnd<uint64_t(nav)+8||directoryEnd>data.size())throw std::runtime_error("Invalid LEV navigation directory");
 struct Entry{std::string name;uint32_t offset;};std::vector<Entry> entries;std::unordered_set<std::string> names;
 pos=uint64_t(nav)+8;
 for(uint32_t i=0;i<count;++i){auto text=name(pos);uint32_t offset=u32(pos);pos+=4;if(!names.insert(text).second)throw std::runtime_error("Duplicate LEV nav section");entries.push_back({std::move(text),offset});}
 if(pos!=directoryEnd)throw std::runtime_error("LEV navigation directory endpoint mismatch");
 span("navigation_directory",nav,directoryEnd-nav);pos=directoryEnd;
 for(size_t i=0;i<entries.size();++i){const auto& e=entries[i];uint64_t end=i+1<entries.size()?entries[i+1].offset:data.size();if(e.offset!=pos||end<uint64_t(e.offset)+12||end>data.size())throw std::runtime_error("Invalid LEV nav section range");
  if(u32(e.offset)!=end||u32(uint64_t(e.offset)+4)!=8||u32(end-4)!=0xacbdef12)throw std::runtime_error("LEV nav framing mismatch");
  if(i)sections<<',';sections<<"{\"name\":"<<quote(e.name)<<",\"offset\":"<<e.offset<<",\"length\":"<<end-e.offset<<",\"version\":8}";span("navigation_payload",e.offset,end-e.offset);pos=end;
 }
 if(pos!=data.size())throw std::runtime_error("Unaccounted LEV trailing bytes");
 if(layout)*layout={width,height,gridOffset};
 uint64_t uid=u32(30)|(uint64_t(u32(34))<<32);
 std::ostringstream out;out<<"{\"schema\":1,\"bytes\":"<<data.size()<<",\"uid\":\""<<uid<<"\",\"width\":"<<width<<",\"height\":"<<height<<",\"map_header_tag\":"<<unsigned(data[25])<<",\"sub_version\":"<<unsigned(data[29])<<",\"theme_count\":"<<themes<<",\"cell_count\":"<<cells<<",\"spans\":["<<spans.str()<<"],\"navigation\":["<<sections.str()<<"]}";return out.str();
}
}
