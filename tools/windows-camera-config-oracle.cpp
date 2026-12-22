// Original camera scalar configuration and original CRT integer conversion.
#include "windows-oracle-support.hpp"
#include "../native/scripted-camera-config.hpp"
#include "../native/sphere-mapping.hpp"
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


__declspec(naked) static void configure(void*,void*,float,int*){__asm {
 push ebp
 push esi
 push edi
 sub esp,80h
 mov esi,dword ptr [esp+94h]
 mov eax,dword ptr [esp+98h]
 mov dword ptr [esp+74h],eax
 call dword ptr [esp+90h]
 mov edi,dword ptr [esp+9ch]
 mov dword ptr [edi],ebp
 mov eax,dword ptr [esp+68h]
 mov dword ptr [edi+4],eax
 add esp,80h
 pop edi
 pop esi
 pop ebp
 ret
}}
int main(int argc,char** argv){try{
 if(argc!=3)return 2;auto retail=loadRetail(argv[1]);int frequency=0;
 Block config(retail,0x89e279,0x89e2c6,true),convert(retail,0xbfea70,0xbfeae5,false);
 config.call(0x89e282,reinterpret_cast<uintptr_t>(convert.code));config.replace(0x1375550,reinterpret_cast<uintptr_t>(&frequency),1);
 for(unsigned address:{0x1238e00u,0x122dedcu,0x12783a0u})config.replace(address,reinterpret_cast<uintptr_t>(mapped(retail,address,4)),address==0x1238e00?2:1);
 config.enable();convert.enable();std::ifstream input(argv[2]);unsigned index=0,mismatches=0;uint32_t fov,transition,overrideWord;
 while(input>>fov>>transition>>overrideWord>>frequency){uint8_t component[160]{};std::memcpy(component+0x10,&fov,4);std::memcpy(component+0x7c,&transition,4);
 for(unsigned precision:{0x200u,0x300u}){unsigned short previous,current;__asm fnstcw previous
 current=static_cast<unsigned short>((previous&~0xf00u)|precision);__asm fldcw current
 int observed[2];configure(config.code,component,slopport::sphereFloat(overrideWord),observed);
 auto modeled=slopport::cameraConfig(slopport::sphereFloat(fov),slopport::sphereFloat(transition),slopport::sphereFloat(overrideWord),frequency,precision==0x200?53:64);
 std::printf("%u\t%u\t%d\t%u\t%d\t%u\n",index,precision==0x200?53:64,observed[0],uint32_t(observed[1]),modeled.duration,slopport::sphereBits(modeled.fovTurns));
 if(observed[0]!=modeled.duration||uint32_t(observed[1])!=slopport::sphereBits(modeled.fovTurns))++mismatches;
 __asm fldcw previous
 }++index;
 }
 std::fprintf(stderr,"config_cases=%u mismatches=%u\n",index,mismatches);return mismatches?1:0;
}catch(const std::exception& e){std::fprintf(stderr,"FAIL %s\n",e.what());return 1;}}
