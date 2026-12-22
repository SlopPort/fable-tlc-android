// Bounded original facing-angle/RHS construction; authored modulo/acos CRT boundaries.
#include "windows-oracle-support.hpp"
#include "../native/camera-view-install.hpp"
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



static uintptr_t pointCode,rollCode,fovCode;static unsigned pointCalls,rollCalls,fovCalls,entityCalls,measureCalls;static bool present;static uint8_t entity[256];static float measurement;
__declspec(naked) static void observePoint(){__asm {inc pointCalls
 jmp dword ptr [pointCode]
}}
__declspec(naked) static void observeRoll(){__asm {inc rollCalls
 jmp dword ptr [rollCode]
}}
__declspec(naked) static void observeFov(){__asm {inc fovCalls
 jmp dword ptr [fovCode]
}}
static void* __fastcall getEntity(void*,void*){++entityCalls;return present?entity:nullptr;}
static float __fastcall getMeasurement(void*,void*){++measureCalls;return measurement;}
static void put(void* base,unsigned offset,const void* source,unsigned size){std::memcpy(static_cast<uint8_t*>(base)+offset,source,size);}
static uint32_t word(const void* base,unsigned offset){uint32_t out;std::memcpy(&out,static_cast<const uint8_t*>(base)+offset,4);return out;}
static bool equal(uint32_t a,uint32_t b,bool computed){float x=slopport::sphereFloat(a),y=slopport::sphereFloat(b);return a==b||(computed&&((std::isnan(x)&&std::isnan(y))||(std::isfinite(x)&&std::isfinite(y)&&std::abs(x-y)<=1e-12f)));}
int main(int argc,char** argv){try{
 if(argc!=3)return 2;auto retail=loadRetail(argv[1]);
Block point(retail,0xa0c2b0,0xa0c380,false),unit(retail,0xa14440,0xa1447d,false),fov(retail,0xa0bed0,0xa0bf00,false),roll(retail,0x84cd10,0x84cdd2,false),rotate(retail,0xa13c60,0xa13cd8,false),matrix(retail,0xa55f90,0xa56093,false),basis(retail,0xa0be30,0xa0be74,false);
 for(unsigned site:{0xa0c304u,0xa0c30cu,0xa0c36bu,0xa0c373u})point.call(site,reinterpret_cast<uintptr_t>(unit.code));
 point.replace(0x122dedc,reinterpret_cast<uintptr_t>(mapped(retail,0x122dedc,4)),1);point.replace(0x122ded8,reinterpret_cast<uintptr_t>(mapped(retail,0x122ded8,4)),1);unit.replace(0x122ded8,reinterpret_cast<uintptr_t>(mapped(retail,0x122ded8,4)),1);fov.replace(0x122dedc,reinterpret_cast<uintptr_t>(mapped(retail,0x122dedc,4)),1);
 roll.call(0x84cda2,reinterpret_cast<uintptr_t>(unit.code));roll.call(0x84cdb5,reinterpret_cast<uintptr_t>(rotate.code));roll.call(0x84cdc6,reinterpret_cast<uintptr_t>(basis.code));rotate.call(0xa13c74,reinterpret_cast<uintptr_t>(matrix.code));basis.call(0xa0be63,reinterpret_cast<uintptr_t>(unit.code));basis.call(0xa0be6b,reinterpret_cast<uintptr_t>(unit.code));
 matrix.replace(0x124f2b8,reinterpret_cast<uintptr_t>(mapped(retail,0x124f2b8,8)),1);
 
 Block wrapper(retail,0x87ba90,0x87bbb6,false),getView(retail,0x84d070,0x84d077,false),reset(retail,0x852040,0x852084,false),measure(retail,0x84d8b0,0x84d901,false);
 pointCode=reinterpret_cast<uintptr_t>(point.code);rollCode=reinterpret_cast<uintptr_t>(roll.code);fovCode=reinterpret_cast<uintptr_t>(fov.code);
 wrapper.call(0x87ba99,reinterpret_cast<uintptr_t>(getView.code));wrapper.call(0x87bb3f,reinterpret_cast<uintptr_t>(unit.code));wrapper.call(0x87bb6b,reinterpret_cast<uintptr_t>(&observePoint));wrapper.call(0x87bb77,reinterpret_cast<uintptr_t>(&observeRoll));wrapper.call(0x87bb85,reinterpret_cast<uintptr_t>(&observeFov));wrapper.call(0x87bba3,reinterpret_cast<uintptr_t>(measure.code));wrapper.replace(0x129ba3c,reinterpret_cast<uintptr_t>(mapped(retail,0x129ba3c,4)),2);
 for(unsigned site:{0x84d8bcu,0x84d8d7u,0x84d8ebu})measure.call(site,reinterpret_cast<uintptr_t>(&getEntity));measure.call(0x84d8f2,reinterpret_cast<uintptr_t>(&getMeasurement));measure.replace(0x122ded8,reinterpret_cast<uintptr_t>(mapped(retail,0x122ded8,4)),1);
 for(Block* b:{&point,&unit,&fov,&roll,&rotate,&matrix,&basis,&wrapper,&getView,&reset,&measure})b->enable();
 std::ifstream input(argv[2]);unsigned index=0,exists,flags,type,mismatches=0;
 while(input>>exists>>flags>>type){slopport::CameraViewWords source;for(auto& x:source)input>>x;std::array<float,6> positions;for(auto& x:positions){uint32_t bits;input>>bits;x=slopport::sphereFloat(bits);}uint32_t fovBits,rollBits,measureBits;input>>fovBits>>rollBits>>measureBits;if(!input)throw std::runtime_error("Installation corpus");
 for(unsigned precision:{0x200u,0x300u}){unsigned short previous,current;__asm fnstcw previous
 current=static_cast<unsigned short>((previous&~0xf00u)|precision);__asm fldcw current
 uint8_t manager[320]{},owner[256]{},controller[160]{};uintptr_t vtable[12]{};vtable[8]=reinterpret_cast<uintptr_t>(reset.code);uintptr_t tableAddress=reinterpret_cast<uintptr_t>(vtable),controllerAddress=reinterpret_cast<uintptr_t>(controller),managerAddress=reinterpret_cast<uintptr_t>(manager),ownerAddress=reinterpret_cast<uintptr_t>(owner);
 put(controller,0,&tableAddress,4);put(controller,0x78,positions.data(),12);put(controller,0x6c,positions.data()+3,12);put(controller,0x88,&fovBits,4);put(owner,0x40,&managerAddress,4);put(owner,0xa4,&controllerAddress,4);put(owner,0x88,&rollBits,4);put(manager,4,source.data(),56);uint8_t originalController[160];std::memcpy(originalController,controller,sizeof(controller));
 present=exists!=0;entity[0x91]=uint8_t(flags);entity[0x6c]=uint8_t(type);measurement=slopport::sphereFloat(measureBits);pointCalls=rollCalls=fovCalls=entityCalls=measureCalls=0;
 reinterpret_cast<void(__thiscall*)(void*)>(wrapper.code)(owner);
 if(word(controller,0x38)!=ownerAddress||word(controller,0x3c)!=managerAddress||pointCalls!=rollCalls||pointCalls>1||fovCalls!=1)throw std::runtime_error("Wrapper link/call mismatch");
 for(unsigned i=0;i<sizeof(controller);++i)if((i<0x38||i>=0x40)&&controller[i]!=originalController[i])throw std::runtime_error("Controller mutation outside owner links");
 std::array<uint32_t,47> original{};std::memcpy(original.data(),manager+4,56);std::memcpy(original.data()+14,manager+0x3c,56);std::memcpy(original.data()+28,owner+0xb0,56);original[42]=pointCalls;original[43]=manager[0xb0];original[44]=word(owner,0xac);original[45]=entityCalls;original[46]=measureCalls;
 std::array<float,3> eye={positions[0],positions[1],positions[2]},target={positions[3],positions[4],positions[5]};auto modeled=slopport::cameraInstallationWords(slopport::cameraStageView(source,eye,target,fovBits,slopport::sphereFloat(rollBits),exists!=0,uint8_t(flags),uint8_t(type),measurement));
 std::printf("%u\t%u",index,precision==0x200?53:64);for(auto x:original)std::printf("\t%u",x);for(auto x:modeled)std::printf("\t%u",x);std::printf("\n");
 for(unsigned i=0;i<47;++i){bool computed=pointCalls&&((i>=3&&i<9)||(i>=17&&i<23));if(!equal(original[i],modeled[i],computed))++mismatches;}
 __asm fldcw previous
 }++index;
 }
 std::fprintf(stderr,"installation_cases=%u mismatches=%u\n",index,mismatches);return mismatches?1:0;
}catch(const std::exception& e){std::fprintf(stderr,"FAIL %s\n",e.what());return 1;}}
