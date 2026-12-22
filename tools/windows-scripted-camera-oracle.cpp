// Bounded original facing-angle/RHS construction; authored modulo/acos CRT boundaries.
#include "windows-oracle-support.hpp"
#include "../native/scripted-camera-math.hpp"
#include <sstream>
static double __cdecl acosValue(double value){return std::acos(value);}
__declspec(naked) static void arcCos(){__asm {sub esp,8
 fstp qword ptr [esp]
 call acosValue
 add esp,8
 ret
}}
struct Block {
 uint8_t* code;unsigned start,end;
 Block(const std::vector<uint8_t>& retail,unsigned a,unsigned b,bool appendReturn):start(a),end(b){code=static_cast<uint8_t*>(VirtualAlloc(nullptr,4096,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE));if(!code)throw std::runtime_error("Allocation failed");std::memset(code,0xcc,4096);std::memcpy(code,mapped(retail,a,b-a),b-a);if(appendReturn)code[b-a]=0xc3;}
 ~Block(){VirtualFree(code,0,MEM_RELEASE);}
 void call(unsigned site,uintptr_t target){if(code[site-start]!=0xe8)throw std::runtime_error("Expected call");uint32_t rel=uint32_t(target-reinterpret_cast<uintptr_t>(code+site-start+5));std::memcpy(code+site-start+1,&rel,4);}
 void branch(unsigned site,unsigned size,uintptr_t target){uint32_t rel=uint32_t(target-reinterpret_cast<uintptr_t>(code+site-start+size));std::memcpy(code+site-start+size-4,&rel,4);}
 void replace(uint32_t old,uintptr_t target,unsigned expected){unsigned count=0;for(size_t i=0;i+4<=end-start;++i){uint32_t value;std::memcpy(&value,code+i,4);if(value==old){uint32_t ptr=uint32_t(target);std::memcpy(code+i,&ptr,4);++count;i+=3;}}if(count!=expected)throw std::runtime_error("Unexpected absolute reference count");}
 void enable(){DWORD old;if(!VirtualProtect(code,4096,PAGE_EXECUTE_READ,&old)||!FlushInstructionCache(GetCurrentProcess(),code,4096))throw std::runtime_error("Cannot enable block");}
};
static void replaceReferences(Block& b,const std::vector<uint8_t>& retail,const uint32_t* table){
 for(size_t i=0;i+4<=b.end-b.start;++i){uint32_t value;std::memcpy(&value,b.code+i,4);uintptr_t replacement=0;
  if(value==0x13ce558)replacement=reinterpret_cast<uintptr_t>(table);
  else for(uint32_t address:{0x124f2b8u,0x1237f08u,0x1237f00u,0x122dedcu,0x122ded8u,0x122dee0u,0x122ed70u,0x122ded4u,0x122f59cu})if(value==address)replacement=reinterpret_cast<uintptr_t>(mapped(retail,address,8));
  if(replacement){uint32_t ptr=uint32_t(replacement);std::memcpy(b.code+i,&ptr,4);i+=3;}
 }
}

int main(int argc,char** argv){try{
 if(argc!=3)return 2;auto retail=loadRetail(argv[1]);
 Block orient(retail,0x75c280,0x75c41a,false),coords(retail,0x75c420,0x75c4ed,false),unit(retail,0xa14440,0xa1447d,false),rotate(retail,0xa13c60,0xa13cd8,false),matrix(retail,0xa55f90,0xa56093,false);
 for(Block* b:{&orient,&coords,&unit,&rotate,&matrix})replaceReferences(*b,retail,nullptr);
 orient.call(0x75c31d,reinterpret_cast<uintptr_t>(unit.code));orient.call(0x75c33c,reinterpret_cast<uintptr_t>(unit.code));orient.call(0x75c395,reinterpret_cast<uintptr_t>(&arcCos));orient.call(0x75c3f6,reinterpret_cast<uintptr_t>(rotate.code));
 coords.call(0x75c4ac,reinterpret_cast<uintptr_t>(orient.code));rotate.call(0xa13c74,reinterpret_cast<uintptr_t>(matrix.code));
 for(Block* b:{&orient,&coords,&unit,&rotate,&matrix})b->enable();
 std::ifstream input(argv[2]);unsigned index=0,flags,options;float maxError=0;unsigned mismatches=0,observations=0;
 while(input>>flags>>options){std::array<float,15> v{};for(float& x:v){uint32_t raw;input>>raw;x=slopport::sphereFloat(raw);}if(!input)throw std::runtime_error("Invalid corpus");
  uint8_t component[128]{};component[0x3a]=(flags&64)!=0;component[0x3b]=(flags&128)!=0;
  std::memcpy(component+0x16,v.data()+3,12);std::memcpy(component+0x2e,v.data()+6,12);
  float rhs[6]={0,0,1,v[9],v[10],v[11]};const float* base=(options&1)?v.data()+12:nullptr;const float* basis=(options&2)?rhs:nullptr;
  for(unsigned precision:{0x200u,0x300u}){unsigned short previous,current;__asm fnstcw previous
   current=static_cast<unsigned short>((previous&~0xf00u)|precision);__asm fldcw current
   using Orientation=float*(__thiscall*)(void*,float*,const float*,const float*);using Coordinates=float*(__thiscall*)(void*,float*,const float*,const float*,const float*);
   float original[3];reinterpret_cast<Orientation>(orient.code)(component,original,v.data(),basis);
   slopport::CameraVector value={v[0],v[1],v[2]},axis={v[6],v[7],v[8]},reference={v[9],v[10],v[11]},offset={v[12],v[13],v[14]},origin={v[3],v[4],v[5]};
   auto modeled=slopport::cameraOrientation(value,axis,(flags&128)!=0,basis?&reference:nullptr);
   for(unsigned kind=0;kind<2;++kind){if(kind){reinterpret_cast<Coordinates>(coords.code)(component,original,v.data(),base,basis);modeled=slopport::cameraCoordinates(value,origin,axis,flags,base?&offset:nullptr,basis?&reference:nullptr);}
    std::printf("%u\t%u\t%u",index,precision==0x200?53:64,kind);
    for(float x:original)std::printf("\t%u",slopport::sphereBits(x));for(float x:modeled)std::printf("\t%u",slopport::sphereBits(x));std::printf("\n");
    for(unsigned j=0;j<3;++j){float error=std::abs(original[j]-modeled[j]);maxError=(std::max)(maxError,error);if(!std::isfinite(original[j])||!std::isfinite(modeled[j])||error>0.00002f)++mismatches;}++observations;
   }__asm fldcw previous
  }++index;
 }
 std::fprintf(stderr,"observations=%u mismatches=%u max_absolute_error=%.9g\n",observations,mismatches,maxError);return mismatches?1:0;
}catch(const std::exception& e){std::fprintf(stderr,"FAIL: %s\n",e.what());return 1;}}
