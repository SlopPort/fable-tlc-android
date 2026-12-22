// Executes original integer conversion and DoScriptFrame body with authored engine spies.
#include "windows-oracle-support.hpp"
#include <cctype>
#include <cmath>
#include <limits>
static std::vector<std::string> events;
static int checks,skipAfter;
static std::vector<double> times;static unsigned timeIndex;static int endAfter;static uint8_t coroutine[8];
static double __cdecl now(){if(timeIndex>=times.size()){std::fprintf(stderr,"Clock fixture exhausted\n");std::exit(3);}events.push_back("T"+std::to_string(timeIndex));return times[timeIndex++];}
static bool __cdecl skipped(){++checks;bool result=skipAfter>=0&&checks>skipAfter;events.push_back(result?"K1":"K0");return result;}
struct Node {const char* text;unsigned length;};
struct String {Node* node;};
static int pumps,sounds,timecode;
static void __fastcall pump(void*,void*){++pumps;events.push_back("F");}
static void __fastcall sound(void*,int code){if(code!=timecode)throw std::runtime_error("Sound timecode order differs");++sounds;events.push_back("S:"+std::to_string(code));if(endAfter>=0&&sounds>=endAfter)coroutine[5]=1;}
__declspec(naked) static unsigned invoke(void*,void*){
 __asm {
  mov eax,dword ptr [esp+4]
  mov edx,dword ptr [esp+8]
  push ebp
  push ebx
  push esi
  push edi
  mov ebp,edx
  xor edi,edi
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
static const char* __fastcall chars(String* self,void*){return self->node?self->node->text:"";}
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
static uint64_t doubleBits(double value){uint64_t raw;std::memcpy(&raw,&value,8);return raw;}
int main(int argc,char** argv){try{
 static_assert(sizeof(void*)==4,"Requires x86");if(argc!=2)return 2;auto retail=loadRetail(argv[1]);
 void* table[8]{};table[7]=reinterpret_cast<void*>(&pump);void** api=table;void* apiObject=&api;void* coroutineObject=nullptr;
 Block clock(retail,0xcc8987,0xcc89f4,true);clock.call(0xcc8987,reinterpret_cast<uintptr_t>(&now));clock.call(0xcc89e0,reinterpret_cast<uintptr_t>(&now));clock.call(0xcc8994,reinterpret_cast<uintptr_t>(&skipped));clock.call(0xcc89ba,reinterpret_cast<uintptr_t>(&sound));
 clock.replace(0x143e8f8,reinterpret_cast<uintptr_t>(&apiObject),1);clock.replace(0x13b83c8,reinterpret_cast<uintptr_t>(&timecode),3);clock.replace(0x13d2838,reinterpret_cast<uintptr_t>(&coroutineObject),1);
 for(unsigned site:{0xcc899bu,0xcc89dau,0xcc89efu})clock.branch(site,site==0xcc89ef?5:6,reinterpret_cast<uintptr_t>(clock.code+clock.end-clock.start));clock.enable();
 Block mode(retail,0xcc8940,0xcc8983,true);const uint8_t result[]={0x0f,0xb6,0xc3,0xc3};std::memcpy(mode.code+mode.end-mode.start,result,4);
 mode.call(0xcc894f,reinterpret_cast<uintptr_t>(&construct));mode.call(0xcc895a,reinterpret_cast<uintptr_t>(&chars));
 mode.call(0xcc8963,reinterpret_cast<uintptr_t>(&chars));
 mode.call(0xcc8969,reinterpret_cast<uintptr_t>(&_stricmp));mode.call(0xcc897e,reinterpret_cast<uintptr_t>(&destruct));mode.replace(0x12c1ef0,reinterpret_cast<uintptr_t>(mapped(retail,0x12c1ef0,1)),1);mode.enable();
 const char* words[]={"clock","CLOCK","Clock"," clock ","clockx","0","",nullptr};
 for(unsigned i=0;i<8;++i){uint8_t bytes[8192]{};auto frame=bytes+4096;Node node{words[i]?words[i]:"",words[i]?unsigned(std::strlen(words[i])):0};String token{words[i]?&node:nullptr};std::memcpy(frame+0x2c,&token,4);std::printf("mode\t%u\t%u\n",i,invoke(mode.code,frame));}
 unsigned caseIndex=0;
 for(unsigned fixture=0;fixture<8;++fixture)for(unsigned enabled=0;enabled<2;++enabled)for(int initial:{-2,-1,0,2147483647})for(int stop:{-1,0,1})for(int ending:{-2,-1,0,1,2}){
  float seconds=1.5f;double base=10;times.clear();
  if(fixture==1)seconds=0;if(fixture==2||fixture==4)seconds=-1;if(fixture==3)seconds=.1f;if(fixture==6)base=1e12;if(fixture==7){uint32_t bit=1;std::memcpy(&seconds,&bit,4);base=0;}
  const double deadline=base+double(seconds);times.push_back(base);
  if(fixture==0){times.push_back(base);times.push_back(base+.5);times.push_back(std::nextafter(deadline,-std::numeric_limits<double>::infinity()));times.push_back(deadline);}
  if(fixture==1||fixture==2)times.push_back(base);
  if(fixture==3){times.push_back(base);times.push_back(base+.05);times.push_back(deadline);}
  if(fixture==4){times.push_back(base-2);times.push_back(base-1.5);times.push_back(deadline);}
  if(fixture==5)times.push_back(deadline);
  if(fixture==6){times.push_back(base);times.push_back(base+.5);times.push_back(deadline);}
  if(fixture==7){times.push_back(0);times.push_back(deadline);}
  for(unsigned precision:{0x200u,0x300u}){
   unsigned short previous,current;__asm {fnstcw previous}current=static_cast<unsigned short>((previous&~0xf00u)|precision);__asm fldcw current
   uint8_t bytes[8192]{};auto frame=bytes+4096;frame[0x67]=uint8_t(enabled);std::memcpy(frame+0x7c,&seconds,4);pumps=sounds=checks=0;timeIndex=0;timecode=initial;skipAfter=stop;endAfter=ending;events.clear();std::memset(coroutine,0,8);if(ending==0)coroutine[5]=1;coroutineObject=ending==-2?nullptr:coroutine;
   invoke(clock.code,frame);__asm fldcw previous
   double actualDeadline;std::memcpy(&actualDeadline,frame+0x1c,8);uint32_t secondsBits;std::memcpy(&secondsBits,&seconds,4);
   std::printf("case\t%u\t%u\t%u\t%u\t%d\t%d\t%d\t%u\t%llu\t%d\t%d\t%d\t%d\t%u\t",caseIndex,precision==0x200?53:64,fixture,enabled,initial,stop,ending,secondsBits,static_cast<unsigned long long>(doubleBits(actualDeadline)),pumps,sounds,checks,timecode,timeIndex);
   for(size_t i=0;i<times.size();++i){if(i)std::printf(",");std::printf("%llu",static_cast<unsigned long long>(doubleBits(times[i])));}std::printf("\t");for(size_t i=0;i<events.size();++i){if(i)std::printf(";");std::printf("%s",events[i].c_str());}std::printf("\n");
  }++caseIndex;
 }
 return 0;
}catch(const std::exception& e){std::fprintf(stderr,"FAIL: %s\n",e.what());return 1;}}
