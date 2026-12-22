#pragma once
#include "textures.hpp"
#include <array>
namespace slopport {
struct LightingLookup {
 uint32_t width=0,height=0;std::vector<uint8_t> rgba;
 std::vector<float> row(uint32_t y)const{
  if(y>=height)throw std::runtime_error("Lighting row outside image");std::vector<float> result(width*4);
  for(size_t i=0;i<result.size();++i)result[i]=float((double(rgba[size_t(y)*width*4+i])+0.5)/255.0);return result;
 }
};
// Retail lighting table profile: bounded, uncompressed 24-bit true-colour TGA.
inline LightingLookup decodeLightingLookup(const std::vector<uint8_t>& bytes){
 if(bytes.size()<18||bytes.size()>4*1024*1024)throw std::runtime_error("Lighting TGA size outside bounds");
 if(bytes[1]||bytes[2]!=2||bytes[16]!=24||(bytes[17]&0xcf))throw std::runtime_error("Unsupported lighting TGA profile");
 for(size_t i=3;i<12;++i)if(bytes[i])throw std::runtime_error("Unsupported lighting TGA origin or colour map");
 uint32_t width=le16(bytes.data()+12),height=le16(bytes.data()+14);
 if(!width||!height||width>1024||height>1024)throw std::runtime_error("Lighting dimensions outside bounds");
 size_t start=18+bytes[0],end=start+size_t(width)*height*3;
 if(end>bytes.size())throw std::runtime_error("Truncated lighting TGA");
 if(bytes.size()!=end){
  const char signature[]="TRUEVISION-XFILE.";
  if(bytes.size()!=end+26||le32(bytes.data()+end)||le32(bytes.data()+end+4)||std::memcmp(bytes.data()+end+8,signature,18))throw std::runtime_error("Unsupported lighting TGA trailer");
 }
 LightingLookup image{width,height,std::vector<uint8_t>(size_t(width)*height*4)};
 for(uint32_t y=0;y<height;++y)for(uint32_t x=0;x<width;++x){uint32_t sx=(bytes[17]&16)?width-1-x:x,sy=(bytes[17]&32)?y:height-1-y;size_t input=start+(size_t(sy)*width+sx)*3,output=(size_t(y)*width+x)*4;image.rgba[output]=bytes[input+2];image.rgba[output+1]=bytes[input+1];image.rgba[output+2]=bytes[input];image.rgba[output+3]=255;}
 return image;
}
}
