#include "windows-oracle-support.hpp"
struct Node {const char* text;unsigned length;};struct String{Node* node;};struct Thing{unsigned a,id,c;};
static Node literals[8];static unsigned literalCount,state,resolves,aliveCalls,removes,deadCalls,option,forced,cleanups;
static void* __fastcall construct(String* out,void*,const char* text,int){auto& n=literals[literalCount++];n={text,unsigned(std::strlen(text))};out->node=&n;return out;}
static void __fastcall destruct(void*,void*){}
static const char* __fastcall chars(String* s,void*){return s->node?s->node->text:"";}
static unsigned __fastcall length(String* s,void*){return s->node?s->node->length:0;}
static void* __fastcall resolve(Thing* out,void*,void*){++resolves;*out={0,state?1u:0u,0};return out;}
static bool __fastcall alive(Thing*,void*){++aliveCalls;return state==2;}
static void __fastcall cleanup(Thing*,void*){++cleanups;}
static void __fastcall removeEntity(void*,void*,Thing*,unsigned selected,unsigned force){++removes;option=selected;forced=force;}
static void __fastcall removeDead(void*,void*,String*){++deadCalls;}
__declspec(naked) static void invoke(void*,void*){__asm {
 mov eax,dword ptr [esp+4]
 mov edx,dword ptr [esp+8]
 push ebp
 push ebx
 push esi
 push edi
 mov ebp,edx
 xor esi,esi
 xor edi,edi
 call eax
 pop edi
 pop esi
 pop ebx
 pop ebp
 ret
}}
struct Block{
 uint8_t* code;unsigned start,end;
 Block(const std::vector<uint8_t>& file,unsigned a,unsigned b,bool tail=false):start(a),end(b){code=static_cast<uint8_t*>(VirtualAlloc(nullptr,4096,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE));if(!code)throw std::runtime_error("Allocation failed");std::memcpy(code,mapped(file,a,b-a),b-a);if(tail)code[b-a]=0xc3;}
 ~Block(){VirtualFree(code,0,MEM_RELEASE);}
 void call(unsigned site,uintptr_t target){if(code[site-start]!=0xe8)throw std::runtime_error("Expected call");uint32_t rel=uint32_t(target-reinterpret_cast<uintptr_t>(code+site-start+5));std::memcpy(code+site-start+1,&rel,4);}
 void branch(unsigned site,unsigned size,uintptr_t target){uint32_t rel=uint32_t(target-reinterpret_cast<uintptr_t>(code+site-start+size));std::memcpy(code+site-start+size-4,&rel,4);}
 void replace(uint32_t value,uintptr_t target,unsigned expected){unsigned count=0;for(unsigned i=0;i+4<=end-start;++i){uint32_t raw;std::memcpy(&raw,code+i,4);if(raw==value){uint32_t ptr=uint32_t(target);std::memcpy(code+i,&ptr,4);++count;i+=3;}}if(count!=expected)throw std::runtime_error("Reference mismatch");}
 void enable(){DWORD old;if(!VirtualProtect(code,4096,PAGE_EXECUTE_READ,&old)||!FlushInstructionCache(GetCurrentProcess(),code,4096))throw std::runtime_error("Enable failed");}
};
int main(int argc,char** argv){try{
 static_assert(sizeof(void*)==4,"Requires x86");if(argc!=2)return 2;auto file=loadRetail(argv[1]);
 Block trueWord(file,0xcbedba,0xcbee0c);trueWord.call(0xcbedcb,reinterpret_cast<uintptr_t>(&construct));trueWord.call(0xcbedf0,reinterpret_cast<uintptr_t>(&_stricmp));trueWord.call(0xcbee02,reinterpret_cast<uintptr_t>(&destruct));
 for(uint32_t value:{0x12c1860u,0x129aaf4u})trueWord.replace(value,reinterpret_cast<uintptr_t>(mapped(file,value,1)),1);trueWord.enable();
 Block body(file,0xcd016a,0xcd0235,true),tail(file,0xcc864b,0xcc8655,true);
 tail.call(0xcc864b,reinterpret_cast<uintptr_t>(&cleanup));tail.branch(0xcc8650,5,reinterpret_cast<uintptr_t>(tail.code+10));tail.enable();
 for(auto pair:{std::pair<unsigned,uintptr_t>{0xcd016d,reinterpret_cast<uintptr_t>(&length)},{0xcd0187,reinterpret_cast<uintptr_t>(&construct)},{0xcd0192,reinterpret_cast<uintptr_t>(&chars)},{0xcd019b,reinterpret_cast<uintptr_t>(&chars)},{0xcd01a1,reinterpret_cast<uintptr_t>(&_stricmp)},{0xcd01b6,reinterpret_cast<uintptr_t>(&destruct)},{0xcd01e6,reinterpret_cast<uintptr_t>(&resolve)},{0xcd01ee,reinterpret_cast<uintptr_t>(trueWord.code)},{0xcd0204,reinterpret_cast<uintptr_t>(&alive)}})body.call(pair.first,pair.second);
 body.branch(0xcd0174,6,reinterpret_cast<uintptr_t>(body.code+body.end-body.start));body.branch(0xcd01d1,5,reinterpret_cast<uintptr_t>(body.code+body.end-body.start));body.branch(0xcd0230,5,reinterpret_cast<uintptr_t>(tail.code));
 uintptr_t table[0x64c/4]{};table[0x648/4]=reinterpret_cast<uintptr_t>(&removeDead);table[0x1b0/4]=reinterpret_cast<uintptr_t>(&removeEntity);void* api=table;void* apiPointer=&api;
 body.replace(0x143e8f8,reinterpret_cast<uintptr_t>(&apiPointer),2);body.replace(0x12c1a08,reinterpret_cast<uintptr_t>(mapped(file,0x12c1a08,1)),1);body.enable();
 const char* names[]={"","own","HERO","TRUE","null"," own ",nullptr};
 const char* modes[]={"true","TRUE","True","false","FALSE","False","0","1","","yes","no"," false ","truex","falsex","null","NULL",nullptr,"dead","DEAD"," dead "};
 for(unsigned n=0;n<7;++n)for(unsigned m=0;m<20;++m)for(state=0;state<3;++state){
  uint8_t storage[8192]{};uint8_t* frame=storage+4096;Node name{names[n],names[n]?unsigned(std::strlen(names[n])):0},mode{modes[m],modes[m]?unsigned(std::strlen(modes[m])):0};String first{names[n]?&name:nullptr},second{modes[m]?&mode:nullptr};std::memcpy(frame+0x28,&first,4);std::memcpy(frame+0x2c,&second,4);
  resolves=aliveCalls=removes=deadCalls=option=forced=cleanups=literalCount=0;invoke(body.code,frame);
  std::printf("%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\n",n,m,state,resolves,aliveCalls,removes,deadCalls,option,forced,cleanups);
 }
 return 0;
}catch(const std::exception& e){std::fprintf(stderr,"FAIL: %s\n",e.what());return 1;}}
