// Executes original lexical control flow with authored string storage primitives.
#include "windows-oracle-support.hpp"
#include <unordered_map>
static std::unordered_map<void*,std::string> strings;
static void __fastcall init(void* out,void*){strings[out].clear();}
static void __fastcall destroy(void* out,void*){strings.erase(out);}
static unsigned __fastcall length(void* self,void*){return unsigned(strings[self].size());}
static int __fastcall findChar(void* self,void*,int ch){auto at=strings[self].find(char(ch));return at==std::string::npos?-1:int(at);}
static const char* __fastcall chars(void* self,void*){return strings[self].c_str();}
static void* __fastcall substring(void* self,void*,void* out,int first,int end){auto& text=strings[self];if(first<0||end<first||size_t(end)>text.size())throw std::runtime_error("Substring fixture boundary");strings[out]=text.substr(size_t(first),size_t(end-first));return out;}
static void* __fastcall assign(void* out,void*,void* source){strings[out]=strings[source];return out;}
static void* __fastcall empty(void* out,void*,const char*){strings[out].clear();return out;}
static void __fastcall append(void* self,void*,int ch){strings[self].push_back(char(ch));}
__declspec(naked) static void invoke(void*,void*){
 __asm {
  mov eax,dword ptr [esp+4]
  mov edx,dword ptr [esp+8]
  push ebp
  push ebx
  push esi
  push edi
  mov ebp,edx
  xor edi,edi
  call eax
  pop edi
  pop esi
  pop ebx
  pop ebp
  ret
 }
}
static void hex(const std::string& value){for(unsigned char ch:value)std::printf("%02x",unsigned(ch));}
int main(int argc,char** argv){try{
 static_assert(sizeof(void*)==4,"Requires x86");if(argc!=4)return 2;auto retail=loadRetail(argv[1]);constexpr unsigned start=0xcc0216,end=0xcc03b5;
 auto release=[](uint8_t* p){if(p)VirtualFree(p,0,MEM_RELEASE);};std::unique_ptr<uint8_t,decltype(release)> code(static_cast<uint8_t*>(VirtualAlloc(nullptr,4096,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE)),release);
 if(!code)throw std::runtime_error("Allocation failed");std::memset(code.get(),0xcc,4096);std::memcpy(code.get(),mapped(retail,start,end-start),end-start);code.get()[end-start]=0xc3;
 auto relocate=[&](unsigned site,uintptr_t target){if(code.get()[site-start]!=0xe8)throw std::runtime_error("Expected call");uint32_t rel=uint32_t(target-reinterpret_cast<uintptr_t>(code.get()+site-start+5));std::memcpy(code.get()+site-start+1,&rel,4);};
 for(unsigned site:{0xcc0219u,0xcc0224u})relocate(site,reinterpret_cast<uintptr_t>(&init));
 for(unsigned site:{0xcc0237u,0xcc0247u})relocate(site,reinterpret_cast<uintptr_t>(&findChar));
 for(unsigned site:{0xcc0262u,0xcc02d1u,0xcc03a8u})relocate(site,reinterpret_cast<uintptr_t>(&length));
 for(unsigned site:{0xcc0274u,0xcc02e5u})relocate(site,reinterpret_cast<uintptr_t>(&substring));
 for(unsigned site:{0xcc027du,0xcc02eeu})relocate(site,reinterpret_cast<uintptr_t>(&assign));
 for(unsigned site:{0xcc0288u,0xcc02f9u})relocate(site,reinterpret_cast<uintptr_t>(&destroy));
 for(unsigned site:{0xcc0298u,0xcc02a9u,0xcc032fu,0xcc034cu,0xcc0372u,0xcc0389u})relocate(site,reinterpret_cast<uintptr_t>(&chars));
 for(unsigned site:{0xcc02b9u,0xcc039au})relocate(site,reinterpret_cast<uintptr_t>(&append));relocate(0xcc030b,reinterpret_cast<uintptr_t>(&empty));
 DWORD old;if(!VirtualProtect(code.get(),4096,PAGE_EXECUTE_READ,&old)||!FlushInstructionCache(GetCurrentProcess(),code.get(),4096))throw std::runtime_error("Cannot enable block");
 uint8_t bytes[8192]{};auto frame=bytes+4096;uint32_t lineObject=0;void* active=&lineObject;std::memcpy(frame-0x38,&active,4);
 std::ifstream input(argv[2]);if(!input)throw std::runtime_error("Missing fixtures");std::string line;unsigned index=0;const unsigned resetIndex=unsigned(std::stoul(argv[3]));
 while(std::getline(input,line)){if(line.size()>32768)throw std::runtime_error("Fixture limit");if(index==resetIndex)strings.clear();strings[active]=line;invoke(code.get(),frame);
  std::printf("%u",index++);std::printf("\t");hex(strings[frame-0xdc]);std::printf("\t");hex(strings[frame+0x60]);for(unsigned i=0;i<12;++i){std::printf("\t");hex(strings[frame+0x28+4*i]);}std::printf("\n");
 }
 return 0;
}catch(const std::exception& e){std::fprintf(stderr,"FAIL: %s\n",e.what());return 1;}}
