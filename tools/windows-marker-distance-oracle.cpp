// Test-only original x86 proximity helper; authored object validity/position fixtures.
#include "windows-oracle-support.hpp"
#include <float.h>
struct Thing {void** table;float position[3];bool valid;};
static bool __fastcall valid(Thing* thing,void*){return thing->valid;}
static float* __fastcall position(Thing* thing,void*){return thing->position;}
static unsigned invoke(void* code,Thing* first,Thing* second,float radius){
 unsigned result;
 __asm {
  mov ecx,first
  mov edx,second
  push radius
  mov eax,code
  call eax
  and eax,255
  mov result,eax
 }
 return result;
}
int main(int argc,char** argv){try{
 static_assert(sizeof(void*)==4,"Requires x86 Windows");if(argc!=2)return 2;
 const auto retail=loadRetail(argv[1]);
 auto release=[](uint8_t* p){if(p)VirtualFree(p,0,MEM_RELEASE);};
 std::unique_ptr<uint8_t,decltype(release)> code(static_cast<uint8_t*>(VirtualAlloc(nullptr,4096,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE)),release);
 if(!code)throw std::runtime_error("Cannot allocate oracle page");
 std::memset(code.get(),0xcc,4096);std::memcpy(code.get(),mapped(retail,0xcbe2ff,114),114);
 DWORD old;if(!VirtualProtect(code.get(),4096,PAGE_EXECUTE_READ,&old)||!FlushInstructionCache(GetCurrentProcess(),code.get(),4096))throw std::runtime_error("Cannot enable bounded execution");
 void* table[76]{};table[0x12c/4]=reinterpret_cast<void*>(&valid);table[0x18/4]=reinterpret_cast<void*>(&position);
 const float offsets[][3]={{0,0,0},{1,0,0},{2,0,0},{3,0,0},{0,0,1},{0,0,2},{0,2,0},{1,1,1}};
 for(unsigned mode:{_PC_53,_PC_64}){
  unsigned control;if(_controlfp_s(&control,mode,_MCW_PC))throw std::runtime_error("Cannot select x87 precision");
  for(unsigned flags=0;flags<4;++flags)for(unsigned index=0;index<8;++index){
   Thing marker={table,{3456.f+83.421387f,736.f+206.634155f,13.091315f},bool(flags&1)};
   Thing hero=marker;hero.valid=bool(flags&2);for(unsigned axis=0;axis<3;++axis)hero.position[axis]+=offsets[index][axis];
   unsigned answer=invoke(code.get(),&hero,&marker,2.f);
   std::printf("%u\t%u\t%u\t%u\n",mode,flags,index,answer);
  }
 }
 return 0;
}catch(const std::exception& e){std::fprintf(stderr,"FAIL: %s\n",e.what());return 1;}}
