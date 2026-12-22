// Bounded x86 execution of the original post-attack prefix with authored API spies.
// Retail instructions and strings are read from the user's EXE at runtime only.
#include "windows-oracle-support.hpp"
struct StringView { const char* text; };
struct Event { unsigned slot; const char* text; unsigned value; };
static Event events[4];
static unsigned count=0;
static void record(unsigned slot,const char* text,unsigned value){
 if(count>=4)throw std::runtime_error("Unexpected extra API call");
 events[count++]={slot,text,value};
}
static void* __fastcall makeString(void* object,void*,const char* text,int length){
 if(length!=-1)throw std::runtime_error("Unexpected string length");
 static_cast<StringView*>(object)->text=text;return object;
}
static void __fastcall releaseString(void*,void*){}
static void __fastcall section450(void*,void*,const StringView* section){record(0x450,section->text,0);}
static void __fastcall section460(void*,void*,const StringView* section,unsigned flag){record(0x460,section->text,flag);}
static void __fastcall hourA18(void*,void*,float hour){unsigned bits;std::memcpy(&bits,&hour,4);record(0xa18,"",bits);}
static void __fastcall environmentA40(void*,void*,const StringView* environment,unsigned flag){record(0xa40,environment->text,flag);}
static void invoke(void* code,void* quest){
 __asm {
  mov ecx,quest
  mov eax,code
  call eax
 }
}
int main(int argc,char** argv){
 static_assert(sizeof(void*)==4,"Requires x86 Windows");
 if(argc!=2)return 2;
 try{
  const auto file=loadRetail(argv[1]);
  constexpr unsigned start=0x00dbe3c0,end=0x00dbe456;
  auto release=[](uint8_t* p){if(p)VirtualFree(p,0,MEM_RELEASE);};
  std::unique_ptr<uint8_t,decltype(release)> page(static_cast<uint8_t*>(VirtualAlloc(nullptr,4096,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE)),release);
  if(!page)throw std::runtime_error("Cannot allocate oracle page");
  std::memset(page.get(),0xcc,4096);std::memcpy(page.get(),mapped(file,start,end-start),end-start);
  // Stop before objective/cutscene logic. Restore the original prefix's stack frame.
  const uint8_t epilogue[]={0x5f,0x5e,0x83,0xc4,0x10,0xc3};
  std::memcpy(page.get()+end-start,epilogue,sizeof(epilogue));
  auto patchCall=[&](unsigned address,uintptr_t target){
   size_t offset=address-start;if(page.get()[offset]!=0xe8)throw std::runtime_error("Call boundary mismatch");
   uint32_t relative=uint32_t(target-reinterpret_cast<uintptr_t>(page.get()+offset+5));std::memcpy(page.get()+offset+1,&relative,4);
  };
  for(unsigned address:{0xdbe3d2,0xdbe3fb,0xdbe436})patchCall(address,reinterpret_cast<uintptr_t>(&makeString));
  for(unsigned address:{0xdbe3eb,0xdbe416,0xdbe451})patchCall(address,reinterpret_cast<uintptr_t>(&releaseString));
  for(auto pair:std::vector<std::pair<unsigned,unsigned>>{{0xdbe3c9,0x12d826c},{0xdbe3f2,0x12d9cb4},{0xdbe42d,0x12d9d7c}}){
   size_t offset=pair.first-start;if(page.get()[offset]!=0x68)throw std::runtime_error("String boundary mismatch");
   uint32_t pointer=reinterpret_cast<uint32_t>(mapped(file,pair.second,1));std::memcpy(page.get()+offset+1,&pointer,4);
  }
  DWORD old;if(!VirtualProtect(page.get(),4096,PAGE_EXECUTE_READ,&old)||!FlushInstructionCache(GetCurrentProcess(),page.get(),4096))throw std::runtime_error("Cannot enable bounded execution");
  void* table[0xa44/4]{};table[0x450/4]=reinterpret_cast<void*>(&section450);table[0x460/4]=reinterpret_cast<void*>(&section460);table[0xa18/4]=reinterpret_cast<void*>(&hourA18);table[0xa40/4]=reinterpret_cast<void*>(&environmentA40);
  void** api=table;uint8_t quest[0x44]{};void* apiObject=&api;std::memcpy(quest+0x40,&apiObject,4);
  for(unsigned repeat=0;repeat<3;++repeat){
   count=0;invoke(page.get(),quest);if(count!=4)throw std::runtime_error("Incomplete original trace");
   for(unsigned i=0;i<count;++i)std::printf("%u\t%u\t%u\t%s\t%u\n",repeat,i,events[i].slot,events[i].text,events[i].value);
  }
  return 0;
 }catch(const std::exception& e){std::fprintf(stderr,"FAIL: %s\n",e.what());return 1;}
}
