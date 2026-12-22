#pragma once
#include <cstdint>
#include <cstdio>
#include <stdexcept>
#include <string>
#include <vector>
#include <limits>
namespace slopport {
struct Cursor {
 const std::vector<uint8_t>& data; size_t pos=0;
 void need(size_t n) const {if(pos>data.size()||n>data.size()-pos)throw std::runtime_error("Truncated metadata");}
 uint32_t u32(){need(4);uint32_t v=uint32_t(data[pos])|(uint32_t(data[pos+1])<<8)|(uint32_t(data[pos+2])<<16)|(uint32_t(data[pos+3])<<24);pos+=4;return v;}
 void skip(size_t n){need(n);pos+=n;}
 std::string string(size_t n){if(n>65536)throw std::runtime_error("Oversized name");need(n);std::string s;for(size_t i=0;i<n;++i){unsigned char c=data[pos++];if(c)s+=c>=32&&c<127?char(c):'?';}return s;}
 std::string lp(){return string(u32());}
 std::string terminated(){size_t start=pos;while(pos<data.size()&&data[pos]!=0){if(pos-start>=65536)throw std::runtime_error("Oversized bank name");++pos;}need(1);size_t len=pos-start;pos=start;std::string s=string(len);skip(1);return s;}
};
struct Input {
 FILE* file; uint64_t size;
 explicit Input(FILE* f):file(f){if(!f)throw std::runtime_error("Cannot open file");if(fseek(f,0,SEEK_END))throw std::runtime_error("Seekable file required");long end=ftell(f);if(end<0)throw std::runtime_error("Cannot read file size");size=static_cast<uint64_t>(end);}
 void range(uint64_t offset,uint64_t length)const{if(offset>size||length>size-offset)throw std::runtime_error("Range outside file");}
 std::vector<uint8_t> read(uint64_t offset,size_t length){range(offset,length);if(length>32*1024*1024)throw std::runtime_error("Metadata exceeds 32 MiB limit");if(offset>static_cast<uint64_t>(std::numeric_limits<long>::max())||fseek(file,static_cast<long>(offset),SEEK_SET))throw std::runtime_error("Seek failed");std::vector<uint8_t> out(length);if(length&&fread(out.data(),1,length,file)!=length)throw std::runtime_error("Read failed");return out;}
};
}
