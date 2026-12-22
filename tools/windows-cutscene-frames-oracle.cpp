// Executes original integer conversion and DoScriptFrame body with authored engine spies.
#include "windows-oracle-support.hpp"
#include <cctype>
struct Node {const char* text;unsigned length;};
struct String {Node* node;};
static int pumps,sounds,timecode;
static void __fastcall pump(void*,void*){++pumps;}
static void __fastcall sound(void*,int code){if(code!=timecode)throw std::runtime_error("Sound timecode order differs");++sounds;}
static unsigned __fastcall length(String* self,void*){return self->node?self->node->length:0;}
__declspec(naked) static void invoke(void*,void*){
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
 uint8_t* code;unsigned start,end;
 Block(const std::vector<uint8_t>& retail,unsigned a,unsigned b,bool appendReturn):start(a),end(b){code=static_cast<uint8_t*>(VirtualAlloc(nullptr,4096,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE));if(!code)throw std::runtime_error("Allocation failed");std::memset(code,0xcc,4096);std::memcpy(code,mapped(retail,a,b-a),b-a);if(appendReturn)code[b-a]=0xc3;}
 ~Block(){VirtualFree(code,0,MEM_RELEASE);}
 void call(unsigned site,uintptr_t target){if(code[site-start]!=0xe8)throw std::runtime_error("Expected call");uint32_t rel=uint32_t(target-reinterpret_cast<uintptr_t>(code+site-start+5));std::memcpy(code+site-start+1,&rel,4);}
 void replace(uint32_t old,uintptr_t target,unsigned expected){unsigned count=0;for(size_t i=0;i+4<=end-start;++i){uint32_t value;std::memcpy(&value,code+i,4);if(value==old){uint32_t ptr=uint32_t(target);std::memcpy(code+i,&ptr,4);++count;i+=3;}}if(count!=expected)throw std::runtime_error("Unexpected absolute reference count");}
 void enable(){DWORD old;if(!VirtualProtect(code,4096,PAGE_EXECUTE_READ,&old)||!FlushInstructionCache(GetCurrentProcess(),code,4096))throw std::runtime_error("Cannot enable block");}
};
int main(int argc,char** argv){try{
 static_assert(sizeof(void*)==4,"Requires x86");if(argc!=2)return 2;auto retail=loadRetail(argv[1]);
 Block integer(retail,0x99e7f0,0x99e86a,false);char empty[8]{};integer.replace(0x129aaf4,reinterpret_cast<uintptr_t>(empty),2);integer.call(0x99e82e,reinterpret_cast<uintptr_t>(&isdigit));integer.enable();
 using Convert=int(__thiscall*)(String*);auto convert=reinterpret_cast<Convert>(integer.code);
 const char* values[]={nullptr,"","0","1","-1","+2","1.9",".9","1e2","a1b2","0x10","1 2","--2","1-2","abc","-","+","2147483647","2147483648","4294967295","4294967296","-2147483648","-4294967295","999999999999999999999999999999","01","2x0"," 3 ","+3","-0","1	2","12.-3"};
 for(unsigned i=0;i<sizeof(values)/sizeof(values[0]);++i){Node node{values[i]?values[i]:"",values[i]?unsigned(std::strlen(values[i])):0};String token{values[i]?&node:nullptr};std::printf("int\t%u\t%d\n",i,convert(&token));}
 Block frames(retail,0xcc70d5,0xcc7122,true);frames.call(0xcc70db,reinterpret_cast<uintptr_t>(&length));frames.call(0xcc70e7,reinterpret_cast<uintptr_t>(integer.code));frames.call(0xcc710c,reinterpret_cast<uintptr_t>(&sound));
 void* table[8]{};table[7]=reinterpret_cast<void*>(&pump);void** api=table;void* apiObject=&api;frames.replace(0x143e8f8,reinterpret_cast<uintptr_t>(&apiObject),1);frames.replace(0x13b83c8,reinterpret_cast<uintptr_t>(&timecode),3);frames.enable();
 const unsigned indexes[]={0,1,2,3,4,6,9,12,17,25,27};
 for(unsigned index:indexes){Node node{values[index]?values[index]:"",values[index]?unsigned(std::strlen(values[index])):0};String token{values[index]?&node:nullptr};int count=node.length?convert(&token):1;if(count>64)continue;
  for(unsigned enabled=0;enabled<2;++enabled)for(int initial:{-2,-1,0,2147483647}){
   uint8_t bytes[8192]{};auto frame=bytes+4096;std::memcpy(frame+0x28,&token,4);frame[0x67]=uint8_t(enabled);pumps=sounds=0;timecode=initial;invoke(frames.code,frame);
   std::printf("frames\t%u\t%u\t%d\t%d\t%d\t%d\n",index,enabled,initial,pumps,sounds,timecode);
  }
 }
 return 0;
}catch(const std::exception& e){std::fprintf(stderr,"FAIL: %s\n",e.what());return 1;}}
