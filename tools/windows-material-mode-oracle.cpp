// Executes only the closed, 111-byte retail mode-selection block on own records.
#include "windows-oracle-support.hpp"
static __declspec(naked) unsigned invoke(void*,void*,unsigned){
 __asm {
  push ebx
  push edi
  mov eax,[esp+12]
  mov edi,[esp+16]
  mov ebx,[esp+20]
  call eax
  mov eax,edi
  pop edi
  pop ebx
  ret
 }
}
int main(int argc,char** argv){try{
 static_assert(sizeof(void*)==4,"x86 oracle required");
 if(argc!=2)throw std::runtime_error("Expected pinned executable");
 auto retail=loadRetail(argv[1]);
 auto release=[](uint8_t* p){if(p)VirtualFree(p,0,MEM_RELEASE);};
 std::unique_ptr<uint8_t,decltype(release)> code(static_cast<uint8_t*>(VirtualAlloc(nullptr,4096,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE)),release);
 if(!code)throw std::runtime_error("Code allocation failed");
 std::memcpy(code.get(),mapped(retail,0xba17be,111),111);code.get()[111]=0xc3;
 DWORD old;if(!VirtualProtect(code.get(),4096,PAGE_EXECUTE_READ,&old)||!FlushInstructionCache(GetCurrentProcess(),code.get(),4096))throw std::runtime_error("Code protection failed");
 std::puts("features\tflags\tmode");
 for(unsigned high:{0u,0x80000000u})for(unsigned low=0;low<256;++low)for(unsigned flags:{0u,0x10u,0x200u,0x210u,0xffffffffu}){
  uint8_t material[48],before[48];std::memset(material,0xa7,sizeof(material));unsigned features=high|low;std::memcpy(material+32,&features,4);std::memcpy(before,material,sizeof(material));
  unsigned result=invoke(code.get(),material,flags);if(std::memcmp(material,before,sizeof(material)))throw std::runtime_error("Input or canary modified");
  std::printf("%u\t%u\t%u\n",features,flags,result);
 }
 return 0;
}catch(const std::exception& e){std::fprintf(stderr,"%s\n",e.what());return 1;}}
