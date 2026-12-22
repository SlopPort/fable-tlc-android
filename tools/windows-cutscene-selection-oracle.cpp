// Execute bounded original vector-selection and transfer calls with authored spies.
#include "windows-oracle-support.hpp"
static uint8_t* definition;
static unsigned selected,clears,preloads,transfers[8],transferCount;
static void* __fastcall assign(void* dest,void*,const void* source){selected=unsigned(static_cast<const uint8_t*>(source)-definition);std::memcpy(dest,source,12);return dest;}
static void __fastcall clear(void*,void*,unsigned){++clears;}
static void __fastcall preload(void*,unsigned char,void*){++preloads;}
static void __fastcall transfer(void*,void*,const void* source){if(transferCount<8)transfers[transferCount++]=unsigned(static_cast<const uint8_t*>(source)-definition);}
__declspec(naked) static void invoke(void*,void*,void*){
 __asm {
  mov eax,dword ptr [esp+4]
  mov edx,dword ptr [esp+8]
  mov ecx,dword ptr [esp+12]
  push ebp
  push ebx
  push esi
  push edi
  mov ebp,edx
  mov ebx,ecx
  mov esi,-1
  xor edi,edi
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
 Block(const std::vector<uint8_t>& retail,unsigned a,unsigned b):start(a),end(b){code=static_cast<uint8_t*>(VirtualAlloc(nullptr,4096,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE));if(!code)throw std::runtime_error("Allocation failed");std::memset(code,0xcc,4096);std::memcpy(code,mapped(retail,a,b-a),b-a);code[b-a]=0xc3;}
 ~Block(){VirtualFree(code,0,MEM_RELEASE);}
 void call(unsigned site,uintptr_t target){if(code[site-start]!=0xe8)throw std::runtime_error("Expected call");uint32_t rel=uint32_t(target-reinterpret_cast<uintptr_t>(code+site-start+5));std::memcpy(code+site-start+1,&rel,4);}
 void enable(){DWORD old;if(!VirtualProtect(code,4096,PAGE_EXECUTE_READ,&old)||!FlushInstructionCache(GetCurrentProcess(),code,4096))throw std::runtime_error("Cannot enable block");}
};
int main(int argc,char** argv){try{
 static_assert(sizeof(void*)==4,"Requires x86");if(argc!=2)return 2;auto retail=loadRetail(argv[1]);
 uint8_t def[0x9c]{};definition=def;
 for(unsigned off=0x3c;off<0x9c;off+=12){uint32_t values[]={0x1000+off,0x1000+off+8,0x1000+off+8};std::memcpy(def+off,values,12);}
 Block initial(retail,0xcbfd95,0xcbfdce);initial.call(0xcbfdbe,reinterpret_cast<uintptr_t>(&assign));initial.call(0xcbfdc9,reinterpret_cast<uintptr_t>(&assign));
 if(initial.code[0xcbfdc3-initial.start]!=0xeb)throw std::runtime_error("Unexpected initial jump");initial.code[0xcbfdc4-initial.start]=uint8_t(initial.end-0xcbfdc5);initial.enable();
 for(unsigned mode:{0u,1u,2u,255u}){uint8_t bytes[8192]{};auto frame=bytes+4096;frame[0x78]=uint8_t(mode);selected=0;invoke(initial.code,frame,def);std::printf("initial\t%u\t%u\n",mode,selected);}
 Block transition(retail,0xcd17fd,0xcd1844);transition.call(0xcd1819,reinterpret_cast<uintptr_t>(&clear));transition.call(0xcd1828,reinterpret_cast<uintptr_t>(&assign));transition.call(0xcd1837,reinterpret_cast<uintptr_t>(&preload));transition.enable();
 for(unsigned mode:{0u,1u,2u,255u})for(int count:{0,1,2})for(int index:{-1,0,1,2}){
  uint8_t bytes[8192]{};auto frame=bytes+4096;frame[0x78]=uint8_t(mode);uint32_t first=0x2000,last=first+4*count;
  std::memcpy(frame-0x38,&first,4);std::memcpy(frame-0x34,&last,4);std::memcpy(frame-0x48,&index,4);std::memcpy(frame-0x54,&definition,4);
  selected=clears=preloads=0;invoke(transition.code,frame,def);int finalIndex;std::memcpy(&finalIndex,frame-0x48,4);
  std::printf("transition\t%u\t%d\t%d\t%u\t%u\t%u\t%u\t%d\n",mode,count,index,selected,clears,preloads,unsigned(frame[0x78]),finalIndex);
 }
 Block layout(retail,0xf2a1d0,0xf2a23b);for(unsigned site:{0xf2a1deu,0xf2a1e9u,0xf2a1f4u,0xf2a1ffu,0xf2a20au,0xf2a215u,0xf2a223u,0xf2a231u})layout.call(site,reinterpret_cast<uintptr_t>(&transfer));layout.enable();
 using Transfer=void(__thiscall*)(void*,void*);reinterpret_cast<Transfer>(layout.code)(def,nullptr);
 if(transferCount!=8)throw std::runtime_error("Unexpected transfer count");for(unsigned i=0;i<8;++i)std::printf("layout\t%u\t%u\n",i,transfers[i]);
 return 0;
}catch(const std::exception& e){std::fprintf(stderr,"FAIL: %s\n",e.what());return 1;}}
