// Executes original word-predicate functions with authored CCharString storage.
#include "windows-oracle-support.hpp"
struct Node {const char* text;};
struct String {Node* node;};
static Node literal;
static void* __fastcall construct(String* out,void*,const char* text,int length){
 if(length!=-1)throw std::runtime_error("Unexpected string construction");literal.text=text;out->node=&literal;return out;
}
static void __fastcall destruct(void*,void*){}
static unsigned invoke(void* code,String* token){unsigned result;
 __asm {
  mov ecx,token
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
 std::unique_ptr<uint8_t,decltype(release)> page(static_cast<uint8_t*>(VirtualAlloc(nullptr,4096,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE)),release);
 if(!page)throw std::runtime_error("Cannot allocate oracle page");std::memset(page.get(),0xcc,4096);
 const unsigned starts[]={0xcbedba,0xcbee0c};
 for(unsigned index=0;index<2;++index){
  unsigned start=starts[index];uint8_t* code=page.get()+index*0x100;std::memcpy(code,mapped(retail,start,82),82);
  auto call=[&](unsigned offset,uintptr_t target){if(code[offset]!=0xe8)throw std::runtime_error("Unexpected call boundary");uint32_t rel=uint32_t(target-reinterpret_cast<uintptr_t>(code+offset+5));std::memcpy(code+offset+1,&rel,4);};
  call(17,reinterpret_cast<uintptr_t>(&construct));call(54,reinterpret_cast<uintptr_t>(&_stricmp));call(72,reinterpret_cast<uintptr_t>(&destruct));
  unsigned relocated=0;for(unsigned offset=0;offset+4<=82;++offset){
   uint32_t value;std::memcpy(&value,code+offset,4);
   if(value==0x12c1860||value==0x12c1868||value==0x129aaf4){uint32_t ptr=reinterpret_cast<uint32_t>(mapped(retail,value,1));std::memcpy(code+offset,&ptr,4);++relocated;offset+=3;}
  }if(relocated!=2)throw std::runtime_error("Unexpected string reference count");
 }
 DWORD old;if(!VirtualProtect(page.get(),4096,PAGE_EXECUTE_READ,&old)||!FlushInstructionCache(GetCurrentProcess(),page.get(),4096))throw std::runtime_error("Cannot enable bounded execution");
 const char* values[]={"true","TRUE","True","false","FALSE","False","0","1","","yes","no"," false ","truex","falsex","null","NULL"};
 for(unsigned i=0;i<17;++i){Node node{i<16?values[i]:""};String token{i<16?&node:nullptr};std::printf("%u\t%u\t%u\n",i,invoke(page.get(),&token),invoke(page.get()+0x100,&token));}
 return 0;
}catch(const std::exception& e){std::fprintf(stderr,"FAIL: %s\n",e.what());return 1;}}
