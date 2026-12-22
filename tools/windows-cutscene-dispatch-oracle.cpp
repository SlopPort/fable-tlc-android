// Executes all184 original prefix-comparison blocks; handlers are never entered.
#include "windows-oracle-support.hpp"
#include <unordered_map>
#include <sstream>
static std::unordered_map<void*,std::string> strings;
static void* __fastcall construct(void* out,void*,const char* text,int){strings[out]=text;return out;}
static unsigned __fastcall length(void* self,void*){return unsigned(strings[self].size());}
static const char* __fastcall chars(void* self,void*){return strings[self].c_str();}
__declspec(naked) static int invoke(void*,void*){
 __asm {
  mov eax,dword ptr [esp+4]
  mov edx,dword ptr [esp+8]
  push ebp
  push ebx
  push esi
  push edi
  mov ebp,edx
  mov edi,-1
  call eax
  pop edi
  pop esi
  pop ebx
  pop ebp
  ret
 }
}
struct Block {
 uint8_t* code;unsigned start,end;std::string verb;
 Block(const std::vector<uint8_t>& retail,unsigned a,unsigned b,const std::string& name):start(a),end(b),verb(name){code=static_cast<uint8_t*>(VirtualAlloc(nullptr,4096,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE));if(!code||b<=a||b-a>512)throw std::runtime_error("Invalid block");std::memcpy(code,mapped(retail,a,b-a),b-a);const uint8_t finish[]={0x83,0xc4,0x0c,0xc3};std::memcpy(code+b-a,finish,4);}
 ~Block(){VirtualFree(code,0,MEM_RELEASE);}
 void call(unsigned site,uintptr_t target){if(code[site-start]!=0xe8)throw std::runtime_error("Expected call");uint32_t rel=uint32_t(target-reinterpret_cast<uintptr_t>(code+site-start+5));std::memcpy(code+site-start+1,&rel,4);}
 void enable(){DWORD old;if(!VirtualProtect(code,4096,PAGE_EXECUTE_READ,&old)||!FlushInstructionCache(GetCurrentProcess(),code,4096))throw std::runtime_error("Cannot enable block");}
};
int main(int argc,char** argv){try{
 static_assert(sizeof(void*)==4,"Requires x86");if(argc!=4)return 2;auto retail=loadRetail(argv[1]);std::ifstream table(argv[2]),input(argv[3]);if(!table||!input)throw std::runtime_error("Missing fixtures");
 std::vector<std::unique_ptr<Block>> blocks;std::string row;
 while(std::getline(table,row)){std::istringstream fields(row);unsigned start,end,literalSite,literalVA,sites[5];std::string verb;if(!(fields>>start>>end>>literalSite>>literalVA>>verb>>sites[0]>>sites[1]>>sites[2]>>sites[3]>>sites[4]))throw std::runtime_error("Bad block metadata");
  if(std::strcmp(reinterpret_cast<const char*>(mapped(retail,literalVA,verb.size()+1)),verb.c_str()))throw std::runtime_error("Retail verb differs");
  auto block=std::make_unique<Block>(retail,start,end,verb);if(block->code[literalSite-start]!=0x68)throw std::runtime_error("Expected literal push");uint32_t ptr=uint32_t(reinterpret_cast<uintptr_t>(block->verb.c_str()));std::memcpy(block->code+literalSite-start+1,&ptr,4);
  uintptr_t calls[]={reinterpret_cast<uintptr_t>(&construct),reinterpret_cast<uintptr_t>(&length),reinterpret_cast<uintptr_t>(&chars),reinterpret_cast<uintptr_t>(&chars),reinterpret_cast<uintptr_t>(&std::strncmp)};
  for(unsigned i=0;i<5;++i)block->call(sites[i],calls[i]);block->enable();blocks.push_back(std::move(block));
 }
 if(blocks.size()!=184)throw std::runtime_error("Incomplete comparison vocabulary");uint8_t bytes[8192]{};auto frame=bytes+4096;unsigned index=0;
 while(std::getline(input,row)){strings[frame+0x60]=row;const char* result="";for(auto& block:blocks)if(invoke(block->code,frame)==0){result=block->verb.c_str();break;}std::printf("%u\t%s\n",index++,result);}
 return 0;
}catch(const std::exception& e){std::fprintf(stderr,"FAIL: %s\n",e.what());return 1;}}
