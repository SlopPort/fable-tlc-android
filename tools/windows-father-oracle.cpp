// Test-only x86 Windows runner for two bounded blocks from the user's executable.
// Retail bytes are read at runtime, never embedded in source or shipped in APK.
#include "windows-oracle-support.hpp"
static uint32_t invoke(void* code,void* entity) {
 uint32_t result;
 __asm {
  push esi
  mov esi, entity
  mov eax, code
  call eax
  mov result, eax
  pop esi
 }
 return result;
}
int main(int argc,char** argv) {
 static_assert(sizeof(void*)==4,"Oracle must run as x86 Windows");
 if(argc!=2&&(argc!=4||std::strcmp(argv[2],"--replay"))){std::fprintf(stderr,"usage: windows-father-oracle Fable.exe [--replay inputs.txt]\n");return 2;}
 try {
  unsigned initial=0;std::vector<unsigned> events;
  if(argc==4) {
   std::ifstream replay(argv[3]);std::string magic;
   if(!(replay>>magic)||magic!="SLOPPORT_FATHER_REPLAY_1")throw std::runtime_error("Invalid replay protocol");
   auto number=[&]()->unsigned {std::string token;if(!(replay>>token)||token.empty()||token.size()>5||token.find_first_not_of("0123456789")!=std::string::npos)throw std::runtime_error("Invalid replay integer");return unsigned(std::stoul(token));};
   initial=number();unsigned count=number();if(initial>255||count>4096)throw std::runtime_error("Replay input bounds exceeded");
   for(unsigned i=0;i<count;++i){unsigned value=number();if(value>1)throw std::runtime_error("Unknown replay input");events.push_back(value);}
   if(replay>>magic)throw std::runtime_error("Trailing replay data");
  }
  auto file=loadRetail(argv[1]);
  auto release=[](uint8_t* p){if(p)VirtualFree(p,0,MEM_RELEASE);};
  std::unique_ptr<uint8_t,decltype(release)> page(static_cast<uint8_t*>(VirtualAlloc(nullptr,4096,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE)),release);
  if(!page)throw std::runtime_error("Cannot allocate private oracle page");
  std::memset(page.get(),0xcc,4096);
  // Only these two original blocks execute. All exits stop in authored test stubs.
  std::memcpy(page.get()+0x78a,mapped(file,0x00db878a,14),14);
  std::memcpy(page.get()+0x91e,mapped(file,0x00db891e,7),7);
  const uint8_t gateFalse[]={0x31,0xc0,0xc3}; // authored: xor eax,eax; ret
  const uint8_t gateTrue[]={0xb8,1,0,0,0,0xc3}; // authored: mov eax,1; ret
  std::memcpy(page.get()+0x798,gateFalse,sizeof(gateFalse));
  std::memcpy(page.get()+0xaee,gateTrue,sizeof(gateTrue));
  page.get()[0x925]=0xc3; // authored return after original store
  DWORD previous;if(!VirtualProtect(page.get(),4096,PAGE_EXECUTE_READ,&previous)||!FlushInstructionCache(GetCurrentProcess(),page.get(),4096))throw std::runtime_error("Cannot enable oracle execution");
  uint8_t parent[256],entity[32],parentBefore[256],entityBefore[32];
  auto reset=[&](unsigned flag) {
   std::memset(parent,0xa5,sizeof(parent));std::memset(entity,0x5a,sizeof(entity));parent[0x52]=uint8_t(flag);
   uint32_t pointer=reinterpret_cast<uint32_t>(parent);std::memcpy(entity+0x14,&pointer,4);
  };
  auto step=[&](unsigned commit,unsigned index,bool replay) {
   unsigned flag=parent[0x52];
   std::memcpy(parentBefore,parent,sizeof(parent));std::memcpy(entityBefore,entity,sizeof(entity));
   uint32_t skipped=invoke(page.get()+0x78a,entity);
   if(skipped>1||std::memcmp(parent,parentBefore,sizeof(parent))||std::memcmp(entity,entityBefore,sizeof(entity)))throw std::runtime_error("Unexpected original gate side effect");
   if(!skipped&&commit)invoke(page.get()+0x91e,entity);
   uint32_t skippedAfter=invoke(page.get()+0x78a,entity);
   parentBefore[0x52]=parent[0x52];
   if(skippedAfter>1||std::memcmp(parent,parentBefore,sizeof(parent))||std::memcmp(entity,entityBefore,sizeof(entity)))throw std::runtime_error("Unexpected original commit side effect");
   if(replay)std::printf("%u\t",index);
   std::printf("%u\t%u\t%u\t%u\t%u\n",flag,commit,!skipped,unsigned(parent[0x52]),!skippedAfter);
  };
  if(argc==4) {
   reset(initial);for(unsigned i=0;i<events.size();++i)step(events[i],i,true);
  } else {
   for(unsigned flag=0;flag<256;++flag)for(unsigned commit=0;commit<2;++commit){reset(flag);step(commit,0,false);}
  }
  return 0;
 }catch(const std::exception& e){std::fprintf(stderr,"FAIL: %s\n",e.what());return 1;}
}
