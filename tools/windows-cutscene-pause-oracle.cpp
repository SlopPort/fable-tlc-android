// Executes only the original non-clock GamePause body with authored engine spies.
#include "windows-oracle-support.hpp"
static int pumps,sounds,checks,skipAfter,timecode;
static void __fastcall pump(void*,void*){++pumps;}
static void __fastcall sound(void*,int){++sounds;}
static bool __cdecl skipped(){++checks;return skipAfter>=0&&checks>skipAfter;}
__declspec(naked) static void invoke(void*,void*){
 __asm {
  mov eax,dword ptr [esp+4]
  mov edx,dword ptr [esp+8]
  push ebp
  push esi
  mov ebp,edx
  mov esi,-1
  call eax
  pop esi
  pop ebp
  ret
 }
}

int main(int argc,char** argv){try{
 static_assert(sizeof(void*)==4,"Requires x86 Windows");if(argc!=2)return 2;
 const auto retail=loadRetail(argv[1]);constexpr unsigned start=0xcc89f4,end=0xcc8a8a;
 auto release=[](uint8_t* p){if(p)VirtualFree(p,0,MEM_RELEASE);};
 std::unique_ptr<uint8_t,decltype(release)> code(static_cast<uint8_t*>(VirtualAlloc(nullptr,4096,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE)),release);
 if(!code)throw std::runtime_error("Cannot allocate oracle page");std::memset(code.get(),0xcc,4096);std::memcpy(code.get(),mapped(retail,start,end-start),end-start);code.get()[0x100]=0xc3;
 void* table[8]{};table[7]=reinterpret_cast<void*>(&pump);void** api=table;void* apiObject=&api;
 float fifteen,one;std::memcpy(&fifteen,mapped(retail,0x124e640,4),4);std::memcpy(&one,mapped(retail,0x122ded8,4),4);
 unsigned relocated=0;
 for(size_t offset=0;offset+4<=end-start;++offset){
  uint32_t value;std::memcpy(&value,code.get()+offset,4);uintptr_t replacement=0;
  if(value==0x143e8f8)replacement=reinterpret_cast<uintptr_t>(&apiObject);
  if(value==0x13b83c8)replacement=reinterpret_cast<uintptr_t>(&timecode);
  if(value==0x124e640)replacement=reinterpret_cast<uintptr_t>(&fifteen);
  if(value==0x122ded8)replacement=reinterpret_cast<uintptr_t>(&one);
  if(replacement){uint32_t bits=uint32_t(replacement);std::memcpy(code.get()+offset,&bits,4);++relocated;offset+=3;}
 }
 if(relocated!=10)throw std::runtime_error("Unexpected absolute reference count");
 auto relative=[&](unsigned site,unsigned size,uintptr_t target){uint32_t rel=uint32_t(target-reinterpret_cast<uintptr_t>(code.get()+site-start+size));std::memcpy(code.get()+site-start+size-4,&rel,4);};
 relative(0xcc8a0e,5,reinterpret_cast<uintptr_t>(&sound));relative(0xcc8a36,5,reinterpret_cast<uintptr_t>(&skipped));relative(0xcc8a5c,5,reinterpret_cast<uintptr_t>(&sound));
 relative(0xcc8a3d,6,reinterpret_cast<uintptr_t>(code.get()+0x100));relative(0xcc8a85,5,reinterpret_cast<uintptr_t>(code.get()+0x100));
 DWORD old;if(!VirtualProtect(code.get(),4096,PAGE_EXECUTE_READ,&old)||!FlushInstructionCache(GetCurrentProcess(),code.get(),4096))throw std::runtime_error("Cannot enable bounded execution");
 const float durations[]={-1,0,.1f,.5f,1,1.05f,2};
 for(float duration:durations)for(unsigned enabled=0;enabled<2;++enabled)for(int stop:{-1,0,2})for(int initial:{-1,0}){
  uint8_t bytes[256]{};auto frame=bytes+32;std::memcpy(frame+0x7c,&duration,4);frame[0x67]=uint8_t(enabled);
  pumps=sounds=checks=0;timecode=initial;skipAfter=stop;invoke(code.get(),frame);
  unsigned bits;std::memcpy(&bits,&duration,4);
  std::printf("%u\t%u\t%d\t%d\t%d\t%d\t%d\t%d\n",bits,enabled,stop,initial,pumps,sounds,checks,timecode);
 }
 return 0;
}catch(const std::exception& e){std::fprintf(stderr,"FAIL: %s\n",e.what());return 1;}}
