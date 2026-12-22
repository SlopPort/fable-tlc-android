// Execute original actor-resolution branches; authored entity/map/ownership spies.
#include "windows-oracle-support.hpp"
static unsigned heroCalls,worldCalls,mapCalls,resourceCalls;
struct Thing {uint32_t a,id,c;};
static Thing heroThing{0,100,0};
static const char* boundName;
using Lookup=void*(__thiscall*)(void*,const void*);
static Lookup originalLookup;
static uint8_t node[64],sentinel[64];
static void __fastcall init(void* out,void*){std::memset(out,0,12);}
static void* __fastcall copy(void* out,void*,const void* input){std::memcpy(out,input,12);return out;}
static void __fastcall destroy(void*,void*){}
static void* __fastcall find(void* map,void*,const void* key){++mapCalls;return originalLookup(map,key);}
static void* __fastcall getHero(void*,void*){++heroCalls;return &heroThing;}
static void* __fastcall getWorld(void*,void*,Thing* out,void*){++worldCalls;*out={0,300,0};return out;}
static void* __fastcall getResource(void*,void*,Thing* out){++resourceCalls;*out={0,200,0};return out;}
struct Block {
 uint8_t* code;unsigned start,end;
 Block(const std::vector<uint8_t>& retail,unsigned a,unsigned b):start(a),end(b){code=static_cast<uint8_t*>(VirtualAlloc(nullptr,4096,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE));if(!code)throw std::runtime_error("Allocation failed");std::memcpy(code,mapped(retail,a,b-a),b-a);}
 ~Block(){VirtualFree(code,0,MEM_RELEASE);}
 void call(unsigned site,uintptr_t target){if(code[site-start]!=0xe8)throw std::runtime_error("Expected call");uint32_t rel=uint32_t(target-reinterpret_cast<uintptr_t>(code+site-start+5));std::memcpy(code+site-start+1,&rel,4);}
 void enable(){DWORD old;if(!VirtualProtect(code,4096,PAGE_EXECUTE_READ,&old)||!FlushInstructionCache(GetCurrentProcess(),code,4096))throw std::runtime_error("Cannot enable block");}
};
int main(int argc,char** argv){try{
 static_assert(sizeof(void*)==4,"Requires x86");if(argc!=2)return 2;auto retail=loadRetail(argv[1]);
 Block ordering(retail,0x429950,0x4299a8);ordering.enable();
 Block keyCompare(retail,0x42aab3,0x42aadc);keyCompare.call(0x42aad4,reinterpret_cast<uintptr_t>(ordering.code));keyCompare.enable();
 Block lookup(retail,0xcd2b86,0xcd2be2);lookup.call(0xcd2ba3,reinterpret_cast<uintptr_t>(keyCompare.code));lookup.call(0xcd2bcc,reinterpret_cast<uintptr_t>(keyCompare.code));lookup.enable();originalLookup=reinterpret_cast<Lookup>(lookup.code);
 Block compare(retail,0x411570,0x411598);compare.enable();Block alive(retail,0xcd23b9,0xcd23c2);alive.enable();Block resolver(retail,0xcbf9de,0xcbfab8);
 resolver.call(0xcbf9ee,reinterpret_cast<uintptr_t>(&init));resolver.call(0xcbfa14,reinterpret_cast<uintptr_t>(&find));
 resolver.call(0xcbfa22,reinterpret_cast<uintptr_t>(alive.code));resolver.call(0xcbfa31,reinterpret_cast<uintptr_t>(alive.code));resolver.call(0xcbfa4e,reinterpret_cast<uintptr_t>(compare.code));
 for(unsigned site:{0xcbfa70u,0xcbfa8eu,0xcbfaa2u})resolver.call(site,reinterpret_cast<uintptr_t>(&copy));
 for(unsigned site:{0xcbfa96u,0xcbfaaau})resolver.call(site,reinterpret_cast<uintptr_t>(&destroy));
 void* apiTable[0x124/4]{};apiTable[0x118/4]=reinterpret_cast<void*>(&getHero);apiTable[0x120/4]=reinterpret_cast<void*>(&getWorld);void** api=apiTable;void* apiObject=&api;
 char empty[8]{};const char hero[]="HERO";unsigned relocated=0;
 for(size_t i=0;i+4<=resolver.end-resolver.start;++i){uint32_t value;std::memcpy(&value,resolver.code+i,4);uintptr_t replacement=0;
  if(value==0x143e8f8)replacement=reinterpret_cast<uintptr_t>(&apiObject);if(value==0x122d70e)replacement=reinterpret_cast<uintptr_t>(empty);if(value==0x1255174)replacement=reinterpret_cast<uintptr_t>(hero);
  if(replacement){uint32_t bits=uint32_t(replacement);std::memcpy(resolver.code+i,&bits,4);++relocated;i+=3;}
 }
 if(relocated!=5)throw std::runtime_error("Unexpected absolute references");resolver.enable();
 void* resourceTable[13]{};resourceTable[12]=reinterpret_cast<void*>(&getResource);auto resourceVtable=resourceTable;std::memcpy(node+0x14,&resourceVtable,4);
 void* map[3]={sentinel,nullptr,nullptr};uint8_t* root=node;std::memcpy(sentinel+4,&root,4);
 using Resolve=void*(__fastcall*)(void*,void*,void*);
 const char* queries[]={"HERO","hero","Hero","Theresa","theresa","NOVI_Theresa","UNKNOWN",""};
 for(unsigned q=0;q<8;++q)for(unsigned binding=0;binding<2;++binding)for(unsigned valid=0;valid<2;++valid){
  boundName=binding?"HERO":"Theresa";const char* keyText=boundName;const char** keyNode=&keyText;std::memcpy(node+0x10,&keyNode,4);uint32_t resource=valid;std::memcpy(node+0x1c,&resource,4);
  const char* raw=queries[q];const char** textNode=&raw;const char*** name=&textNode;Thing out{};heroCalls=worldCalls=mapCalls=resourceCalls=0;
  reinterpret_cast<Resolve>(resolver.code)(&out,const_cast<void*>(static_cast<const void*>(name)),map);
  std::printf("%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\n",q,binding,valid,out.id,heroCalls,worldCalls,mapCalls,resourceCalls);
 }
 // A valid default/empty CCharString has a null node, distinct from a null object pointer.
 const char** emptyNode=nullptr;Thing out{};heroCalls=worldCalls=mapCalls=resourceCalls=0;boundName="Theresa";const char* lastKey=boundName;const char** lastNode=&lastKey;std::memcpy(node+0x10,&lastNode,4);
 reinterpret_cast<Resolve>(resolver.code)(&out,&emptyNode,map);
 std::printf("8\t0\t0\t%u\t%u\t%u\t%u\t%u\n",out.id,heroCalls,worldCalls,mapCalls,resourceCalls);
 return 0;
}catch(const std::exception& e){std::fprintf(stderr,"FAIL: %s\n",e.what());return 1;}}
