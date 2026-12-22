// Bounded retail SetDoorOpen routing and real explicit door-state setter.
#include "windows-oracle-support.hpp"
struct Node {const char* text;unsigned length;};
struct String {Node* node;};
static Node literals[8];static unsigned nextLiteral;
static void* __fastcall construct(String* out,void*,const char* text,int){auto& n=literals[nextLiteral++];n={text,unsigned(std::strlen(text))};out->node=&n;return out;}
static void __fastcall destruct(void*,void*){}
static unsigned __fastcall length(String* s,void*){return s->node?s->node->length:0;}
static unsigned heroCalls,worldCalls,openCalls,closeCalls,notifications;
static uint8_t entity[80],component[32];static uintptr_t componentPair[2];
struct Thing {void** table;void* entity;};static Thing hero,world;
static void* __fastcall getThing(Thing* t,void*){return t->entity;}
static Thing* __fastcall getHero(void*,void*){++heroCalls;return &hero;}
static Thing* __fastcall getWorld(void*,void*,Thing* out,void*){++worldCalls;*out=world;return out;}
static void* __fastcall findComponent(void*,void*,void*){return componentPair;}
static void __fastcall changed(void*,void*){++notifications;}
using Door=void(__thiscall*)(void*,Thing*);static Door originalOpen,originalClose;
static void __fastcall openDoor(void* self,void*,Thing* thing){++openCalls;originalOpen(self,thing);}
static void __fastcall closeDoor(void* self,void*,Thing* thing){++closeCalls;originalClose(self,thing);}
static const char heroText[]="HERO";
__declspec(naked) static void invoke(void*,void*){__asm {
 mov eax,dword ptr [esp+4]
 mov edx,dword ptr [esp+8]
 push ebp
 push ebx
 push esi
 push edi
 mov ebp,edx
 mov esi,offset heroText
 xor edi,edi
 call eax
 pop edi
 pop esi
 pop ebx
 pop ebp
 ret
}}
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
 if(argc!=2)return 2;auto retail=loadRetail(argv[1]);
 Block compare(retail,0x411570,0x411598,false);compare.enable();
 Block equal(retail,0x4a93c0,0x4a93e2,false);equal.call(0x4a93d5,reinterpret_cast<uintptr_t>(compare.code));equal.enable();
 Block falseWord(retail,0xcbee0c,0xcbee0c+82,false);falseWord.call(0xcbee0c+17,reinterpret_cast<uintptr_t>(&construct));falseWord.call(0xcbee0c+54,reinterpret_cast<uintptr_t>(&_stricmp));falseWord.call(0xcbee0c+72,reinterpret_cast<uintptr_t>(&destruct));
 falseWord.replace(0x12c1868,reinterpret_cast<uintptr_t>(mapped(retail,0x12c1868,1)),1);falseWord.replace(0x129aaf4,reinterpret_cast<uintptr_t>(mapped(retail,0x129aaf4,1)),1);falseWord.enable();
 Block setter(retail,0x7305d0,0x7305ed,false);setter.call(0x7305e0,reinterpret_cast<uintptr_t>(&changed));setter.enable();
 Block operation(retail,0x8ad530,0x8ad5be,false);operation.call(0x8ad554,reinterpret_cast<uintptr_t>(&findComponent));
 for(unsigned site:{0x8ad57bu,0x8ad5a4u,0x8ad5b5u})operation.branch(site,5,reinterpret_cast<uintptr_t>(setter.code));operation.enable();
 Block opening(retail,0x895db0,0x895dd1,false);opening.call(0x895dc8,reinterpret_cast<uintptr_t>(operation.code));opening.enable();originalOpen=reinterpret_cast<Door>(opening.code);
 Block closing(retail,0x895de0,0x895e01,false);closing.call(0x895df8,reinterpret_cast<uintptr_t>(operation.code));closing.enable();originalClose=reinterpret_cast<Door>(closing.code);
 void* things[12]{};things[11]=reinterpret_cast<void*>(&getThing);hero={things,entity};world={things,entity};componentPair[0]=0x26;componentPair[1]=reinterpret_cast<uintptr_t>(component);// Component lookup is an authored boundary.
 void* table[427]{};table[0x118/4]=reinterpret_cast<void*>(&getHero);table[0x120/4]=reinterpret_cast<void*>(&getWorld);table[425]=reinterpret_cast<void*>(&openDoor);table[426]=reinterpret_cast<void*>(&closeDoor);void** api=table;void* apiObject=&api;
 Block body(retail,0xcc8ae0,0xcc8c11,true);body.call(0xcc8ae3,reinterpret_cast<uintptr_t>(&length));body.call(0xcc8af3,reinterpret_cast<uintptr_t>(falseWord.code));
 for(unsigned site:{0xcc8b09u,0xcc8b90u})body.call(site,reinterpret_cast<uintptr_t>(&construct));
 for(unsigned site:{0xcc8b21u,0xcc8ba8u})body.call(site,reinterpret_cast<uintptr_t>(equal.code));
 for(unsigned site:{0xcc8b7au,0xcc8c01u})body.call(site,reinterpret_cast<uintptr_t>(&destruct));
 body.branch(0xcc8aea,6,reinterpret_cast<uintptr_t>(body.code+body.end-body.start));
 for(unsigned site:{0xcc8b85u,0xcc8c0cu})body.branch(site,5,reinterpret_cast<uintptr_t>(body.code+body.end-body.start));
 body.replace(0x143e8f8,reinterpret_cast<uintptr_t>(&apiObject),6);body.enable();
 const char* names[]={"","HERO","hero","OwnDoor"};const char* values[]={"true","TRUE","True","false","FALSE","False","0","1","","yes","no"," false ","truex","falsex","null","NULL",nullptr};unsigned id=0;
 for(unsigned n=0;n<4;++n)for(unsigned v=0;v<17;++v)for(unsigned kind=0;kind<3;++kind)for(unsigned initial=0;initial<2;++initial){
  uint8_t bytes[16384]{};auto frame=bytes+8192;Node name{names[n],unsigned(std::strlen(names[n]))};Node value{values[v]?values[v]:"",unsigned(values[v]?std::strlen(values[v]):0)};String ns{&name},vs{values[v]?&value:nullptr};std::memcpy(frame+0x28,&ns,4);std::memcpy(frame+0x2c,&vs,4);
  entity[0x24]=kind==2?0x40:0;hero.entity=world.entity=kind?entity:nullptr;component[0x10]=uint8_t(initial);heroCalls=worldCalls=openCalls=closeCalls=notifications=0;nextLiteral=0;
  invoke(body.code,frame);invoke(body.code,frame);
  std::printf("%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\n",id++,n,v,kind,initial,heroCalls,worldCalls,openCalls,closeCalls,unsigned(component[0x10]),notifications);
 }
 return 0;
}catch(const std::exception& e){std::fprintf(stderr,"FAIL: %s\n",e.what());return 1;}}
