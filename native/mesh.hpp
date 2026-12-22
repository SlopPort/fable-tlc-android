#pragma once
#include <sys/stat.h>
#include <array>
#include <map>
#include <memory>
#include <mutex>
#include <unordered_map>
#include "bigb.hpp"
#include "lzo.hpp"
#include <array>
#include <cmath>
#include <cstring>
#include <sstream>

namespace slopport {
struct MeshEntry {std::string name;uint32_t id=0,kind=0;uint64_t offset=0,length=0;std::vector<uint8_t> info;};
inline MeshEntry meshEntryQuery(Input& input,const std::string& wanted,const std::string& wantedBank,uint32_t wantedId,bool byId) {
 if((!byId&&(wanted.empty()||wanted.size()>4096))||(byId&&(wantedBank.empty()||wantedBank.size()>256)))throw std::runtime_error("Invalid mesh query");
 auto header=input.read(0,16);Cursor h{header};if(h.string(4)!="BIGB"||h.u32()!=100)throw std::runtime_error("Expected mesh BIGB v100");auto footer=h.u32(),size=h.u32();if(footer<16||size>1024*1024)throw std::runtime_error("Invalid mesh directory");
 auto bytes=input.read(footer,size);Cursor d{bytes};auto banks=d.u32();if(banks>1024)throw std::runtime_error("Too many mesh banks");MeshEntry found;bool seen=false;
 for(uint32_t bank=0;bank<banks;++bank){auto name=d.terminated();d.u32();auto count=d.u32(),offset=d.u32(),length=d.u32(),align=d.u32();if(count>20000||offset<16||offset>footer||length>footer-offset||length>8*1024*1024||!align||(align&(align-1)))throw std::runtime_error("Invalid mesh bank range");if(name.compare(0,6,"MBANK_")!=0||(byId&&name!=wantedBank))continue;
  auto toc=input.read(offset,length);Cursor c{toc};auto stats=c.u32();if(stats==42)c.pos=0;else {if(stats>=1000)throw std::runtime_error("Invalid mesh statistics");uint64_t sum=0;for(uint32_t j=0;j<stats;++j){c.u32();sum+=c.u32();}if(sum!=count)throw std::runtime_error("Mesh count mismatch");}
  for(uint32_t i=0;i<count;++i){if(c.u32()!=42)throw std::runtime_error("Invalid mesh marker");auto id=c.u32(),kind=c.u32(),payloadLength=c.u32(),payload=c.u32();c.u32();auto entryName=c.lp();c.u32();auto deps=c.u32();if(deps>4096)throw std::runtime_error("Too many mesh dependencies");for(uint32_t j=0;j<deps;++j)c.lp();auto infoSize=c.u32();c.need(infoSize);
   if(payload<16||payload>footer||payloadLength>footer-payload)throw std::runtime_error("Invalid mesh payload range");
   if((byId&&id==wantedId)||(!byId&&entryName==wanted)){if(seen)throw std::runtime_error("Ambiguous mesh name");seen=true;found={entryName,id,kind,payload,payloadLength,std::vector<uint8_t>(toc.begin()+c.pos,toc.begin()+c.pos+infoSize)};}c.skip(infoSize);
  }if(c.pos!=toc.size())throw std::runtime_error("Unexpected mesh TOC bytes");
 }if(d.pos!=bytes.size()||!seen)throw std::runtime_error("Mesh directory mismatch or entry not found");return found;
}
// Step 303: the directory of a .big file is scanned once per file (dev, inode, size, mtime) and kept as an index. Before, every
// first use of a clip scanned it again, about 50 ms on the game thread. Info bytes are re-read from the file, not kept.
struct MeshSlot{uint32_t id,kind,infoSize;uint64_t offset,length,infoAt;bool twice;};
using MeshIndex=std::unordered_map<std::string,MeshSlot>;
inline MeshIndex buildMeshIndex(Input& input){
 auto header=input.read(0,16);Cursor h{header};if(h.string(4)!="BIGB"||h.u32()!=100)throw std::runtime_error("Expected mesh BIGB v100");auto footer=h.u32(),size=h.u32();if(footer<16||size>1024*1024)throw std::runtime_error("Invalid mesh directory");
 auto bytes=input.read(footer,size);Cursor d{bytes};auto banks=d.u32();if(banks>1024)throw std::runtime_error("Too many mesh banks");MeshIndex index;
 for(uint32_t bank=0;bank<banks;++bank){auto name=d.terminated();d.u32();auto count=d.u32(),offset=d.u32(),length=d.u32(),align=d.u32();if(count>20000||offset<16||offset>footer||length>footer-offset||length>8*1024*1024||!align||(align&(align-1)))throw std::runtime_error("Invalid mesh bank range");if(name.compare(0,6,"MBANK_")!=0)continue;
  auto toc=input.read(offset,length);Cursor c{toc};auto stats=c.u32();if(stats==42)c.pos=0;else {if(stats>=1000)throw std::runtime_error("Invalid mesh statistics");uint64_t sum=0;for(uint32_t j=0;j<stats;++j){c.u32();sum+=c.u32();}if(sum!=count)throw std::runtime_error("Mesh count mismatch");}
  for(uint32_t i=0;i<count;++i){if(c.u32()!=42)throw std::runtime_error("Invalid mesh marker");auto id=c.u32(),kind=c.u32(),payloadLength=c.u32(),payload=c.u32();c.u32();auto entryName=c.lp();c.u32();auto deps=c.u32();if(deps>4096)throw std::runtime_error("Too many mesh dependencies");for(uint32_t j=0;j<deps;++j)c.lp();auto infoSize=c.u32();c.need(infoSize);
   if(payload<16||payload>footer||payloadLength>footer-payload)throw std::runtime_error("Invalid mesh payload range");
   auto put=index.emplace(entryName,MeshSlot{id,kind,infoSize,payload,payloadLength,uint64_t(offset)+c.pos,false});if(!put.second)put.first->second.twice=true;c.skip(infoSize);
  }if(c.pos!=toc.size())throw std::runtime_error("Unexpected mesh TOC bytes");
 }if(d.pos!=bytes.size())throw std::runtime_error("Mesh directory mismatch or entry not found");return index;
}
inline MeshEntry meshEntry(Input& input,const std::string& wanted){
 struct stat st{};if(fstat(fileno(input.file),&st)||!st.st_ino)return meshEntryQuery(input,wanted,"",0,false); /* no file identity (Windows host): plain scan */
 if(wanted.empty()||wanted.size()>4096)throw std::runtime_error("Invalid mesh query");
 using Key=std::array<uint64_t,4>;static std::mutex lock;static std::map<Key,std::shared_ptr<const MeshIndex>> cache;
 Key key{uint64_t(st.st_dev),uint64_t(st.st_ino),uint64_t(st.st_size),uint64_t(st.st_mtime)};std::shared_ptr<const MeshIndex> index;
 {std::lock_guard<std::mutex> g(lock);auto it=cache.find(key);if(it==cache.end()){if(cache.size()>=4)cache.clear();it=cache.emplace(key,std::make_shared<const MeshIndex>(buildMeshIndex(input))).first;}index=it->second;}
 auto it=index->find(wanted);if(it==index->end())throw std::runtime_error("Mesh directory mismatch or entry not found");const auto& e=it->second;if(e.twice)throw std::runtime_error("Ambiguous mesh name");
 return {wanted,e.id,e.kind,e.offset,e.length,input.read(e.infoAt,e.infoSize)};
}
inline MeshEntry meshEntryById(Input& input,const std::string& bank,uint32_t id){return meshEntryQuery(input,"",bank,id,true);}
struct MeshCursor {
 const std::vector<uint8_t>& bytes;size_t at=0;
 void need(size_t n)const{if(at>bytes.size()||n>bytes.size()-at)throw std::runtime_error("Truncated compiled mesh");}
 uint8_t u8(){need(1);return bytes[at++];}
 uint16_t u16(){auto a=u8();return uint16_t(a)|(uint16_t(u8())<<8);}
 uint32_t u32(){auto a=u16();return uint32_t(a)|(uint32_t(u16())<<16);}
 float f(){uint32_t bits=u32();float x;std::memcpy(&x,&bits,4);return std::isfinite(x)?x:0.f;} /* step 426: was an exception; MESH_PRISON_KRAKEN_SECRET_PASSAGE_BEND_LEFT_01 has such a value and the original draws it */
 void skip(size_t n){need(n);at+=n;}
 std::string name(){std::string s;for(;;){auto c=u8();if(!c)return s;if(c<32||c>126||s.size()>=4096)throw std::runtime_error("Invalid compiled mesh name");s+=char(c);}}
 std::vector<uint8_t> block(size_t expected){
  if(expected>4*1024*1024)throw std::runtime_error("Mesh decompression limit");if(!expected){if(u16()!=0)throw std::runtime_error("Invalid empty mesh block");return {};}
  if(expected<3)throw std::runtime_error("Unsupported short mesh block");std::vector<uint8_t> out;out.reserve(expected);size_t target=expected-3;
  while(out.size()<target){uint32_t length=u16();if(length==65535)length=u32();size_t remaining=target-out.size();if(!length){need(remaining);out.insert(out.end(),bytes.begin()+at,bytes.begin()+at+remaining);at+=remaining;}else {need(length);auto raw=decodeLzo(std::vector<uint8_t>(bytes.begin()+at,bytes.begin()+at+length),remaining);if(raw.empty())throw std::runtime_error("Empty mesh LZO chunk");out.insert(out.end(),raw.begin(),raw.end());at+=length;}}
  need(3);out.insert(out.end(),bytes.begin()+at,bytes.begin()+at+3);at+=3;return out;
 }
};
struct MeshMaterial {uint32_t id=0,features=0;std::string name;std::array<uint32_t,5> maps{};bool twoSided=false,transparent=false,alpha=false,degenerate=false;};
struct ClothRecord {uint32_t a=0,b=0;std::vector<uint8_t> blob;};
struct StaticPrimitive {std::vector<ClothRecord> cloth;uint32_t material=0;uint32_t repeat=1; /* step 121: kind-4 copies in one buffer (vertices = repeat * per-copy) */std::vector<float> positions,uv,normals,tangents;std::vector<uint8_t> joints;std::vector<float> weights; /* skinned only: 4 LOCAL bone slots + 4 normalised weights per vertex */std::vector<uint16_t> indices;std::vector<uint32_t> triangleMaterials;};
// Claude 2026-11-28: skeleton of skinned meshes (MESH.md §8): local-slot parent (-1 root) and inverse bind matrix rows 0..2 (3x4, column-vector convention).
struct MeshBone {std::string name;int32_t parent=-1;std::array<float,12> ibm{};};
struct StaticMesh {std::string name;std::array<float,3> minimum{},maximum{};std::vector<MeshMaterial> materials;std::vector<StaticPrimitive> primitives;size_t lodBytes=0;std::vector<MeshBone> bones;std::vector<uint8_t> helperBytes,dummyBytes,nameBytes;}; /* step 289: kept for grip points */
// Claude 2026-11-27: skinned=true decodes a type-5 (skinned) LOD in BIND POSE only: bone tables and per-vertex
// joint/weight bytes are skipped; animated blocks are read as draw ranges. Layout from FableDecomp docs/formats/MESH.md
// (MIT): CAnimatedBlock {u32 count,u32 start,u8 strip,u8 change,u8 degenerate,u32 vertexCount,u16 bonesPerVertex,
// u8 paletted,u8 groupCount,u8 groups[groupCount]}; skinned vertices carry 4 joint + 4 weight bytes after the position.
inline StaticMesh parseStaticMesh(const std::vector<uint8_t>& bytes,const std::string& expectedName,bool skinned=false) {
 if(bytes.size()<100||bytes.size()>8*1024*1024)throw std::runtime_error("Compiled mesh size outside limits");MeshCursor c{bytes};StaticMesh mesh;mesh.name=c.name();if(mesh.name!=expectedName||c.u8()!=(skinned?1:0))throw std::runtime_error("Mesh name mismatch or animated flag");
 for(unsigned i=0;i<4;++i)c.f();for(auto& x:mesh.minimum)x=c.f();for(auto& x:mesh.maximum)x=c.f();for(unsigned i=0;i<3;++i)if(mesh.minimum[i]>mesh.maximum[i])throw std::runtime_error("Inverted mesh bounds");
 auto helpers=c.u16(),dummies=c.u16(),names=c.u16(),volumes=c.u16(),generators=c.u16();if(helpers>4096||dummies>4096||volumes>4096||generators>4096)throw std::runtime_error("Mesh helper limit");
 if(helpers)mesh.helperBytes=c.block(size_t(helpers)*20);if(dummies)mesh.dummyBytes=c.block(size_t(dummies)*56);if(names)mesh.nameBytes=c.block(names);
 for(unsigned i=0;i<volumes;++i){c.u32();c.name();auto planes=c.u32();if(planes>4096)throw std::runtime_error("Mesh plane limit");if(planes)c.block(size_t(planes)*16);}
 for(unsigned i=0;i<generators;++i){for(unsigned j=0;j<12;++j)c.f();c.u32();c.name();c.u32();c.u8();}
 auto mats=c.u32(),prims=c.u32(),bones=c.u32(),boneNames=c.u32();auto cloth=c.u8();auto totalStatic=c.u16(),totalAnimated=c.u16();
 if(!mats||mats>256||!prims||prims>256||bones>512||boneNames>65536||(!bones&&boneNames)||(!skinned&&totalAnimated)||(skinned&&(totalStatic||!bones)))throw std::runtime_error("Unsupported mesh stats/skeleton mats="+std::to_string(mats)+" prims="+std::to_string(prims)+" bones="+std::to_string(bones)+" cloth="+std::to_string(cloth)+" static="+std::to_string(totalStatic)+" anim="+std::to_string(totalAnimated));
 // Some type-1 static props carry bind tables even though all render blocks are
 // static. Preserve framing validation without pretending to implement skinning.
 if(bones){if(boneNames<3)throw std::runtime_error("Missing mesh bone names");c.skip(size_t(bones)*2);auto namesRaw=c.block(boneNames);auto boneRaw=c.block(size_t(bones)*60);c.block(size_t(bones)*48);auto ibmRaw=c.block(size_t(bones)*64);
  if(skinned){mesh.bones.resize(bones);size_t at=0;for(uint32_t b=0;b<bones;++b){std::string n;while(at<namesRaw.size()&&namesRaw[at])n+=char(namesRaw[at++]);++at;mesh.bones[b].name=n;
    int32_t parent;std::memcpy(&parent,boneRaw.data()+size_t(b)*60+4,4);if(parent<-1||parent>=int32_t(bones))throw std::runtime_error("Invalid bone parent");mesh.bones[b].parent=parent;
    std::memcpy(mesh.bones[b].ibm.data(),ibmRaw.data()+size_t(b)*64,48);for(float v:mesh.bones[b].ibm)if(!std::isfinite(v))throw std::runtime_error("Non-finite inverse bind matrix");}}}
 for(unsigned i=0;i<12;++i){float value=c.f();float expected=(i==0||i==4||i==8)?1.0f:0.0f;if(value!=expected)throw std::runtime_error("Unsupported non-identity mesh root");}
 for(uint32_t i=0;i<mats;++i){MeshMaterial m;m.id=c.u32();m.name=c.name();for(auto& x:m.maps)x=c.u32();m.features=c.u32();c.u32();m.twoSided=c.u8()!=0;m.transparent=c.u8()!=0;m.alpha=c.u8()!=0;m.degenerate=c.u8()!=0;if(c.u8())for(unsigned j=0;j<4;++j)c.name();mesh.materials.push_back(std::move(m));}
 uint64_t allVertices=0,allBlocks=0,allAnimated=0,allTriangleIndices=0;
 for(uint32_t pi=0;pi<prims;++pi){StaticPrimitive p;p.material=c.u32();auto reps=c.u32();for(unsigned i=0;i<5;++i)c.f();auto sbc=c.u32(),abc=c.u32(),vc=c.u32(),tc=c.u32(),ic=c.u32(),flags=c.u32(),sbc2=c.u32(),abc2=c.u32();bool repeated=reps>1&&!skinned&&reps<=256;if(repeated){vc*=reps;ic*=reps;} /* Claude 2026-12-06 step 121: kind-4 particle meshes repeat the piece `reps` times in one buffer; reference fable_core: vb=stride*vc*reps, ib=2*reps*ic, triangles = list of tc from index 0 */
  allVertices+=vc;allBlocks+=sbc;allAnimated+=abc;
  if(p.material>=mats||(reps>1&&!repeated)||(!skinned&&(abc||abc2))||(skinned&&(sbc||!abc||abc>4096))||abc!=abc2||sbc!=sbc2||sbc>4096||!vc||vc>65535||allVertices>262144||ic>2*1024*1024||tc>2*1024*1024)throw std::runtime_error("Unsupported static primitive counts");
  struct Block{uint32_t count,start,material;bool strip;};std::vector<Block> blocks;
  for(uint32_t i=0;i<sbc;++i){auto count=c.u32(),start=c.u32();auto strip=c.u8();c.u8();c.u8();auto material=c.u32();uint64_t required=strip?(count?uint64_t(count)+2:0):uint64_t(count)*3;if(strip>1||material>=mats||start>ic||required>ic-start)throw std::runtime_error("Invalid static draw block");blocks.push_back({count,start,material,strip!=0});}
  if(repeated)p.repeat=reps;
  if(repeated){if(uint64_t(tc)*3>ic)throw std::runtime_error("Invalid repeated primitive");blocks.clear();blocks.push_back({tc,0,p.material,false});}
  struct SkinBlock{uint32_t vertices;std::vector<uint8_t> palette;};std::vector<SkinBlock> skinBlocks;
  for(uint32_t i=0;i<abc;++i){auto count=c.u32(),start=c.u32();auto strip=c.u8();c.u8();c.u8();auto blockVertices=c.u32();c.u16();c.u8();auto groups=c.u8();SkinBlock sb{blockVertices,{}};for(unsigned g=0;g<groups;++g)sb.palette.push_back(c.u8());skinBlocks.push_back(std::move(sb));uint64_t required=strip?(count?uint64_t(count)+2:0):uint64_t(count)*3;if(strip>1||start>ic||required>ic-start)throw std::runtime_error("Invalid animated draw block");blocks.push_back({count,start,p.material,strip!=0});}
  std::array<float,4> scale{},offset{};for(auto& x:scale)x=c.f();for(auto& x:offset)x=c.f();auto stride=c.u32(),type=c.u32();bool packed=(flags&4)&&!(flags&16);if(!stride){stride=(skinned?8:0)+(packed?4:12)+((flags&4)?4:12)+((flags&4)?4:8)+((flags&2)?((flags&4)?8:16):0);}
  if(type||stride<4||stride>64||(packed?4u:12u)>stride)throw std::runtime_error("Unsupported vertex layout");if(stride==36&&!skinned)packed=false;
  auto vb=c.block(size_t(vc)*stride),ib=c.block(size_t(ic)*2);
  // Claude 2026-11-29: cloth records, from Fable.exe C3DPrimitive2::LoadBinary tail (0x00a93027) -> C3DClothPrimitive::LoadBinary
  // (0x00ac3bd0): u32 ClothPrimitiveCount, then per record u32 a, u32 b, u32 blobSize, blobSize bytes through the same chunked-LZO Read as vertex buffers (parsed by the cloth
  // object at 0x00ae3c30). Kept raw in StaticPrimitive::cloth; exact skip replaces the 2026-11-28 header scan.
  {auto nc=c.u32();if(nc){if(!cloth||nc>64)throw std::runtime_error("Cloth primitives unsupported");for(uint32_t k=0;k<nc;++k){ClothRecord r;r.a=c.u32();r.b=c.u32();auto sz=c.u32();if(sz>4*1024*1024)throw std::runtime_error("Cloth blob size");r.blob=c.block(sz);p.cloth.push_back(std::move(r));}}}
  bool compressedNormal=(flags&4)!=0;const uint32_t skin=skinned?8:0;uint32_t uvOffset=skin+(packed?4:12)+(compressedNormal?4:12);if(!skinned){if(stride==36){compressedNormal=false;uvOffset=24;}else if(stride==24&&!packed&&!compressedNormal)uvOffset=16;}
  uint32_t uvBytes=compressedNormal?4:8;if(uvOffset>stride||uvBytes>stride-uvOffset)throw std::runtime_error("UV outside mesh vertex layout");
  uint32_t normalOffset=skin+(packed?4:12),normalBytes=compressedNormal?4:12;if(normalOffset>uvOffset||normalBytes>uvOffset-normalOffset)throw std::runtime_error("Unsupported normal vertex layout");
  if(skinned){p.joints.reserve(size_t(vc)*4);p.weights.reserve(size_t(vc)*4);size_t blk=0,used=0;const uint32_t jo=packed?4:12;
   for(uint32_t v=0;v<vc;++v){while(blk+1<skinBlocks.size()&&used>=skinBlocks[blk].vertices){++blk;used=0;}++used;const auto& pal=skinBlocks.empty()?std::vector<uint8_t>{}:skinBlocks[blk].palette;
    const uint8_t* q=vb.data()+size_t(v)*stride+jo;float w[4],sum=0;for(int k=0;k<4;++k){size_t pid=q[k]/3;uint8_t bone=pid<pal.size()?pal[pid]:0;if(bone>=bones)bone=0;p.joints.push_back(bone);w[k]=q[4+k]/255.f;sum+=w[k];}
    if(sum>0.001f)for(float& x:w)x/=sum;else{w[0]=1;w[1]=w[2]=w[3]=0;}p.weights.insert(p.weights.end(),w,w+4);}}
  p.positions.reserve(size_t(vc)*3);p.uv.reserve(size_t(vc)*2);p.normals.reserve(size_t(vc)*3);
  const uint32_t tangentOffset=uvOffset+uvBytes,tangentBytes=compressedNormal?8u:16u;
  if(flags&2){if(tangentOffset>stride||tangentBytes>stride-tangentOffset)throw std::runtime_error("Tangent outside mesh vertex layout");p.tangents.reserve(size_t(vc)*4);}
  for(uint32_t v=0;v<vc;++v){std::array<float,3> xyz{};if(packed){MeshCursor q{vb,size_t(v)*stride};auto bits=q.u32();int32_t ix=int32_t(bits&2047),iy=int32_t((bits>>11)&2047),iz=int32_t(bits>>22);if(ix&1024)ix-=2048;if(iy&1024)iy-=2048;if(iz&512)iz-=1024;
    xyz={float(double(ix)*0.0009775171*scale[0]+offset[0]),float(double(iy)*0.0009775171*scale[1]+offset[1]),float(double(iz)*0.0019569471*scale[2]+offset[2])};
   }else{MeshCursor q{vb,size_t(v)*stride};for(auto& x:xyz)x=q.f();}
   for(unsigned axis=0;axis<3;++axis){float slack=packed?std::max(0.001f,(mesh.maximum[axis]-mesh.minimum[axis])*0.01f):0.001f; /* step 295: was 0.004; MESH_BOW_YEW_01 overshoots by 0.7% */ /* skinned packed coords overshoot bounds by ~1 quantization step */
   if(!std::isfinite(xyz[axis])||xyz[axis]<mesh.minimum[axis]-slack||xyz[axis]>mesh.maximum[axis]+slack)throw std::runtime_error("Mesh position outside declared bounds stride "+std::to_string(stride)+" flags "+std::to_string(flags)+" packed "+std::to_string(packed)+" axis "+std::to_string(axis)+" v "+std::to_string(xyz[axis])+" min "+std::to_string(mesh.minimum[axis])+" max "+std::to_string(mesh.maximum[axis]));p.positions.push_back(xyz[axis]);}
   MeshCursor normal{vb,size_t(v)*stride+normalOffset};std::array<float,3> sourceNormal{};if(compressedNormal){auto bits=normal.u32();int32_t x=int32_t(bits&2047),y=int32_t((bits>>11)&2047),z=int32_t(bits>>22);if(x&1024)x-=2048;if(y&1024)y-=2048;if(z&512)z-=1024;sourceNormal={float(x)*(1.0f/1023.0f),float(y)*(1.0f/1023.0f),float(z)*(1.0f/511.0f)};}else for(auto& component:sourceNormal)component=normal.f();for(auto component:sourceNormal){if(!std::isfinite(component)||std::abs(component)>1.01f)throw std::runtime_error("Invalid mesh normal");p.normals.push_back(component);}
   MeshCursor uv{vb,size_t(v)*stride+uvOffset};for(unsigned axis=0;axis<2;++axis){float value;if(compressedNormal){uint16_t bits=uv.u16();int32_t signedValue=bits<32768?int32_t(bits):int32_t(bits)-65536;value=float(signedValue)/2048.0f-8.0f;}else value=uv.f();if(!std::isfinite(value))throw std::runtime_error("Non-finite mesh UV");p.uv.push_back(value);}
   if(flags&2){MeshCursor tangent{vb,size_t(v)*stride+tangentOffset};for(unsigned axis=0;axis<4;++axis){float value;if(compressedNormal){uint16_t bits=tangent.u16();int32_t signedValue=bits<32768?int32_t(bits):int32_t(bits)-65536;value=float(signedValue)*(1.0f/32768.0f);}else value=tangent.f();if(!std::isfinite(value)||std::abs(value)>1.01f)throw std::runtime_error("Invalid mesh tangent");p.tangents.push_back(value);}}
  }
  std::vector<uint16_t> indices;indices.reserve(ic);MeshCursor q{ib};for(uint32_t i=0;i<ic;++i){auto x=q.u16();if(x!=65535&&x>=vc)throw std::runtime_error("Mesh index outside vertex buffer");indices.push_back(x);}
  uint32_t activeMaterial=p.material;
  auto emit=[&](uint16_t a,uint16_t b,uint16_t d){if(a>=vc||b>=vc||d>=vc)throw std::runtime_error("Invalid mesh triangle index");if(p.indices.size()>3*1024*1024-3)throw std::runtime_error("Mesh triangle memory limit");p.indices.insert(p.indices.end(),{a,b,d});p.triangleMaterials.push_back(activeMaterial);};
  if(blocks.empty()){if(ic%3)throw std::runtime_error("Unaligned triangle list");blocks.push_back({ic/3,0,p.material,false});}
  for(auto block:blocks){activeMaterial=block.material;if(block.strip){unsigned parity=0;for(uint32_t k=0;k<block.count;++k){auto a=indices[block.start+k],b=indices[block.start+k+1],d=indices[block.start+k+2];if(a==65535||b==65535||d==65535){parity=0;continue;}if(a!=b&&b!=d&&a!=d){if(parity%2)emit(a,b,d);else emit(a,d,b);}++parity;}}else for(uint32_t k=0;k<block.count;++k)emit(indices[block.start+k*3],indices[block.start+k*3+2],indices[block.start+k*3+1]);}
  allTriangleIndices+=p.indices.size();if(allTriangleIndices>3*1024*1024)throw std::runtime_error("Mesh aggregate index limit");if(p.indices.size()/3!=tc)throw std::runtime_error("Decoded mesh triangle count mismatch");mesh.primitives.push_back(std::move(p));
 }
 if((skinned?allAnimated!=totalAnimated:allBlocks!=totalStatic)||c.at!=bytes.size())throw std::runtime_error("Mesh block totals or LOD endpoint mismatch");mesh.lodBytes=bytes.size();return mesh;
}
inline StaticMesh loadStaticMesh(Input& input,const MeshEntry& entry) {
 const auto& name=entry.name;if((entry.kind!=1&&entry.kind!=4&&entry.kind!=5)||entry.info.size()<56)throw std::runtime_error("Only static, kind-4 (physics/particle, uncompressed) or skinned (bind pose) compiled MBANK meshes supported kind "+std::to_string(entry.kind)); /* Claude 2026-12-06 step 121: kind 4 accepted (same container; reference fable_core forces uncompressed pos/normal, uv at 24) */MeshCursor info{entry.info};info.skip(20);std::array<float,6> descriptorBounds{};for(auto& x:descriptorBounds)x=info.f();auto lods=info.u32();if(!lods||lods>8)throw std::runtime_error("Invalid mesh LOD count");auto first=info.u32();uint64_t total=first;for(uint32_t i=1;i<lods;++i)total+=info.u32();if(!first||first>8*1024*1024||total>entry.length)throw std::runtime_error("Invalid mesh LOD byte ranges");auto mesh=parseStaticMesh(input.read(entry.offset,first),name,entry.kind==5);for(unsigned i=0;i<6;++i)if(std::abs(descriptorBounds[i]-(i<3?mesh.minimum[i]:mesh.maximum[i-3]))>0.001f)throw std::runtime_error("Descriptor and LOD bounds disagree");return mesh;
}
// Claude 2026-11-29: LOD k (0 = full). Usable LODs exclude the trailing ghost LOD (MESH.md 3.4); k is clamped to the last
// LOD that still has primitives. Bones/bounds are re-read from that LOD.
inline StaticMesh loadStaticMeshLod(Input& input,const MeshEntry& entry,uint32_t wanted){
 if((entry.kind!=1&&entry.kind!=5)||entry.info.size()<56)throw std::runtime_error("Only static or skinned compiled MBANK meshes supported");MeshCursor info{entry.info};info.skip(44);auto lods=info.u32();if(!lods||lods>8)throw std::runtime_error("Invalid mesh LOD count");
 std::vector<uint32_t> sizes(lods);uint64_t total=0;for(auto& x:sizes){x=info.u32();total+=x;}if(total>entry.length)throw std::runtime_error("Invalid mesh LOD byte ranges");
 for(uint32_t k=std::min(wanted,lods-1);;--k){uint64_t at=0;for(uint32_t i=0;i<k;++i)at+=sizes[i];if(sizes[k]>=100){try{auto mesh=parseStaticMesh(input.read(entry.offset+at,sizes[k]),entry.name,entry.kind==5);if(!mesh.primitives.empty())return mesh;}catch(const std::exception&){if(!k)throw;}}if(!k)break;}
 return loadStaticMesh(input,entry);}
inline StaticMesh loadStaticMesh(Input& input,const std::string& name){return loadStaticMesh(input,meshEntry(input,name));}
inline std::string staticMeshReport(const StaticMesh& mesh){
 uint64_t vertices=0,triangles=0;std::array<float,3> low{INFINITY,INFINITY,INFINITY},high{-INFINITY,-INFINITY,-INFINITY};for(const auto& p:mesh.primitives){vertices+=p.positions.size()/3;triangles+=p.indices.size()/3;for(size_t i=0;i<p.positions.size();++i){low[i%3]=std::min(low[i%3],p.positions[i]);high[i%3]=std::max(high[i%3],p.positions[i]);}}
 std::ostringstream out;out.precision(9);out<<"{\"vertices\":"<<vertices<<",\"triangles\":"<<triangles<<",\"primitives\":"<<mesh.primitives.size()<<",\"materials\":"<<mesh.materials.size()<<",\"lod0_bytes\":"<<mesh.lodBytes<<",\"bounds\":[";for(unsigned i=0;i<6;++i){if(i)out<<',';out<<(i<3?mesh.minimum[i]:mesh.maximum[i-3]);}out<<"],\"primitive_tangent_vertices\":[";for(size_t i=0;i<mesh.primitives.size();++i){if(i)out<<',';out<<mesh.primitives[i].tangents.size()/4;}out<<"],\"computed_bounds\":[";for(unsigned i=0;i<6;++i){if(i)out<<',';out<<(i<3?low[i]:high[i-3]);}out<<"],\"material_records\":[";
 for(size_t i=0;i<mesh.materials.size();++i){if(i)out<<',';auto m=mesh.materials[i];out<<"{\"id\":"<<m.id<<",\"maps\":[";for(size_t j=0;j<m.maps.size();++j){if(j)out<<',';out<<m.maps[j];}out<<"],\"features\":"<<m.features<<",\"two_sided\":"<<(m.twoSided?"true":"false")<<",\"transparent\":"<<(m.transparent?"true":"false")<<",\"alpha_test\":"<<(m.alpha?"true":"false")<<",\"degenerate\":"<<(m.degenerate?"true":"false")<<'}';}out<<"]}";return out.str();
}
}
