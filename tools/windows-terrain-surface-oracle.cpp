// Whole original terrain traversal with controlled predicate and terrain lookup.
#define NOMINMAX
#include "windows-oracle-support.hpp"
#include "terrain-surface-fixture.hpp"
#include "../native/sphere-mapping.hpp"
#include <sstream>
struct Block {
 uint8_t* code;unsigned start,end;
 Block(const std::vector<uint8_t>& retail,unsigned a,unsigned b,bool appendReturn):start(a),end(b){code=static_cast<uint8_t*>(VirtualAlloc(nullptr,4096,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE));if(!code)throw std::runtime_error("Allocation failed");std::memset(code,0xcc,4096);std::memcpy(code,mapped(retail,a,b-a),b-a);if(appendReturn)code[b-a]=0xc3;}
 ~Block(){VirtualFree(code,0,MEM_RELEASE);}
 void call(unsigned site,uintptr_t target){if(code[site-start]!=0xe8)throw std::runtime_error("Expected call");uint32_t rel=uint32_t(target-reinterpret_cast<uintptr_t>(code+site-start+5));std::memcpy(code+site-start+1,&rel,4);}
 void branch(unsigned site,unsigned size,uintptr_t target){uint32_t rel=uint32_t(target-reinterpret_cast<uintptr_t>(code+site-start+size));std::memcpy(code+site-start+size-4,&rel,4);}
 void replace(uint32_t old,uintptr_t target,unsigned expected){unsigned count=0;for(size_t i=0;i+4<=end-start;++i){uint32_t value;std::memcpy(&value,code+i,4);if(value==old){uint32_t ptr=uint32_t(target);std::memcpy(code+i,&ptr,4);++count;i+=3;}}if(count!=expected)throw std::runtime_error("Unexpected absolute reference count");}
 void enable(){DWORD old;if(!VirtualProtect(code,4096,PAGE_EXECUTE_READ,&old)||!FlushInstructionCache(GetCurrentProcess(),code,4096))throw std::runtime_error("Cannot enable block");}
};












static SurfaceFixture* fixture;static void* terrainOwner;
static void* __fastcall getTerrain(void*,void*){fixture->begin();return terrainOwner;}

static slopport::TerrainMarchPoint point(float* p){return {p[0],p[1],p[2]};}
static double __fastcall baseHeight(void*,void*,float* p){return fixture->baseHeight(point(p));}
static double __fastcall extraHeight(void*,void*,float* p){return fixture->extraHeight(point(p));}
static bool __fastcall inside(void*,void*,float* p){return fixture->inside(point(p));}
static uint32_t __fastcall resolve(void*,void*,float* p){return fixture->resolve(point(p));}
static bool __fastcall valid(void*,void*,uint32_t id){return fixture->valid(id);}
static float* __fastcall normal(void*,void*,float* out,float* p){auto n=fixture->normal(point(p));std::copy(n.begin(),n.end(),out);return out;}
int main(int argc,char** argv){try{
 if(argc!=3)return 2;auto retail=loadRetail(argv[1]);
 Block height(retail,0x874f40,0x874f78,false),predicate(retail,0x874f80,0x875016,false),category(retail,0x875550,0x875615,false),march(retail,0x8751d0,0x875499,false);
 height.call(0x874f48,reinterpret_cast<uintptr_t>(&baseHeight));height.call(0x874f5c,reinterpret_cast<uintptr_t>(&extraHeight));
 for(unsigned site:{0x874f88u,0x874fabu})predicate.call(site,reinterpret_cast<uintptr_t>(&inside));
 for(unsigned site:{0x874fcfu,0x874fddu})predicate.call(site,reinterpret_cast<uintptr_t>(height.code));
 category.call(0x87556d,reinterpret_cast<uintptr_t>(&baseHeight));category.call(0x875581,reinterpret_cast<uintptr_t>(&extraHeight));category.call(0x8755c2,reinterpret_cast<uintptr_t>(&normal));category.call(0x875601,reinterpret_cast<uintptr_t>(march.code));category.replace(0x874f80,reinterpret_cast<uintptr_t>(predicate.code),1);
 march.call(0x8753e0,reinterpret_cast<uintptr_t>(&normal));for(const auto& entry:{std::pair<unsigned,unsigned>(0x129ba3c,1),{0x122ded8,1},{0x122ee58,1},{0x122f59c,3},{0x122dedc,1}})march.replace(entry.first,reinterpret_cast<uintptr_t>(mapped(retail,entry.first,4)),entry.second);
 for(Block* b:{&height,&predicate,&category,&march})b->enable();
 uint8_t owner[4]{},root[0x78]{},component[4]{};uintptr_t wrapper=reinterpret_cast<uintptr_t>(root),componentAddress=reinterpret_cast<uintptr_t>(component),vtable[17]{},componentVtable[14]{};
 vtable[10]=reinterpret_cast<uintptr_t>(&valid);vtable[16]=reinterpret_cast<uintptr_t>(&resolve);componentVtable[13]=reinterpret_cast<uintptr_t>(&getTerrain);
 uintptr_t vt=reinterpret_cast<uintptr_t>(vtable),ct=reinterpret_cast<uintptr_t>(componentVtable);std::memcpy(owner,&vt,4);std::memcpy(component,&ct,4);std::memcpy(root+0x74,&componentAddress,4);terrainOwner=owner;
 std::ifstream input(argv[2]);unsigned index=0,differing=0;SurfaceFixture source;
 while(input>>source.mode>>source.failure){uint64_t bb,eb;input>>bb>>eb;std::memcpy(&source.base,&bb,8);std::memcpy(&source.extra,&eb,8);for(float& x:source.values){uint32_t bits;input>>bits;x=slopport::sphereFloat(bits);}if(!input)throw std::runtime_error("Surface input shape");
 for(unsigned precision:{0x200u,0x300u}){unsigned short previous,current;__asm fnstcw previous
 current=static_cast<unsigned short>((previous&~0xf00u)|precision);__asm fldcw current
 SurfaceFixture host=source,modeled=source;fixture=&host;auto start=point(source.values.data()),end=point(source.values.data()+3),p=point(source.values.data()+6),n=point(source.values.data()+9);
 using Fn=bool(__thiscall*)(void*,float*,float*,float*,float*,uint32_t);bool hit=reinterpret_cast<Fn>(category.code)(&wrapper,start.data(),end.data(),p.data(),n.data(),source.mode);
 auto actual=surfaceResult(host,hit,p,n),expected=surfaceFixtureResult(modeled);
 std::printf("%u\t%u",index,precision==0x200?53:64);for(const auto& words:{actual,expected})for(uint32_t x:words)std::printf("\t%u",x);std::printf("\n");for(unsigned i=0;i<actual.size();++i)if(actual[i]!=expected[i])++differing;
 __asm fldcw previous
 }++index;
 }
 std::fprintf(stderr,"surface_cases=%u differing_words=%u\n",index,differing);return differing?1:0;
}catch(const std::exception& e){std::fprintf(stderr,"FAIL %s\n",e.what());return 1;}}
