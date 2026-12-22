// Bounded original facing-angle/RHS construction; authored modulo/acos CRT boundaries.
#include "windows-oracle-support.hpp"
#include "../native/scripted-camera-pose.hpp"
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


static const float* fields;static unsigned fieldFlags;static unsigned calls[5];static float parentPosition[3];
static float* __fastcall parent(void*,void*){++calls[0];return parentPosition;}
static void __fastcall booleanField(void*,void*,const void* key,void* out,const void*){
 unsigned bit;switch(uintptr_t(key)){case 0x1269c70:bit=0;break;case 0x1269c64:bit=1;break;case 0x1269c48:bit=2;break;case 0x1269c38:bit=3;break;case 0x1269c28:bit=4;break;case 0x1269c08:bit=5;break;case 0x1269bcc:bit=6;break;case 0x1269bb0:bit=7;break;default:throw std::runtime_error("Unexpected Boolean field");}
 *static_cast<uint8_t*>(out)=uint8_t((fieldFlags>>bit)&1);++calls[1];
}
static void __fastcall floatField(void*,void*,const void* key,void* out,const void*){unsigned index;switch(uintptr_t(key)){
 case 0x1269c24:index=0;break;case 0x1269f20:index=11;break;case 0x1269f10:index=12;break;case 0x1269f00:index=13;break;
 case 0x1269eec:index=14;break;case 0x1269ed8:index=15;break;case 0x1269ec4:index=16;break;
 case 0x1269eb8:index=17;break;case 0x1269eac:index=18;break;case 0x1269ea0:index=19;break;
 case 0x1269e94:index=20;break;case 0x1269e88:index=21;break;case 0x1269e7c:index=22;break;case 0x1269e6c:index=1;break;
 default:throw std::runtime_error("Unexpected float field");}std::memcpy(out,fields+index,4);++calls[2];}
static void __fastcall uidField(void*,void*,const void* key,void* out,const void* fallback){if(uintptr_t(key)!=0x1269e60)throw std::runtime_error("Unexpected UID field");uint64_t value;std::memcpy(&value,fallback,8);if(value)throw std::runtime_error("Nonzero default subject");std::memcpy(out,&value,8);++calls[4];}
static void __fastcall vectorField(void*,void*,const void* key,void* out,const void*){unsigned index;switch(uintptr_t(key)){case 0x1269bfc:index=2;break;case 0x1269bf0:index=5;break;case 0x1269be0:index=8;break;default:throw std::runtime_error("Unexpected vector field");}std::memcpy(out,fields+index,12);++calls[3];}
int main(int argc,char** argv){try{
 if(argc!=3)return 2;auto retail=loadRetail(argv[1]);
 Block orient(retail,0x75c280,0x75c41a,false),coords(retail,0x75c420,0x75c4ed,false),unit(retail,0xa14440,0xa1447d,false),rotate(retail,0xa13c60,0xa13cd8,false),matrix(retail,0xa55f90,0xa56093,false),init(retail,0x75c670,0x75c93c,false),look0(retail,0x75ccb0,0x75cce3,false),look1(retail,0x75ccf0,0x75cd23,false),pos0(retail,0x75cd30,0x75cd81,false),pos1(retail,0x75cd90,0x75cde1,false),derived(retail,0x75d320,0x75d574,false);
 for(Block* b:{&orient,&coords,&unit,&rotate,&matrix})replaceReferences(*b,retail,nullptr);
 orient.call(0x75c31d,reinterpret_cast<uintptr_t>(unit.code));orient.call(0x75c33c,reinterpret_cast<uintptr_t>(unit.code));orient.call(0x75c395,reinterpret_cast<uintptr_t>(&arcCos));orient.call(0x75c3f6,reinterpret_cast<uintptr_t>(rotate.code));coords.call(0x75c4ac,reinterpret_cast<uintptr_t>(orient.code));rotate.call(0xa13c74,reinterpret_cast<uintptr_t>(matrix.code));
 init.call(0x75c67c,reinterpret_cast<uintptr_t>(&parent));for(unsigned site:{0x75c6afu,0x75c6c8u,0x75c6e1u,0x75c6fbu,0x75c714u,0x75c750u,0x75c909u,0x75c922u})init.call(site,reinterpret_cast<uintptr_t>(&booleanField));init.call(0x75c731,reinterpret_cast<uintptr_t>(&floatField));for(unsigned site:{0x75c7acu,0x75c7dfu,0x75c87fu,0x75c8c2u})init.call(site,reinterpret_cast<uintptr_t>(&vectorField));
 for(unsigned site:{0x75d367u,0x75d384u,0x75d3a1u,0x75d3b2u,0x75d3c3u,0x75d3d7u,0x75d3f4u,0x75d411u,0x75d42eu,0x75d44bu,0x75d468u,0x75d485u,0x75d4a2u})derived.call(site,reinterpret_cast<uintptr_t>(&floatField));derived.call(0x75d533,reinterpret_cast<uintptr_t>(&uidField));
 look0.call(0x75ccc1,reinterpret_cast<uintptr_t>(orient.code));look1.call(0x75cd01,reinterpret_cast<uintptr_t>(orient.code));
 pos0.call(0x75cd3a,reinterpret_cast<uintptr_t>(&parent));pos0.call(0x75cd72,reinterpret_cast<uintptr_t>(coords.code));pos1.call(0x75cd9a,reinterpret_cast<uintptr_t>(&parent));pos1.call(0x75cdd2,reinterpret_cast<uintptr_t>(coords.code));
 for(Block* b:{&orient,&coords,&unit,&rotate,&matrix,&init,&look0,&look1,&pos0,&pos1,&derived})b->enable();
 std::ifstream input(argv[2]);unsigned index=0,flags,options,mismatches=0;float maxError=0;
 while(input>>flags>>options){std::array<float,47> v{};for(float& x:v){uint32_t raw;input>>raw;x=slopport::sphereFloat(raw);}if(!input)throw std::runtime_error("Invalid pose corpus");fields=v.data();fieldFlags=flags;
 for(unsigned precision:{0x200u,0x300u}){unsigned short previous,current;__asm fnstcw previous
 current=static_cast<unsigned short>((previous&~0xf00u)|precision);__asm fldcw current
 uint8_t component[256]{},context[64]{};uintptr_t vtable[40]{};vtable[0x84/4]=reinterpret_cast<uintptr_t>(derived.code);uintptr_t tableAddress=reinterpret_cast<uintptr_t>(vtable);std::memcpy(component,&tableAddress,4);std::copy_n(v.data()+29,3,parentPosition);std::fill_n(calls,5,0);
 using Init=void(__thiscall*)(void*,void*,unsigned);reinterpret_cast<Init>(init.code)(component,context,0);
 std::array<float,15> original{};std::memcpy(original.data(),component+0x16,12);
 std::copy_n(v.data()+38,3,parentPosition);float rhs[6]={0,0,1,v[44],v[45],v[46]};const float* base=(options&1)?v.data()+41:nullptr;const float* reference=(options&2)?rhs:nullptr;
 using Look=float*(__thiscall*)(void*,float*,const float*);using Position=float*(__thiscall*)(void*,float*,const float*,const float*);
 reinterpret_cast<Look>(look0.code)(component,original.data()+3,reference);reinterpret_cast<Look>(look1.code)(component,original.data()+6,reference);reinterpret_cast<Position>(pos0.code)(component,original.data()+9,base,reference);reinterpret_cast<Position>(pos1.code)(component,original.data()+12,base,reference);
 if(calls[0]!=3||calls[1]!=8||calls[2]!=14||calls[3]!=3||calls[4]!=1||component[0x80]!=1||component[0x81]!=1||component[0x82]!=1)throw std::runtime_error("Unexpected pose boundary count");
 std::array<float,38> source;std::copy_n(v.begin(),38,source.begin());slopport::CameraVector currentParent={v[38],v[39],v[40]},offset={v[41],v[42],v[43]},forward={v[44],v[45],v[46]};auto modeled=slopport::cameraPose(source,flags,currentParent,base?&offset:nullptr,reference?&forward:nullptr);
 std::printf("%u\t%u",index,precision==0x200?53:64);for(float x:original)std::printf("\t%u",slopport::sphereBits(x));for(float x:modeled)std::printf("\t%u",slopport::sphereBits(x));std::printf("\n");
 for(unsigned i=0;i<15;++i){float error=std::abs(original[i]-modeled[i]);maxError=(std::max)(maxError,error);if(!std::isfinite(original[i])||!std::isfinite(modeled[i])||error>0.00005f)++mismatches;}
 __asm fldcw previous
 }++index;
 }
 std::fprintf(stderr,"observations=%u mismatches=%u max_absolute_error=%.9g\n",index*2,mismatches,maxError);return mismatches?1:0;
}catch(const std::exception& e){std::fprintf(stderr,"FAIL: %s\n",e.what());return 1;}}
