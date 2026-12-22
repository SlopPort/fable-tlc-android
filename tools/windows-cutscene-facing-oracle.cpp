// Bounded original facing-angle/RHS construction; authored modulo/acos CRT boundaries.
#include "windows-oracle-support.hpp"
#include "../native/cutscene-facing.hpp"
#include <sstream>
static double __cdecl moduloValue(double numerator,double denominator){if(denominator!=1||std::abs(numerator)>=1)throw std::runtime_error("Modulo contract");return numerator;}
__declspec(naked) static void modulo(){__asm {sub esp,16
 fstp qword ptr [esp+8]
 fstp qword ptr [esp]
 call moduloValue
 add esp,16
 ret
}}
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
 uint32_t table[128]{};Block init(retail,0xa0db60,0xa0db60+90,false);const uint8_t epilogue[]={0x83,0xc4,8,0xc3};std::memcpy(init.code+90,epilogue,4);
 init.replace(0x13ce558,reinterpret_cast<uintptr_t>(table),1);init.replace(0x13ce658,reinterpret_cast<uintptr_t>(table+64),1);init.replace(0x1237f00,reinterpret_cast<uintptr_t>(mapped(retail,0x1237f00,8)),1);init.enable();reinterpret_cast<void(__cdecl*)()>(init.code)();
 for(unsigned i=0;i<128;++i)if(table[i]!=slopport::sphereReciprocalTable()[i])throw std::runtime_error("Reciprocal table mismatch");
 Block ctor(retail,0xa229e0,0xa22c91,false),yaw(retail,0x723b30,0x723b87,false),pitch(retail,0x723b90,0x723bfe,false),roll(retail,0xa22ca0,0xa22e10,false),unit(retail,0xa14440,0xa1447d,false);
 for(Block* b:{&ctor,&yaw,&pitch,&roll,&unit})replaceReferences(*b,retail,table);
 yaw.call(0x723b68,reinterpret_cast<uintptr_t>(&modulo));
 // Remaining helper call sites are read from the pinned body below.
 for(Block* b:{&pitch,&roll})for(unsigned i=0;i+5<=b->end-b->start;++i){if(b->code[i]!=0xe8)continue;int32_t displacement;std::memcpy(&displacement,b->code+i+1,4);uint32_t target=b->start+i+5+displacement;
  if(target==0xbfeb28)b->call(b->start+i,reinterpret_cast<uintptr_t>(&modulo));
  else if(target==0xa14440)b->call(b->start+i,reinterpret_cast<uintptr_t>(unit.code));
  else if(target==0xbfeba2)b->call(b->start+i,reinterpret_cast<uintptr_t>(&arcCos));
 }
 for(Block* b:{&ctor,&yaw,&pitch,&roll,&unit})b->enable();
 std::ifstream input(argv[2]);std::string line;unsigned index=0;
 while(std::getline(input,line)){
  std::istringstream parser(line);char kind;parser>>kind;std::array<float,6> values{};unsigned count=kind=='C'?3:6;
  for(unsigned i=0;i<count;++i){uint32_t raw;parser>>raw;values[i]=slopport::sphereFloat(raw);}if(!parser)throw std::runtime_error("Bad corpus");
  for(unsigned precision:{0x200u,0x300u}){
   unsigned short previous,current;__asm fnstcw previous
   current=static_cast<unsigned short>((previous&~0xf00u)|precision);__asm fldcw current
   using Ctor=float*(__thiscall*)(void*,const float*);using Getter=float(__thiscall*)(void*);
   float original[6];if(kind=='C')reinterpret_cast<Ctor>(ctor.code)(original,values.data());else std::copy(values.begin(),values.end(),original);
   uint8_t physics[128]{};std::memcpy(physics+0x50,original,24);
   float angles[3]={reinterpret_cast<Getter>(yaw.code)(physics),reinterpret_cast<Getter>(pitch.code)(physics),reinterpret_cast<Getter>(roll.code)(original)};
   auto modeled=kind=='C'?slopport::cutsceneFacing({values[0],values[1],values[2]}):values;
   slopport::CutsceneRhs rhs;std::copy_n(original,6,rhs.begin());auto modeledAngles=slopport::cutsceneAngles(rhs);
   std::printf("%u\t%u",index,precision==0x200?53:64);for(float v:original)std::printf("\t%u",slopport::sphereBits(v));for(float v:angles)std::printf("\t%u",slopport::sphereBits(v));for(float v:modeled)std::printf("\t%u",slopport::sphereBits(v));for(float v:modeledAngles)std::printf("\t%u",slopport::sphereBits(v));std::printf("\n");
   __asm fldcw previous
  }++index;
 }
 return 0;
}catch(const std::exception& e){std::fprintf(stderr,"FAIL: %s\n",e.what());return 1;}}
