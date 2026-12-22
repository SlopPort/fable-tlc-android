#pragma once
// Claude 2026-11-28: skeletal animation (MBANK types 6/7/9, "3DAF") decoder + pose evaluation.
// Format from FableDecomp docs/formats/ANIM.md (MIT) §2, §5, §9:
//  payload = u32 decompSize + one raw LZO1X stream (or ">>>>" = already raw image);
//  image chunks = fourcc + u32 size; one XSEQ chunk per bone track:
//   u32 boneIndex, i32 parentIndex, cstr boneName, u8 preFPS, f32 fps, u32 frameCount, u8 flags[4],
//   f32 positionFactor, f32 scalingFactor,
//   u16 rotCount + rotCount*f32[4] quat (x,y,z,w); u16 palRot + palRot*(u8|u16) frame->pool index;
//   u16 posCount + posCount*i16[3] (*positionFactor); u16 palPos + palPos*(u8|u16)   (sections optional from the end)
//  A key is the bone's full parent-relative local transform; the stored quaternion is the CONJUGATE of the
//  column-vector local rotation. Mesh side (MESH.md §8): IBM rows 0..2 (column-vector), parent = local slot.
#include "mesh.hpp"
#include <map>
#include <functional>

namespace slopport {
struct AnimTrack {std::string bone;float fps=20;uint32_t frames=0;std::vector<std::array<float,4>> rot;std::vector<uint16_t> rotPal;std::vector<std::array<float,3>> pos;std::vector<uint16_t> posPal;};
struct Animation {std::string name;float duration=0;bool cyclic=true;bool delta=false; /* step 295: MBANK kind 7, keys relative to another pose */std::vector<AnimTrack> tracks;std::vector<std::string> maskBones; /* step 337: AMSK chunk, the bones this clip moves when it is a layer (clip +0x68, 0xa9f9e6); empty = no mask */std::array<float,3> movement{};std::vector<std::pair<std::string,float>> events; /* step 318: TMEV chunks, seconds */};

inline Animation loadAnimation(Input& input,const std::string& name){
 auto entry=meshEntry(input,name);if(entry.kind!=6&&entry.kind!=7&&entry.kind!=9)throw std::runtime_error("Not an animation entry: "+name);
 if(entry.length<8||entry.length>8*1024*1024)throw std::runtime_error("Animation payload size");auto payload=input.read(entry.offset,entry.length);
 uint32_t decomp;std::memcpy(&decomp,payload.data(),4);std::vector<uint8_t> img;
 if(decomp==0x3E3E3E3Eu)img=payload;else{if(decomp>4*1024*1024)throw std::runtime_error("Animation image too large");img=decodeLzo(std::vector<uint8_t>(payload.begin()+4,payload.end()),decomp);}
 Animation a;a.name=name;a.delta=entry.kind==7;if(entry.info.size()>=24){std::memcpy(&a.duration,entry.info.data(),4);std::memcpy(a.movement.data(),entry.info.data()+8,12);}
 auto u32at=[&](size_t at){uint32_t v;std::memcpy(&v,img.data()+at,4);return v;};
 bool sawRoot=false;std::vector<uint8_t> maskBytes;std::vector<std::string> order;
 for(size_t at=0;at+13<=img.size();++at){
  if(img[at]=='A'&&img[at+1]=='N'&&img[at+2]=='R'&&img[at+3]=='T'&&!sawRoot){sawRoot=true;a.cyclic=img[at+8]!=0;if(a.duration<=0)std::memcpy(&a.duration,img.data()+at+9,4);continue;}
  if(img[at]=='T'&&img[at+1]=='M'&&img[at+2]=='E'&&img[at+3]=='V'){uint32_t n=u32at(at+4);if(n>=6&&n<=256&&n<=img.size()-at-8){size_t z=0;while(z<n&&img[at+8+z])++z;bool ok=z>0&&z+5<=n;std::string e;for(size_t i=0;i<z&&ok;++i){char ch=char(img[at+8+i]);if(ch<' '||ch>'~'||ch=='"'||ch=='\\')ok=false;e+=ch;}float t=0;if(ok)std::memcpy(&t,img.data()+at+9+z,4);if(ok&&std::isfinite(t)&&t>=0&&t<600){a.events.emplace_back(e,t);at+=7+n;}}continue;}
  if(img[at]=='A'&&img[at+1]=='M'&&img[at+2]=='S'&&img[at+3]=='K'&&at+12<=img.size()){uint32_t n=u32at(at+4),k=u32at(at+8);if(n==k+4&&k<=4096&&k<=img.size()-at-12)maskBytes.assign(img.begin()+long(at+12),img.begin()+long(at+12+k));continue;}
  if(!(img[at]=='X'&&img[at+1]=='S'&&img[at+2]=='E'&&img[at+3]=='Q'))continue;
  uint32_t size=u32at(at+4);if(size<30||size>img.size()-at-8)continue;
  try{std::vector<uint8_t> chunk(img.begin()+at+8,img.begin()+at+8+size);MeshCursor c{chunk};AnimTrack t;c.u32();c.u32();
   for(;;){auto ch=c.u8();if(!ch)break;if(t.bone.size()>256)throw std::runtime_error("name");t.bone+=char(ch);}
   c.u8();t.fps=c.f();t.frames=c.u32();c.skip(4);float pf=c.f();c.f();if(!(t.fps>0&&t.fps<1000)||t.frames>100000)throw std::runtime_error("track");
   auto done=[&]{return c.at==chunk.size();};
   if(!done()){auto n=c.u16();for(unsigned i=0;i<n;++i){std::array<float,4> q;for(auto& x:q)x=c.f();t.rot.push_back(q);}}
   if(!done()){auto n=c.u16();for(unsigned i=0;i<n;++i)t.rotPal.push_back(t.rot.size()<=255?c.u8():c.u16());}
   if(!done()){auto n=c.u16();for(unsigned i=0;i<n;++i){std::array<float,3> p;for(auto& x:p){int16_t v=int16_t(c.u16());x=float(v)*pf;}t.pos.push_back(p);}}
   if(!done()){auto n=c.u16();for(unsigned i=0;i<n;++i)t.posPal.push_back(t.pos.size()<=255?c.u8():c.u16());}
   if(!done())throw std::runtime_error("trailing");for(auto i:t.rotPal)if(i>=t.rot.size())throw std::runtime_error("pal");for(auto i:t.posPal)if(i>=t.pos.size())throw std::runtime_error("pal");
   order.push_back(t.bone);a.tracks.push_back(std::move(t));at+=7+size;}catch(const std::exception&){/* not a real XSEQ at this offset */}
 }
 for(size_t i=0;i<maskBytes.size()&&i<order.size();++i)if(maskBytes[i])a.maskBones.push_back(order[i]);
 if(a.tracks.empty())throw std::runtime_error("Animation has no tracks: "+name);if(!(a.duration>0)){a.duration=a.tracks[0].frames/a.tracks[0].fps;}if(a.delta)a.cyclic=false;return a;
}

// 3x4 affine, column-vector convention: m[r*4+c], translation at c=3.
using Affine=std::array<float,12>;
inline Affine affineMul(const Affine& a,const Affine& b){Affine o{};for(int r=0;r<3;++r){for(int c=0;c<4;++c){float v=a[r*4]*b[c]+a[r*4+1]*b[4+c]+a[r*4+2]*b[8+c];if(c==3)v+=a[r*4+3];o[r*4+c]=v;}}return o;}
inline Affine affineInverse(const Affine& m){float a=m[0],b=m[1],c=m[2],d=m[4],e=m[5],f=m[6],g=m[8],h=m[9],i=m[10];float A=e*i-f*h,B=-(d*i-f*g),C=d*h-e*g,det=a*A+b*B+c*C;if(std::abs(det)<1e-12f)det=1e-12f;float s=1/det;
 Affine o{A*s,-(b*i-c*h)*s,(b*f-c*e)*s,0, B*s,(a*i-c*g)*s,-(a*f-c*d)*s,0, C*s,-(a*h-b*g)*s,(a*e-b*d)*s,0};for(int r=0;r<3;++r)o[r*4+3]=-(o[r*4]*m[3]+o[r*4+1]*m[7]+o[r*4+2]*m[11]);return o;}
inline Affine affineFromQuat(float x,float y,float z,float w,const std::array<float,3>& t){float n=std::sqrt(x*x+y*y+z*z+w*w);if(n<1e-8f){x=y=z=0;w=1;}else{x/=n;y/=n;z/=n;w/=n;}
 return {1-2*(y*y+z*z),2*(x*y-z*w),2*(x*z+y*w),t[0], 2*(x*y+z*w),1-2*(x*x+z*z),2*(y*z-x*w),t[1], 2*(x*z-y*w),2*(y*z+x*w),1-2*(x*x+y*y),t[2]};}

// Step 336: the game's own mix of two rotations (0xa4c1f0 between keys, 0xa9dc20 between clips, 0xa9f540 over a pose): the short way round, slerp when 1-dot > 0.05 (0x125a15c), else a plain lerp.
inline std::array<float,4> quatMix(const std::array<float,4>& a,const std::array<float,4>& b,float k){float d=a[0]*b[0]+a[1]*b[1]+a[2]*b[2]+a[3]*b[3],s=1;if(d<0){d=-d;s=-1;}float u=1-k,v=k;
 if(1-d>0.05f){float th=std::acos(d),is=1/std::sqrt(1-d*d);u=std::sin((1-k)*th)*is;v=std::sin(k*th)*is;}v*=s;return {a[0]*u+b[0]*v,a[1]*u+b[1]*v,a[2]*u+b[2]*v,a[3]*u+b[3]*v};}
inline std::array<float,4> quatOf(const Affine& m){float x,y,z,w,t=m[0]+m[5]+m[10];if(t>0){float s=std::sqrt(t+1)*2;w=s/4;x=(m[9]-m[6])/s;y=(m[2]-m[8])/s;z=(m[4]-m[1])/s;}
 else if(m[0]>m[5]&&m[0]>m[10]){float s=std::sqrt(std::max(1e-9f,1+m[0]-m[5]-m[10]))*2;w=(m[9]-m[6])/s;x=s/4;y=(m[1]+m[4])/s;z=(m[2]+m[8])/s;}
 else if(m[5]>m[10]){float s=std::sqrt(std::max(1e-9f,1+m[5]-m[0]-m[10]))*2;w=(m[2]-m[8])/s;x=(m[1]+m[4])/s;y=s/4;z=(m[6]+m[9])/s;}
 else{float s=std::sqrt(std::max(1e-9f,1+m[10]-m[0]-m[5]))*2;w=(m[4]-m[1])/s;x=(m[2]+m[8])/s;y=(m[6]+m[9])/s;z=s/4;}return {x,y,z,w};}
inline Affine affineMix(const Affine& a,const Affine& b,float k){if(k<=0)return a;if(k>=1)return b;auto q=quatMix(quatOf(a),quatOf(b),k);return affineFromQuat(q[0],q[1],q[2],q[3],{a[3]+(b[3]-a[3])*k,a[7]+(b[7]-a[7])*k,a[11]+(b[11]-a[11])*k});}

// Per-mesh binding of an animation: track index per mesh bone (-1 = keep bind local).
struct AnimBinding {std::vector<int> trackOf;};
inline AnimBinding bindAnimation(const StaticMesh& mesh,const Animation& a){AnimBinding b;std::map<std::string,int> byName;for(size_t i=0;i<a.tracks.size();++i)byName.emplace(a.tracks[i].bone,int(i));
 for(const auto& bone:mesh.bones){auto f=byName.find(bone.name);b.trackOf.push_back(f==byName.end()?-1:f->second);}return b;}

// Skin matrices (G_i * IBM_i) for time t (seconds). bindLocal = inverse(W_parent)*W_i precomputed by caller via bindLocals().
inline std::vector<Affine> bindLocals(const StaticMesh& mesh){std::vector<Affine> world(mesh.bones.size()),local(mesh.bones.size());
 for(size_t i=0;i<mesh.bones.size();++i)world[i]=affineInverse(mesh.bones[i].ibm);
 for(size_t i=0;i<mesh.bones.size();++i){int p=mesh.bones[i].parent;local[i]=p<0?world[i]:affineMul(affineInverse(world[size_t(p)]),world[i]);}return local;}
// Claude 2026-11-28: optional crossfade: (a2,b2,t2) blended in with weight w (0..1) (step 336: rotations by affineMix, as the game does).
// Claude 2026-11-30 (step 34): additive pose mix for lipsync. For bones with mask[i]!=0 the local transform is lerped towards
// each pose (single-frame viseme anim, sampled at t=0) by its weight, in order (affineMix, like the fade).
struct PoseMix {std::vector<const Animation*> anim;std::vector<const AnimBinding*> binding;std::vector<float> weight;const std::vector<char>* mask=nullptr;};
inline void skinMatrices(const StaticMesh& mesh,const std::vector<Affine>& bindLocal,const Animation* a,const AnimBinding* b,float t,std::vector<Affine>& out,const Animation* a2=nullptr,const AnimBinding* b2=nullptr,float t2=0,float w=0,const PoseMix* mix=nullptr,const Animation* ab=nullptr,const AnimBinding* bb=nullptr,float tb=0){
 size_t n=mesh.bones.size();static const Affine ident{1,0,0,0,0,1,0,0,0,0,1,0};std::vector<Affine> global(n);std::vector<char> done(n,0);out.resize(n);
 auto raw=[&](const Animation* a,const AnimBinding* b,float t,size_t i)->Affine{const Affine& rest=a&&a->delta?ident:bindLocal[i]; /* no keys in a delta clip = no change */if(!a||!b||b->trackOf[i]<0)return rest;const auto& tr=a->tracks[size_t(b->trackOf[i])];
  float frame=t*tr.fps;uint32_t count=std::max<uint32_t>(1,tr.frames);float wrapped=a->cyclic?std::fmod(frame,float(count)):std::min(frame,float(count-1));if(wrapped<0)wrapped+=count;uint32_t f0=uint32_t(wrapped)%count,f1=a->cyclic?(f0+1)%count:std::min(f0+1,count-1);float k=wrapped-std::floor(wrapped);
  auto rotKey=[&](uint32_t f)->std::array<float,4>{if(tr.rot.empty())return{0,0,0,1};size_t idx=tr.rotPal.empty()?std::min<size_t>(f,tr.rot.size()-1):tr.rotPal[std::min<size_t>(f,tr.rotPal.size()-1)];return tr.rot[idx];};
  auto posKey=[&](uint32_t f)->std::array<float,3>{size_t idx=tr.posPal.empty()?std::min<size_t>(f,tr.pos.size()-1):tr.posPal[std::min<size_t>(f,tr.posPal.size()-1)];return tr.pos[idx];};
  std::array<float,3> p;if(tr.pos.empty())p={rest[3],rest[7],rest[11]};else{auto p0=posKey(f0),p1=posKey(f1);for(int c=0;c<3;++c)p[c]=p0[c]+(p1[c]-p0[c])*k;}
  if(tr.rot.empty())return affineFromQuat(0,0,0,1,p); // step 336: 0xa4c480 - a track without rotation keys means no rotation, not the rest pose
  auto q=quatMix(rotKey(f0),rotKey(f1),k);
  return affineFromQuat(-q[0],-q[1],-q[2],q[3],p);}; // stored key = conjugate of the column-vector rotation
 // step 295: a delta clip is laid over the base pose (ab,bb,tb): rotation = delta * base, position = base + delta (checked with tools/host/clipadd.cpp)
 auto sample=[&](const Animation* a,const AnimBinding* b,float t,size_t i)->Affine{auto d=raw(a,b,t,i);if(!a||!a->delta)return d;auto base=raw(ab,bb,tb,i);float p[3]={base[3]+d[3],base[7]+d[7],base[11]+d[11]};base[3]=base[7]=base[11]=d[3]=d[7]=d[11]=0;auto o=affineMul(d,base);o[3]=p[0];o[7]=p[1];o[11]=p[2];return o;};
 auto local=[&](size_t i)->Affine{auto x=sample(a,b,t,i);if(a2&&w>0){auto y=sample(a2,b2,t2,i);float ww=std::min(1.f,w);x=affineMix(x,y,ww);}
  if(mix&&mix->mask&&i<mix->mask->size()&&(*mix->mask)[i])for(size_t v=0;v<mix->anim.size();++v){float pw=std::min(1.f,mix->weight[v]);if(pw<=0||!mix->anim[v]||!mix->binding[v]||mix->binding[v]->trackOf[i]<0)continue;auto y=sample(mix->anim[v],mix->binding[v],0,i);x=affineMix(x,y,pw);}
  return x;};
 std::function<void(size_t)> eval=[&](size_t i){if(done[i])return;int p=mesh.bones[i].parent;auto l=local(i);if(p>=0){eval(size_t(p));global[i]=affineMul(global[size_t(p)],l);}else global[i]=l;done[i]=1;};
 for(size_t i=0;i<n;++i){eval(i);out[i]=affineMul(global[i],mesh.bones[i].ibm);}
}
}
