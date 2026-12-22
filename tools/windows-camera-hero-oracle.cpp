// Bounded original facing-angle/RHS construction; authored modulo/acos CRT boundaries.
#include "windows-oracle-support.hpp"
#include "../native/camera-hero.hpp"
#include <sstream>
struct Block {
 uint8_t* code;unsigned start,end;
 Block(const std::vector<uint8_t>& retail,unsigned a,unsigned b,bool appendReturn):start(a),end(b){code=static_cast<uint8_t*>(VirtualAlloc(nullptr,4096,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE));if(!code)throw std::runtime_error("Allocation failed");std::memset(code,0xcc,4096);std::memcpy(code,mapped(retail,a,b-a),b-a);if(appendReturn)code[b-a]=0xc3;}
 ~Block(){VirtualFree(code,0,MEM_RELEASE);}
 void call(unsigned site,uintptr_t target){if(code[site-start]!=0xe8)throw std::runtime_error("Expected call");uint32_t rel=uint32_t(target-reinterpret_cast<uintptr_t>(code+site-start+5));std::memcpy(code+site-start+1,&rel,4);}
 void branch(unsigned site,unsigned size,uintptr_t target){uint32_t rel=uint32_t(target-reinterpret_cast<uintptr_t>(code+site-start+size));std::memcpy(code+site-start+size-4,&rel,4);}
 void replace(uint32_t old,uintptr_t target,unsigned expected){unsigned count=0;for(size_t i=0;i+4<=end-start;++i){uint32_t value;std::memcpy(&value,code+i,4);if(value==old){uint32_t ptr=uint32_t(target);std::memcpy(code+i,&ptr,4);++count;i+=3;}}if(count!=expected)throw std::runtime_error("Unexpected absolute reference count");}
 void enable(){DWORD old;if(!VirtualProtect(code,4096,PAGE_EXECUTE_READ,&old)||!FlushInstructionCache(GetCurrentProcess(),code,4096))throw std::runtime_error("Cannot enable block");}
};




static float rootPosition[3],anchorPosition[3],eyePosition[3];static bool eyeFound;static unsigned entityCalls,rootCalls,anchorCalls,pointCalls,stringCreates,stringDestroys;static uint8_t entity[256];
static void* __fastcall getEntity(void*,void*){++entityCalls;return entity;}
static float* __fastcall getRoot(void*,void*){++rootCalls;return rootPosition;}
static float* __fastcall getAnchor(void*,void*,float* out,float fraction){if(fraction!=1)throw std::runtime_error("Anchor fraction");++anchorCalls;std::copy_n(anchorPosition,3,out);return out;}
static void* __fastcall makeString(void* out,void*,uintptr_t text,int length){if(text!=0x125aad0||length!=-1)throw std::runtime_error("Eye-set literal boundary");++stringCreates;return out;}
static void __fastcall destroyString(void*,void*){++stringDestroys;}
static bool __fastcall getEyePoint(void*,void*,void*,unsigned a,unsigned b,float* out,void*,float fraction){if(a||b||fraction!=1)throw std::runtime_error("Eye-point query flags");++pointCalls;if(eyeFound)std::copy_n(eyePosition,3,out);return eyeFound;}
static double __cdecl tanhValue(double value){return std::tanh(value);}
__declspec(naked) static void tanhBridge(){__asm {sub esp,8
 fstp qword ptr [esp]
 call tanhValue
 add esp,8
 ret
}}
static bool equal(float x,float y){return (std::isnan(x)&&std::isnan(y))||(slopport::sphereBits(x)==slopport::sphereBits(y))||(std::isfinite(x)&&std::isfinite(y)&&std::abs(x-y)<=0.000001f);}
int main(int argc,char** argv){try{
 if(argc!=3)return 2;auto retail=loadRetail(argv[1]);Block height(retail,0x84d7e0,0x84d8a1,false),measure(retail,0x661aa0,0x661b31,false);
 height.call(0x84d7f1,reinterpret_cast<uintptr_t>(&getEntity));height.call(0x84d828,reinterpret_cast<uintptr_t>(&getEntity));height.call(0x84d7f8,reinterpret_cast<uintptr_t>(&getRoot));height.call(0x84d83c,reinterpret_cast<uintptr_t>(&getAnchor));height.call(0x84d855,reinterpret_cast<uintptr_t>(&tanhBridge));for(unsigned address:{0x123078cu,0x1230c8cu,0x12758d8u})height.replace(address,reinterpret_cast<uintptr_t>(mapped(retail,address,4)),1);
 measure.call(0x661ab2,reinterpret_cast<uintptr_t>(&makeString));measure.call(0x661ad2,reinterpret_cast<uintptr_t>(&getEyePoint));measure.call(0x661ae3,reinterpret_cast<uintptr_t>(&destroyString));measure.call(0x661afa,reinterpret_cast<uintptr_t>(&getRoot));measure.replace(0x122ded8,reinterpret_cast<uintptr_t>(mapped(retail,0x122ded8,4)),1);height.enable();measure.enable();
 std::ifstream input(argv[2]);unsigned index=0,found,mismatches=0;
 while(input>>found){std::array<float,12> values;for(float& x:values){uint32_t bits;input>>bits;x=slopport::sphereFloat(bits);}if(!input)throw std::runtime_error("Hero geometry corpus");std::copy_n(values.begin(),3,rootPosition);std::copy_n(values.begin()+3,3,eyePosition);std::copy_n(values.begin()+6,3,anchorPosition);eyeFound=found!=0;
 for(unsigned precision:{0x200u,0x300u}){unsigned short previous,current;__asm fnstcw previous
 current=static_cast<unsigned short>((previous&~0xf00u)|precision);__asm fldcw current
 uint8_t owner[256]{},manager[320]{};uintptr_t managerAddress=reinterpret_cast<uintptr_t>(manager);std::memcpy(owner+0x40,&managerAddress,4);std::array<float,4> original={values[9],values[10],values[11],0};entityCalls=rootCalls=anchorCalls=pointCalls=stringCreates=stringDestroys=0;
 using Height=void(__thiscall*)(void*,float*);using Measure=float(__thiscall*)(void*);reinterpret_cast<Height>(height.code)(owner,original.data());original[3]=reinterpret_cast<Measure>(measure.code)(entity);
 if(entityCalls!=2||rootCalls!=unsigned(eyeFound?2:1)||anchorCalls!=1||pointCalls!=1||stringCreates!=1||stringDestroys!=1)throw std::runtime_error("Hero geometry observer counts");
 std::array<float,3> root={values[0],values[1],values[2]},eye={values[3],values[4],values[5]},anchor={values[6],values[7],values[8]},camera={values[9],values[10],values[11]};auto modeled=slopport::cameraHeroGeometry(root,eye,eyeFound,anchor,camera);
 std::printf("%u\t%u",index,precision==0x200?53:64);for(float x:original)std::printf("\t%u",slopport::sphereBits(x));for(float x:modeled)std::printf("\t%u",slopport::sphereBits(x));std::printf("\n");for(unsigned i=0;i<4;++i)if(!equal(original[i],modeled[i]))++mismatches;
 __asm fldcw previous
 }++index;
 }
 std::fprintf(stderr,"hero_geometry_cases=%u mismatches=%u\n",index,mismatches);return mismatches?1:0;
}catch(const std::exception& e){std::fprintf(stderr,"FAIL %s\n",e.what());return 1;}}
