// Whole original terrain traversal with controlled predicate and terrain lookup.
#define NOMINMAX
#include "windows-oracle-support.hpp"
#include "terrain-water-fixture.hpp"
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













static WaterFixture* fixture;static std::array<std::array<uint8_t,0x74>,12> resources;
static void __fastcall destroy(void* object,void*){for(unsigned id=1;id<=12;++id)if(object==resources[id-1].data()){++fixture->destroyed;fixture->event(2,id);return;}throw std::runtime_error("Water destructor identity");}
static void** __fastcall acquire(void*,void*,int32_t id,void** out){if(id<1||id>12||*out)throw std::runtime_error("Water acquire identity");auto& r=resources[unsigned(id)-1];uint32_t refs;std::memcpy(&refs,r.data()+4,4);++refs;std::memcpy(r.data()+4,&refs,4);++fixture->acquired;fixture->event(1,unsigned(id));*out=r.data();return out;}

static bool __fastcall inside(void*,void*,float* p){return fixture->inside({p[0],p[1],p[2]});}
static bool __fastcall integerInside(void*,void*,int* p){return fixture->integerInside({p[0],p[1]});}
static uint32_t __fastcall resolve(void*,void*,int* p){return fixture->resolve({p[0],p[1]});}
static bool __fastcall valid(void*,void*,uint32_t id){return fixture->valid(id);}
static float* __fastcall transform(void*,void*,float* out,uint32_t id,float* p){auto result=fixture->localPoint(id,{p[0],p[1],p[2]});std::copy(result.begin(),result.end(),out);return out;}
static void* __fastcall module(void* owner,void*,uint32_t id){fixture->event(8,id);return owner;}
int main(int argc,char** argv){try{
 if(argc!=3)return 2;auto retail=loadRetail(argv[1]);
 Block world(retail,0x63a420,0x63a533,false),predicate(retail,0x81fb00,0x81fcba,false),cell(retail,0x81fcc0,0x81feb4,false),average(retail,0x81fec0,0x820071,false),convert(retail,0xbfea70,0xbfeae5,false);
 for(unsigned site:{0x81fb57u,0x81fbc9u,0x81fc45u})predicate.call(site,reinterpret_cast<uintptr_t>(&acquire));
 cell.call(0x81fccc,reinterpret_cast<uintptr_t>(predicate.code));for(unsigned site:{0x81fd39u,0x81fdc3u,0x81fe49u})cell.call(site,reinterpret_cast<uintptr_t>(&acquire));
 for(unsigned site:{0x81fefdu,0x81ff59u,0x81ffb1u,0x82000au})average.call(site,reinterpret_cast<uintptr_t>(cell.code));for(unsigned site:{0x81fecfu,0x81fed9u})average.call(site,reinterpret_cast<uintptr_t>(convert.code));
 cell.replace(0x122dedc,reinterpret_cast<uintptr_t>(mapped(retail,0x122dedc,4)),1);cell.replace(0x1231724,reinterpret_cast<uintptr_t>(mapped(retail,0x1231724,4)),3);
 average.replace(0x122dedc,reinterpret_cast<uintptr_t>(mapped(retail,0x122dedc,4)),1);average.replace(0x125a15c,reinterpret_cast<uintptr_t>(mapped(retail,0x125a15c,4)),4);
 world.call(0x63a469,reinterpret_cast<uintptr_t>(&inside));for(unsigned site:{0x63a47du,0x63a491u})world.call(site,reinterpret_cast<uintptr_t>(&integerInside));for(unsigned site:{0x63a434u,0x63a440u,0x63a44bu,0x63a45du,0x63a4a0u,0x63a4acu})world.call(site,reinterpret_cast<uintptr_t>(convert.code));world.call(0x63a4fc,reinterpret_cast<uintptr_t>(&transform));world.call(0x63a510,reinterpret_cast<uintptr_t>(average.code));
 world.replace(0x122ded8,reinterpret_cast<uintptr_t>(mapped(retail,0x122ded8,4)),2);world.replace(0x122dedc,reinterpret_cast<uintptr_t>(mapped(retail,0x122dedc,4)),1);world.replace(0x125a15c,reinterpret_cast<uintptr_t>(mapped(retail,0x125a15c,4)),1);
 for(Block* b:{&world,&predicate,&cell,&average,&convert})b->enable();
 uint8_t owner[0x1a80]{},grid[0x214]{},cells[108]{};int32_t themes[512]{};for(unsigned i=0;i<14;++i)themes[i*2]=i==13?-1:int32_t(i);uintptr_t resourceVtable[2]={0,reinterpret_cast<uintptr_t>(&destroy)},vt=reinterpret_cast<uintptr_t>(resourceVtable),gp=reinterpret_cast<uintptr_t>(grid),cp=reinterpret_cast<uintptr_t>(cells),tp=reinterpret_cast<uintptr_t>(themes);unsigned size=2;uintptr_t worldVtable[20]{};worldVtable[10]=reinterpret_cast<uintptr_t>(&valid);worldVtable[17]=reinterpret_cast<uintptr_t>(&resolve);worldVtable[19]=reinterpret_cast<uintptr_t>(&module);uintptr_t wvt=reinterpret_cast<uintptr_t>(worldVtable);std::memcpy(owner,&wvt,4);
 std::memcpy(owner+0x1a7c,&gp,4);std::memcpy(owner+0x1a6c,&tp,4);std::memcpy(grid+0x10,&cp,4);std::memcpy(grid+0x204,&size,4);std::memcpy(grid+0x208,&size,4);
 std::ifstream input(argv[2]);unsigned index=0,differing=0;WaterFixture source;
 while(input>>source.values[0]){for(unsigned i=1;i<52;++i)input>>source.values[i];if(!input)throw std::runtime_error("Water input shape");source.reset();
 for(unsigned y=0;y<2;++y)for(unsigned x=0;x<2;++x){unsigned src=(y*2+x)*6,dst=((2-y)*3+x)*12;std::memcpy(cells+dst,&source.values[src],4);for(unsigned i=1;i<=5;++i)cells[dst+3+i]=uint8_t(source.values[src+i]);}
 for(unsigned precision:{0x200u,0x300u}){unsigned short previous,current;__asm fnstcw previous
 current=static_cast<unsigned short>((previous&~0xf00u)|precision);__asm fldcw current
 WaterFixture host=source,modeled=source;fixture=&host;for(unsigned id=1;id<=12;++id){auto& r=resources[id-1];std::memcpy(r.data(),&vt,4);std::memcpy(r.data()+4,&source.values[50],4);std::memcpy(r.data()+0x6c,&source.values[25+(id-1)*2],4);std::memcpy(r.data()+0x70,&source.values[24+(id-1)*2],4);}
 int xy[2]={0,0};float point[3]={slopport::sphereFloat(source.values[48]),slopport::sphereFloat(source.values[49]),0};using Present=bool(__thiscall*)(void*,int*);using Height=double(__thiscall*)(void*,void*);
 bool present=reinterpret_cast<Present>(predicate.code)(owner,xy);float value=float(reinterpret_cast<Height>(cell.code)(owner,xy));double result=reinterpret_cast<Height>(average.code)(owner,point);double worldResult=reinterpret_cast<Height>(world.code)(owner,point);
 for(unsigned id=1;id<=12;++id)std::memcpy(&host.refs[id-1],resources[id-1].data()+4,4);auto actual=waterResult(host,present,value,result,worldResult),expected=waterFixtureResult(modeled);
 std::printf("%u\t%u",index,precision==0x200?53:64);for(const auto& words:{actual,expected})for(uint32_t x:words)std::printf("\t%u",x);std::printf("\n");for(unsigned i=0;i<actual.size();++i)if(actual[i]!=expected[i])++differing;
 __asm fldcw previous
 }++index;
 }
 std::fprintf(stderr,"water_cases=%u differing_words=%u\n",index,differing);return differing?1:0;
}catch(const std::exception& e){std::fprintf(stderr,"FAIL %s\n",e.what());return 1;}}
