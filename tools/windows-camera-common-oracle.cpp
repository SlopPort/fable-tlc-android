// Bounded original facing-angle/RHS construction; authored modulo/acos CRT boundaries.
#include "windows-oracle-support.hpp"
#include "camera-common-fixture.hpp"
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



static CommonFixture fixture;static std::array<float,3> heroRoot;
static void copy(void* p,unsigned at,const void* source,unsigned size){std::memcpy(static_cast<uint8_t*>(p)+at,source,size);}
static void __fastcall update(void* owner,void*){fixture.event(1);copy(owner,0x10,fixture.values.data()+13,12);copy(owner,0x54,fixture.values.data()+16,12);}
static void __fastcall postUpdate(void* owner,void*){fixture.event(2);float z,p;std::memcpy(&z,static_cast<uint8_t*>(owner)+0x18,4);std::memcpy(&p,static_cast<uint8_t*>(owner)+0x84,4);z=float(double(z)+.125);p=float(double(p)+double(.01f));copy(owner,0x18,&z,4);copy(owner,0x84,&p,4);}
static double __fastcall parameter0(void*,void*){fixture.event(3);return fixture.values[19];}
static double __fastcall parameter1(void*,void*){fixture.event(4);return fixture.values[20];}
static double __fastcall parameter2(void*,void*){fixture.event(5);return fixture.values[21];}
static void __fastcall character(void*,void*,float* eye,float* target){fixture.event(6);std::copy_n(eye,3,fixture.observed.begin());std::copy_n(target,3,fixture.observed.begin()+3);for(unsigned i=0;i<3;++i){eye[i]=float(double(eye[i])+fixture.values[23+i]);target[i]=float(double(target[i])+fixture.values[26+i]);}}
static void __fastcall adjustEye(void* owner,void*,float* eye){fixture.event(7);std::copy_n(eye,3,fixture.observed.begin()+6);for(unsigned i=0;i<3;++i)eye[i]=float(double(eye[i])+fixture.values[29+i]);static_cast<uint8_t*>(owner)[0xa0]=uint8_t((fixture.controls&4)!=0);}
static void __fastcall height(void*,void*,float* eye){fixture.event(8);std::copy_n(eye,3,fixture.observed.begin()+9);eye[2]=float(double(eye[2])+fixture.values[32]);}
static bool __fastcall collisionEnabled(void*,void*){fixture.event(9);return (fixture.controls&2)!=0;}
static bool __fastcall trace(void*,void*,const float* start,const float* end,float* out){fixture.event(10);std::copy_n(start,3,fixture.observed.begin()+12);std::copy_n(end,3,fixture.observed.begin()+15);if(fixture.controls&8)std::copy_n(fixture.values.begin()+33,3,out);return (fixture.controls&8)!=0;}
static void* __fastcall getEntity(void*,void*){fixture.event(11);return &fixture;}
static float* __fastcall getRoot(void*,void*){return heroRoot.data();}
static uintptr_t pitchCode;
static void __fastcall pitch(void* owner,void*,void* first,void* second,float* direction,float limit){fixture.event(12);std::copy_n(direction,3,fixture.observed.begin()+18);fixture.observed[21]=limit;using Pitch=void(__thiscall*)(void*,void*,void*,float*,float);reinterpret_cast<Pitch>(pitchCode)(owner,first,second,direction,limit);}
static double __cdecl acosValue(double value){return std::acos(value);}
__declspec(naked) static void arcCos(){__asm {sub esp,8
 fstp qword ptr [esp]
 call acosValue
 add esp,8
 ret
}}
static float readFloat(const uint8_t* p,unsigned at){float x;std::memcpy(&x,p+at,4);return x;}
int main(int argc,char** argv){try{
 if(argc!=3)return 2;auto retail=loadRetail(argv[1]);
Block point(retail,0xa0c2b0,0xa0c380,false),unit(retail,0xa14440,0xa1447d,false),fov(retail,0xa0bed0,0xa0bf00,false),roll(retail,0x84cd10,0x84cdd2,false),rotate(retail,0xa13c60,0xa13cd8,false),matrix(retail,0xa55f90,0xa56093,false),basis(retail,0xa0be30,0xa0be74,false);
 for(unsigned site:{0xa0c304u,0xa0c30cu,0xa0c36bu,0xa0c373u})point.call(site,reinterpret_cast<uintptr_t>(unit.code));
 point.replace(0x122dedc,reinterpret_cast<uintptr_t>(mapped(retail,0x122dedc,4)),1);point.replace(0x122ded8,reinterpret_cast<uintptr_t>(mapped(retail,0x122ded8,4)),1);unit.replace(0x122ded8,reinterpret_cast<uintptr_t>(mapped(retail,0x122ded8,4)),1);fov.replace(0x122dedc,reinterpret_cast<uintptr_t>(mapped(retail,0x122dedc,4)),1);
 roll.call(0x84cda2,reinterpret_cast<uintptr_t>(unit.code));roll.call(0x84cdb5,reinterpret_cast<uintptr_t>(rotate.code));roll.call(0x84cdc6,reinterpret_cast<uintptr_t>(basis.code));rotate.call(0xa13c74,reinterpret_cast<uintptr_t>(matrix.code));basis.call(0xa0be63,reinterpret_cast<uintptr_t>(unit.code));basis.call(0xa0be6b,reinterpret_cast<uintptr_t>(unit.code));
 matrix.replace(0x124f2b8,reinterpret_cast<uintptr_t>(mapped(retail,0x124f2b8,8)),1);
 
 Block common(retail,0x84dc10,0x84dfd6,false),limit(retail,0x84cdf0,0x84cf33,false);pitchCode=reinterpret_cast<uintptr_t>(limit.code);
 common.call(0x84dd91,reinterpret_cast<uintptr_t>(&character));common.call(0x84dd9d,reinterpret_cast<uintptr_t>(&adjustEye));common.call(0x84dde5,reinterpret_cast<uintptr_t>(&height));common.call(0x84de20,reinterpret_cast<uintptr_t>(&trace));common.call(0x84de62,reinterpret_cast<uintptr_t>(&getEntity));common.call(0x84de69,reinterpret_cast<uintptr_t>(&getRoot));common.call(0x84decb,reinterpret_cast<uintptr_t>(&pitch));common.call(0x84df39,reinterpret_cast<uintptr_t>(unit.code));common.call(0x84df69,reinterpret_cast<uintptr_t>(point.code));common.call(0x84df75,reinterpret_cast<uintptr_t>(roll.code));common.call(0x84df83,reinterpret_cast<uintptr_t>(fov.code));
 for(unsigned address:{0x122ded4u,0x123078cu,0x122dedcu,0x122ded8u,0x12560b4u})common.replace(address,reinterpret_cast<uintptr_t>(mapped(retail,address,4)),address==0x122ded4||address==0x123078c?3:address==0x122ded8?2:1);
 for(unsigned address:{0x1237f00u,0x12758e0u})common.replace(address,reinterpret_cast<uintptr_t>(mapped(retail,address,8)),1);common.replace(0x129ba3c,reinterpret_cast<uintptr_t>(mapped(retail,0x129ba3c,4)),2);
 limit.call(0x84ce37,reinterpret_cast<uintptr_t>(unit.code));limit.call(0x84ce58,reinterpret_cast<uintptr_t>(unit.code));limit.call(0x84cef6,reinterpret_cast<uintptr_t>(&arcCos));limit.call(0x84cf12,reinterpret_cast<uintptr_t>(rotate.code));
 for(unsigned address:{0x122dedcu,0x122ded8u,0x122dee0u,0x1237f08u})limit.replace(address,reinterpret_cast<uintptr_t>(mapped(retail,address,4)),1);limit.replace(0x124f2b8,reinterpret_cast<uintptr_t>(mapped(retail,0x124f2b8,8)),1);
 for(Block* b:{&point,&unit,&fov,&roll,&rotate,&matrix,&basis,&common,&limit})b->enable();
 std::ifstream input(argv[2]);unsigned index=0,controls,mismatches=0;
 while(input>>controls){slopport::CameraViewWords view;for(auto& x:view)input>>x;std::array<float,39> values;for(float& x:values){uint32_t bits;input>>bits;x=slopport::sphereFloat(bits);}if(!input)throw std::runtime_error("Common corpus");
 for(unsigned precision:{0x200u,0x300u}){unsigned short previous,current;__asm fnstcw previous
 current=static_cast<unsigned short>((previous&~0xf00u)|precision);__asm fldcw current
 fixture={};fixture.controls=controls;fixture.values=values;heroRoot={values[36],values[37],values[38]};uint8_t owner[256]{},manager[320]{},resource[128]{};uintptr_t vtable[24]{};vtable[1]=reinterpret_cast<uintptr_t>(&update);vtable[0x44/4]=reinterpret_cast<uintptr_t>(&postUpdate);vtable[0x48/4]=reinterpret_cast<uintptr_t>(&parameter0);vtable[0x4c/4]=reinterpret_cast<uintptr_t>(&parameter1);vtable[0x50/4]=reinterpret_cast<uintptr_t>(&parameter2);vtable[0x1c/4]=reinterpret_cast<uintptr_t>(&collisionEnabled);
 uintptr_t tableAddress=reinterpret_cast<uintptr_t>(vtable),managerAddress=reinterpret_cast<uintptr_t>(manager),resourceAddress=(controls&1)?reinterpret_cast<uintptr_t>(resource):0;copy(owner,0,&tableAddress,4);copy(owner,0x40,&managerAddress,4);copy(owner,0x44,&resourceAddress,4);copy(owner,0x10,values.data(),12);copy(owner,0x54,values.data()+3,12);copy(owner,0x84,values.data()+6,12);copy(owner,0x90,values.data()+9,16);copy(manager,4,view.data(),56);copy(resource,0x5c,values.data()+22,4);
 reinterpret_cast<void(__thiscall*)(void*)>(common.code)(owner);auto observed=fixture.observed;uint64_t events=fixture.events;
 slopport::CameraCommonState state;state.view=view;std::copy_n(values.begin(),3,state.target.begin());std::copy_n(values.begin()+3,3,state.eye.begin());std::copy_n(values.begin()+6,3,state.parameters.begin());std::copy_n(values.begin()+9,4,state.transient.begin());CommonFixture modeled;modeled.values=values;modeled.controls=controls;state=slopport::cameraCommonUpdate(state,modeled);
 std::array<uint32_t,52> actual{},expected{};std::memcpy(actual.data(),manager+4,56);unsigned at=14;for(unsigned offset:{0x54u,0x10u,0x84u})for(unsigned i=0;i<3;++i)actual[at++]=slopport::sphereBits(readFloat(owner,offset+i*4));for(unsigned i=0;i<4;++i)actual[at++]=slopport::sphereBits(readFloat(owner,0x90+i*4));actual[at++]=owner[0xa0];for(float x:observed)actual[at++]=slopport::sphereBits(x);actual[at++]=uint32_t(events);actual[at++]=uint32_t(events>>32);
 std::copy(state.view.begin(),state.view.end(),expected.begin());at=14;for(const auto& vector:{state.eye,state.target,state.parameters})for(float x:vector)expected[at++]=slopport::sphereBits(x);for(float x:state.transient)expected[at++]=slopport::sphereBits(x);expected[at++]=state.obstacle;for(float x:modeled.observed)expected[at++]=slopport::sphereBits(x);expected[at++]=uint32_t(modeled.events);expected[at++]=uint32_t(modeled.events>>32);if(at!=52)throw std::runtime_error("Output layout");
 std::printf("%u\t%u",index,precision==0x200?53:64);for(auto x:actual)std::printf("\t%u",x);for(auto x:expected)std::printf("\t%u",x);std::printf("\n");for(unsigned i=0;i<52;++i){float a=slopport::sphereFloat(actual[i]),b=slopport::sphereFloat(expected[i]);bool numeric=(i>=3&&i<9)||(i>=17&&i<26)||(i>=28&&i<50);if(actual[i]!=expected[i]&&!(numeric&&((std::isnan(a)&&std::isnan(b))||(std::isfinite(a)&&std::isfinite(b)&&std::abs(a-b)<=0.00002f))))++mismatches;}
 __asm fldcw previous
 }++index;
 }
 std::fprintf(stderr,"common_cases=%u mismatches=%u\n",index,mismatches);return mismatches?1:0;
}catch(const std::exception& e){std::fprintf(stderr,"FAIL %s\n",e.what());return 1;}}
