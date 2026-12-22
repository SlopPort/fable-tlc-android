#pragma once
#include "bigb.hpp"
#include "lzo.hpp"
#include <algorithm>

// Own implementation of the documented PC GBANK format. No upstream engine code.
namespace slopport {
inline uint16_t le16(const uint8_t* p) { return uint16_t(p[0]) | (uint16_t(p[1])<<8); }
inline uint32_t le32(const uint8_t* p) { return uint32_t(le16(p)) | (uint32_t(le16(p+2))<<16); }
struct TextureEntry {
 uint32_t id=0;
 std::string name,bank;
 uint64_t offset, length;
 std::vector<uint8_t> info;
 uint32_t width, height, frameWidth, frameHeight, frames, format, mips, rawSize, compressedSize;
 TextureEntry(std::string n,uint64_t o,uint64_t l,std::vector<uint8_t> i):name(std::move(n)),offset(o),length(l),info(std::move(i)) {
  if(info.size()!=34)throw std::runtime_error("Unsupported texture descriptor");
  width=le16(&info[0]);height=le16(&info[2]);frameWidth=le16(&info[6]);frameHeight=le16(&info[8]);frames=le16(&info[10]);
  format=le32(&info[12]);mips=info[17];rawSize=le32(&info[20]);compressedSize=le32(&info[24]);
  if(!width||!height||width>4096||height>4096||!frameWidth||!frameHeight||frameWidth>width||frameHeight>height||!mips||mips>13||compressedSize>length)
   throw std::runtime_error("Invalid texture dimensions or mip range");
 }
};
inline std::vector<TextureEntry> textureIndex(Input& input) {
 auto bytes=input.read(0,16);Cursor h{bytes};
 if(h.string(4)!="BIGB"||h.u32()!=100)throw std::runtime_error("Expected BIGB v100");
 uint32_t footer=h.u32(),length=h.u32();
 if(footer<16||length>1024*1024)throw std::runtime_error("Invalid texture directory");
 bytes=input.read(footer,length);Cursor d{bytes};uint32_t banks=d.u32();
 if(banks>1024)throw std::runtime_error("Too many banks");
 uint64_t total=0;std::vector<TextureEntry> entries;
 for(uint32_t bank=0;bank<banks;++bank) {
  auto name=d.terminated();d.u32();uint32_t count=d.u32(),offset=d.u32(),size=d.u32(),align=d.u32();total+=count;
  if(total>1000000||offset<16||offset>footer||size>footer-offset||!align||(align&(align-1)))throw std::runtime_error("Invalid bank range");
  if(name.compare(0,6,"GBANK_")!=0)continue;
  if(count>20000||size>8*1024*1024)throw std::runtime_error("Texture index limit");
  auto toc=input.read(offset,size);Cursor c{toc};uint32_t stats=c.u32();
  if(stats==42)c.pos=0;
  else {if(stats>=1000)throw std::runtime_error("Invalid stats");uint64_t tally=0;for(uint32_t i=0;i<stats;++i){c.u32();tally+=c.u32();}if(tally!=count)throw std::runtime_error("Stats mismatch");}
  for(uint32_t i=0;i<count;++i) {
   if(c.u32()!=42)throw std::runtime_error("Invalid entry marker");
   auto id=c.u32();c.u32();uint32_t payloadSize=c.u32(),payload=c.u32();c.u32();
   if(payload<16||payload>footer||payloadSize>footer-payload)throw std::runtime_error("Invalid payload");
   auto entryName=c.lp();c.u32();uint32_t deps=c.u32();
   if(deps>4096)throw std::runtime_error("Too many dependencies");
   for(uint32_t j=0;j<deps;++j){auto n=c.u32();c.skip(n);}
   if(c.u32()!=34)throw std::runtime_error("Unsupported GBANK entry");c.need(34);
   std::vector<uint8_t> info(toc.begin()+c.pos,toc.begin()+c.pos+34);c.skip(34);
   if(entries.size()>=20000)throw std::runtime_error("Texture index entry limit");
   entries.emplace_back(entryName,payload,payloadSize,std::move(info));
   entries.back().id=id;entries.back().bank=name;
  }
  if(c.pos!=toc.size())throw std::runtime_error("Unexpected TOC bytes");
 }
 if(d.pos!=bytes.size())throw std::runtime_error("Unexpected directory bytes");
 return entries;
}
// Mesh material IDs are local to the world bank; GUI IDs can collide.
inline const TextureEntry& worldTextureEntry(const std::vector<TextureEntry>& entries,uint32_t id){
 const TextureEntry* found=nullptr;
 for(const auto& entry:entries)if(entry.bank=="GBANK_MAIN_PC"&&entry.id==id){if(found)throw std::runtime_error("Duplicate world texture ID");found=&entry;}
 if(!found)throw std::runtime_error("World texture ID not found");return *found;
}
inline uint32_t mipBytes(uint32_t w,uint32_t h,uint32_t format) {
 if(format==1)return w*h*4;
 if(format==31||format==32||format==35)return ((w+3)/4)*((h+3)/4)*(format==31?8:16); // Claude 2026-11-29: 35 = DXT5 (sky textures)
 throw std::runtime_error("Unsupported pixel format");
}
inline uint32_t rgb565(uint16_t c) {
 uint32_t r=(c>>11)&31,g=(c>>5)&63,b=c&31;
 return 0xff000000|(((r<<3)|(r>>2))<<16)|(((g<<2)|(g>>4))<<8)|((b<<3)|(b>>2));
}
inline uint32_t mixColour(uint32_t a,uint32_t b,uint32_t wa,uint32_t wb,uint32_t div) {
 uint32_t result=0xff000000;
 for(unsigned shift: {0u,8u,16u})result|=((((a>>shift)&255)*wa+((b>>shift)&255)*wb)/div)<<shift;
 return result;
}
inline std::vector<uint8_t> decodePixels(const std::vector<uint8_t>& data,int width,int height,int format) {
 if(width<1||height<1||width>1024||height>1024||data.size()!=mipBytes(width,height,format))throw std::runtime_error("Invalid pixel buffer");
 std::vector<uint8_t> out(size_t(width)*height*4);
 if(format==1){for(size_t i=0;i<data.size();i+=4){out[i]=data[i+2];out[i+1]=data[i+1];out[i+2]=data[i];out[i+3]=data[i+3];}return out;}
 size_t at=0;
 for(int by=0;by<height;by+=4)for(int bx=0;bx<width;bx+=4) {
  size_t colour=at+(format!=31?8:0);uint16_t c0=le16(&data[colour]),c1=le16(&data[colour+2]);
  uint32_t colours[4]={rgb565(c0),rgb565(c1),0,0};
  if(format!=31||c0>c1){colours[2]=mixColour(colours[0],colours[1],2,1,3);colours[3]=mixColour(colours[0],colours[1],1,2,3);}
  else colours[2]=mixColour(colours[0],colours[1],1,1,2);
  for(int y=0;y<4;++y)for(int x=0;x<4;++x) {
   if(bx+x>=width||by+y>=height)continue;
   uint32_t pixel=colours[(data[colour+4+y]>>(x*2))&3];
   if(format==32){int p=y*4+x;uint32_t alpha=((data[at+p/2]>>((p&1)*4))&15)*17;pixel=(pixel&0xffffff)|(alpha<<24);}
   if(format==35){uint32_t a0=data[at],a1=data[at+1];int p=y*4+x;uint64_t bits=0;for(int k=0;k<6;++k)bits|=uint64_t(data[at+2+k])<<(8*k);uint32_t code=uint32_t(bits>>(3*p))&7;uint32_t alpha;
    if(code==0)alpha=a0;else if(code==1)alpha=a1;else if(a0>a1)alpha=((8-code)*a0+(code-1)*a1)/7;else if(code==6)alpha=0;else if(code==7)alpha=255;else alpha=((6-code)*a0+(code-1)*a1)/5;pixel=(pixel&0xffffff)|(alpha<<24);}
   size_t dst=(size_t(by+y)*width+bx+x)*4;
   out[dst]=pixel>>16;out[dst+1]=pixel>>8;out[dst+2]=pixel;out[dst+3]=pixel>>24;
  }
  at+=format==31?8:16;
 }
 return out;
}
struct TextureImage { uint32_t width,height,mip;uint64_t bytesRead;std::vector<uint8_t> rgba; };
inline TextureImage loadTexture(Input& input,const TextureEntry& e,int maxDimension,bool compressedBase=true) {
 if(maxDimension<4||maxDimension>1024)throw std::runtime_error("Invalid preview size");
 input.range(e.offset,e.length);
 if(e.frames!=1)throw std::runtime_error("Multi-frame texture not supported yet");
 if(e.rawSize!=mipBytes(e.width,e.height,e.format))throw std::runtime_error("Unsupported frame stride");
 uint32_t mip=0,w=e.width,h=e.height;uint64_t relative=0;
 if(compressedBase&&e.compressedSize&&std::max(w,h)<=uint32_t(maxDimension)) {
  if(e.compressedSize>4*1024*1024)throw std::runtime_error("Compressed mip exceeds limit");
  auto region=input.read(e.offset,e.compressedSize);auto pixels=decodeFableMip(region,e.rawSize);
  return {w,h,0,e.compressedSize,decodePixels(pixels,w,h,e.format)};
 }
 if(e.compressedSize){relative=e.compressedSize;mip=1;w=std::max(1u,w/2);h=std::max(1u,h/2);}
 while(mip<e.mips&&std::max(w,h)>uint32_t(maxDimension)) {relative+=mipBytes(w,h,e.format);w=std::max(1u,w/2);h=std::max(1u,h/2);++mip;}
 if(mip>=e.mips||std::max(w,h)>uint32_t(maxDimension))throw std::runtime_error("No usable raw mip");
 auto length=mipBytes(w,h,e.format);
 if(relative>e.length||length>e.length-relative)throw std::runtime_error("Mip outside entry");
 auto pixels=input.read(e.offset+relative,length);
 return {w,h,mip,length,decodePixels(pixels,w,h,e.format)};
}
}
