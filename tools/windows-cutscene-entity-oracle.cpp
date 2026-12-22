// Bounded original entity availability, global-list predicate and script pose cache.
#include "windows-oracle-support.hpp"
#include <array>
struct Block {
 uint8_t* code;unsigned start,end;
 Block(const std::vector<uint8_t>& file,unsigned a,unsigned b):start(a),end(b){code=static_cast<uint8_t*>(VirtualAlloc(nullptr,4096,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE));if(!code)throw std::runtime_error("Allocation failed");std::memcpy(code,mapped(file,a,b-a),b-a);}
 ~Block(){VirtualFree(code,0,MEM_RELEASE);}
 void call(unsigned site,uintptr_t target){if(code[site-start]!=0xe8)throw std::runtime_error("Expected call");int32_t displacement=int32_t(target-reinterpret_cast<uintptr_t>(code+site-start+5));std::memcpy(code+site-start+1,&displacement,4);}
 void enable(){DWORD old;if(!VirtualProtect(code,4096,PAGE_EXECUTE_READ,&old)||!FlushInstructionCache(GetCurrentProcess(),code,4096))throw std::runtime_error("Enable failed");}
};
static std::array<uint8_t,160> entity,physics,thing;
static bool present;static unsigned lookups,metadata,yawReads;static float heading;
static void* __fastcall getEntity(void*,void*){++lookups;return present?entity.data():nullptr;}
static void __fastcall updateMetadata(void*,void*){++metadata;}
static float __fastcall getYaw(void*,void*){++yawReads;return heading;}
static uintptr_t head[3],node[3],manager;
static void* __cdecl getManager(){return &manager;}
static void __fastcall unexpectedGrowth(void*,void*){throw std::runtime_error("Unexpected vector growth");}
static void put(void* dst,size_t offset,uintptr_t value){uint32_t raw=uint32_t(value);std::memcpy(static_cast<uint8_t*>(dst)+offset,&raw,4);}
static unsigned bits(float value){unsigned result;std::memcpy(&result,&value,4);return result;}
int main(int argc,char** argv){try{
 static_assert(sizeof(void*)==4,"Requires x86");if(argc!=2)return 2;auto file=loadRetail(argv[1]);
 Block availability(file,0x8d04b0,0x8d04d7),refresh(file,0x8d0190,0x8d0200),enumerate(file,0x52b270,0x52b2f3);
 for(unsigned site:{0x8d04b6u,0x8d04c1u})availability.call(site,reinterpret_cast<uintptr_t>(&getEntity));
 for(unsigned site:{0x8d01a1u,0x8d01acu,0x8d01bcu,0x8d01cau,0x8d01eau})refresh.call(site,reinterpret_cast<uintptr_t>(&getEntity));
 enumerate.call(0x52b272,reinterpret_cast<uintptr_t>(&getManager));enumerate.call(0x52b2e1,reinterpret_cast<uintptr_t>(&unexpectedGrowth));
 for(Block* b:{&availability,&refresh,&enumerate})b->enable();
 uintptr_t physicsTable[64]{};physicsTable[0xfc/4]=reinterpret_cast<uintptr_t>(&getYaw);put(physics.data(),0,reinterpret_cast<uintptr_t>(physicsTable));
 uintptr_t thingTable[80]{};thingTable[0x11c/4]=reinterpret_cast<uintptr_t>(&updateMetadata);
 using Available=bool(__thiscall*)(void*);using Refresh=void(__thiscall*)(void*);
 for(unsigned scenario=0;scenario<1024;++scenario){
  unsigned flag=scenario/4;present=(scenario&2)!=0;bool hasPhysics=(scenario&1)!=0;thing.fill(0);put(thing.data(),0,reinterpret_cast<uintptr_t>(thingTable));
  entity[0x91]=uint8_t(flag);put(entity.data(),0x60,hasPhysics?reinterpret_cast<uintptr_t>(physics.data()):0);
  for(unsigned step=0;step<6;++step){
   float pos[3]={float(scenario)+float(step)*.125f,-float(step),float(step)*.25f};std::memcpy(physics.data()+0xc,pos,12);heading=float(step)*.125f;
   if(step==3)entity[0x91]|=1;if(step==4)present=false;if(step==5){present=true;entity[0x91]&=0xfe;put(entity.data(),0x60,reinterpret_cast<uintptr_t>(physics.data()));}
   lookups=metadata=yawReads=0;if(step!=1)reinterpret_cast<Refresh>(refresh.code)(thing.data());bool available=reinterpret_cast<Available>(availability.code)(thing.data());
   float cached[4];std::memcpy(cached,thing.data()+0x28,12);std::memcpy(cached+3,thing.data()+0x40,4);
   std::printf("P\t%u\t%u\t%u\t%u\t%u\t%u",scenario,step,unsigned(available),lookups,metadata,yawReads);for(float value:cached)std::printf("\t%u",bits(value));std::printf("\n");
  }
 }
 manager=reinterpret_cast<uintptr_t>(head);head[0]=reinterpret_cast<uintptr_t>(node);node[0]=reinterpret_cast<uintptr_t>(head);node[2]=reinterpret_cast<uintptr_t>(entity.data());
 using Enumerate=void(__stdcall*)(int,void*);
 for(unsigned flag=0;flag<256;++flag)for(unsigned type=0;type<64;++type){entity[0x91]=uint8_t(flag);put(entity.data(),0x6c,0x80000000u|type);uintptr_t storage[1]{};uintptr_t vector[3]={reinterpret_cast<uintptr_t>(storage),reinterpret_cast<uintptr_t>(storage),reinterpret_cast<uintptr_t>(storage+1)};reinterpret_cast<Enumerate>(enumerate.code)(0,vector);std::printf("E\t%u\t%u\t%u\n",flag,type,unsigned(vector[1]!=vector[0]));}
 return 0;
}catch(const std::exception& e){std::fprintf(stderr,"FAIL: %s\n",e.what());return 1;}}
