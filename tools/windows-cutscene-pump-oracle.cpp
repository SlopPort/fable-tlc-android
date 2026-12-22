// Executes original integer conversion and DoScriptFrame body with authored engine spies.
#include "windows-oracle-support.hpp"
#include <cctype>
static std::vector<std::string> events;
static int checks,skipAfter;
static bool __cdecl skipped(){++checks;return skipAfter>=0&&checks>skipAfter;}
struct Node {const char* text;unsigned length;};
struct String {Node* node;};
static int pumps,sounds,timecode;
static void __fastcall pump(void*,void*){++pumps;events.push_back("F");}
static void __fastcall sound(void*,int code){if(code!=timecode)throw std::runtime_error("Sound timecode order differs");++sounds;events.push_back("S:"+std::to_string(code));}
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
  mov esi,-1
  call eax
  pop edi
  pop esi
  pop ebx
  pop ebp
  ret
 }
}
static Node literal;
static void* __fastcall construct(String* out,void*,const char* text,int){literal={text,unsigned(std::strlen(text))};out->node=&literal;return out;}
static void __fastcall destruct(void*,void*){}
struct Block {
 uint8_t* code;unsigned start,end;
 Block(const std::vector<uint8_t>& retail,unsigned a,unsigned b,bool appendReturn):start(a),end(b){code=static_cast<uint8_t*>(VirtualAlloc(nullptr,4096,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE));if(!code)throw std::runtime_error("Allocation failed");std::memset(code,0xcc,4096);std::memcpy(code,mapped(retail,a,b-a),b-a);if(appendReturn)code[b-a]=0xc3;}
 ~Block(){VirtualFree(code,0,MEM_RELEASE);}
 void call(unsigned site,uintptr_t target){if(code[site-start]!=0xe8)throw std::runtime_error("Expected call");uint32_t rel=uint32_t(target-reinterpret_cast<uintptr_t>(code+site-start+5));std::memcpy(code+site-start+1,&rel,4);}
 void branch(unsigned site,unsigned size,uintptr_t target){uint32_t rel=uint32_t(target-reinterpret_cast<uintptr_t>(code+site-start+size));std::memcpy(code+site-start+size-4,&rel,4);}
 void replace(uint32_t old,uintptr_t target,unsigned expected){unsigned count=0;for(size_t i=0;i+4<=end-start;++i){uint32_t value;std::memcpy(&value,code+i,4);if(value==old){uint32_t ptr=uint32_t(target);std::memcpy(code+i,&ptr,4);++count;i+=3;}}if(count!=expected)throw std::runtime_error("Unexpected absolute reference count");}
 void enable(){DWORD old;if(!VirtualProtect(code,4096,PAGE_EXECUTE_READ,&old)||!FlushInstructionCache(GetCurrentProcess(),code,4096))throw std::runtime_error("Cannot enable block");}
};
int main(int argc,char** argv){try{
 static_assert(sizeof(void*)==4,"Requires x86");if(argc!=2)return 2;auto retail=loadRetail(argv[1]);
 Block integer(retail,0x99e7f0,0x99e86a,false);char empty[8]{};integer.replace(0x129aaf4,reinterpret_cast<uintptr_t>(empty),2);integer.call(0x99e82e,reinterpret_cast<uintptr_t>(&isdigit));integer.enable();
 Block falseWord(retail,0xcbee0c,0xcbee0c+82,false);falseWord.call(0xcbee0c+17,reinterpret_cast<uintptr_t>(&construct));falseWord.call(0xcbee0c+54,reinterpret_cast<uintptr_t>(&_stricmp));falseWord.call(0xcbee0c+72,reinterpret_cast<uintptr_t>(&destruct));
 unsigned references=0;for(size_t i=0;i+4<=82;++i){uint32_t value;std::memcpy(&value,falseWord.code+i,4);if(value==0x12c1868||value==0x129aaf4){uint32_t ptr=uint32_t(reinterpret_cast<uintptr_t>(mapped(retail,value,1)));std::memcpy(falseWord.code+i,&ptr,4);++references;i+=3;}}if(references!=2)throw std::runtime_error("Unexpected false references");falseWord.enable();
 Block flag(retail,0xcc7173,0xcc7189,true);flag.call(0xcc7176,reinterpret_cast<uintptr_t>(falseWord.code));flag.branch(0xcc7184,5,reinterpret_cast<uintptr_t>(flag.code+flag.end-flag.start));flag.enable();
 Block start(retail,0xcd13c3,0xcd13ca,true);start.replace(0x13b83c8,reinterpret_cast<uintptr_t>(&timecode),1);start.enable();
 void* table[8]{};table[7]=reinterpret_cast<void*>(&pump);void** api=table;void* apiObject=&api;
 Block frames(retail,0xcc70d5,0xcc7122,true);frames.call(0xcc70db,reinterpret_cast<uintptr_t>(&length));frames.call(0xcc70e7,reinterpret_cast<uintptr_t>(integer.code));frames.call(0xcc710c,reinterpret_cast<uintptr_t>(&sound));frames.replace(0x143e8f8,reinterpret_cast<uintptr_t>(&apiObject),1);frames.replace(0x13b83c8,reinterpret_cast<uintptr_t>(&timecode),3);frames.enable();
 Block pause(retail,0xcc89f4,0xcc8a8a,true);float fifteen,one;std::memcpy(&fifteen,mapped(retail,0x124e640,4),4);std::memcpy(&one,mapped(retail,0x122ded8,4),4);
 pause.replace(0x143e8f8,reinterpret_cast<uintptr_t>(&apiObject),2);pause.replace(0x13b83c8,reinterpret_cast<uintptr_t>(&timecode),6);pause.replace(0x124e640,reinterpret_cast<uintptr_t>(&fifteen),1);pause.replace(0x122ded8,reinterpret_cast<uintptr_t>(&one),1);
 pause.call(0xcc8a0e,reinterpret_cast<uintptr_t>(&sound));pause.call(0xcc8a5c,reinterpret_cast<uintptr_t>(&sound));pause.call(0xcc8a36,reinterpret_cast<uintptr_t>(&skipped));pause.branch(0xcc8a3d,6,reinterpret_cast<uintptr_t>(pause.code+pause.end-pause.start));pause.branch(0xcc8a85,5,reinterpret_cast<uintptr_t>(pause.code+pause.end-pause.start));pause.enable();
 const char* values[]={"true","TRUE","True","false","FALSE","False","0","1","","yes","no"," false ","truex","falsex","null","NULL",nullptr};unsigned scenario=0;
 for(const char* setting:values)for(int stop:{0,2}){
  uint8_t bytes[8192]{};auto frame=bytes+4096;frame[0x67]=1;timecode=-1;
  for(unsigned step=0;step<11;++step){
   pumps=sounds=checks=0;events.clear();skipAfter=-1;const char* token="";
   if(step==0||step==3)token="2";if(step==1)token=setting;if(step==5)token="true";if(step==6)token="0";if(step==7)token="1e2";
   Node node{token?token:"",token?unsigned(std::strlen(token)):0};String text{token?&node:nullptr};std::memcpy(frame+0x28,&text,4);
   if(step==1||step==5)invoke(flag.code,frame);
   else if(step==2||step==8)invoke(start.code,frame);
   else if(step==4||step==9||step==10){float seconds=step==4?.5f:step==9?-1.f:1.f;std::memcpy(frame+0x7c,&seconds,4);skipAfter=step==10?stop:-1;invoke(pause.code,frame);}
   else invoke(frames.code,frame);
   std::printf("%u\t%u\t%u\t%d\t%d\t%d\t%d\t",scenario,step,unsigned(frame[0x67]),timecode,pumps,sounds,checks);for(size_t i=0;i<events.size();++i){if(i)std::printf(";");std::printf("%s",events[i].c_str());}std::printf("\n");
  }++scenario;
 }
 return 0;
}catch(const std::exception& e){std::fprintf(stderr,"FAIL: %s\n",e.what());return 1;}}
