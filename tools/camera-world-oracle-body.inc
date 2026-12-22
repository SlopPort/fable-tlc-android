static WorldQueryFixture* fixture;static uint8_t entity[128];static void* expectedOwner;static void* expectedExcluded;
static bool candidate(unsigned category,void* owner,float* start,float* end,float* point,float* normal,void** object,unsigned mode,unsigned mask){
 if(owner!=expectedOwner)throw std::runtime_error("World category owner");for(unsigned i=0;i<3;++i)if(slopport::sphereBits(start[i])!=slopport::sphereBits(fixture->values[i])||slopport::sphereBits(end[i])!=slopport::sphereBits(fixture->values[i+3]))throw std::runtime_error("World category endpoints");
 slopport::CameraWorldCandidate value;bool result=fixture->candidate(category,{start[0],start[1],start[2]},{end[0],end[1],end[2]},value,mask,mode);if(result){std::copy(value.point.begin(),value.point.end(),point);std::copy(value.normal.begin(),value.normal.end(),normal);if(object)*object=entity;}return result;
}
static bool __fastcall entityCategory(void* owner,void*,void* excluded,float* start,float* end,float* point,float* normal,void** object,unsigned mode,unsigned mask){if(excluded!=expectedExcluded)throw std::runtime_error("World excluded list");return candidate(0,owner,start,end,point,normal,object,mode,mask);}
static bool __fastcall pairedCategory(void* owner,void*,float* start,float* end,float* point,float* normal,unsigned selector){if(selector>1)throw std::runtime_error("World category selector");return candidate(selector?1:2,owner,start,end,point,normal,nullptr,fixture->mode,fixture->mask);}
static bool __fastcall finalCategory(void* owner,void*,float* start,float* end,float* point,float* normal,unsigned mode){return candidate(3,owner,start,end,point,normal,nullptr,mode,fixture->mask);}
int main(int argc,char** argv){try{
 if(argc!=3)return 2;auto retail=loadRetail(argv[1]);Block body(retail,0x877840,0x877c3f,false);body.call(0x8778d8,reinterpret_cast<uintptr_t>(&entityCategory));for(unsigned site:{0x877968u,0x877a4fu})body.call(site,reinterpret_cast<uintptr_t>(&pairedCategory));body.call(0x877b3a,reinterpret_cast<uintptr_t>(&finalCategory));body.replace(0x129ba3c,reinterpret_cast<uintptr_t>(mapped(retail,0x129ba3c,4)),2);body.enable();
 std::ifstream input(argv[2]);unsigned index=0,differing=0;WorldQueryFixture source;
 while(input>>source.mask>>source.mode>>source.hits>>source.alternate){for(float& x:source.values){uint32_t bits;input>>bits;x=slopport::sphereFloat(bits);}if(!input)throw std::runtime_error("World query input shape");entity[0x6c]=source.alternate?8:0;
 for(unsigned precision:{0x200u,0x300u}){unsigned short previous,current;__asm fnstcw previous
 current=static_cast<unsigned short>((previous&~0xf00u)|precision);__asm fldcw current
 WorldQueryFixture host=source,modeled=source;fixture=&host;uint8_t owner[64]{},excluded[16]{};expectedOwner=owner;expectedExcluded=excluded;std::memcpy(owner+0x10,source.values.data()+13,16);
 std::array<float,3> start={source.values[0],source.values[1],source.values[2]},end={source.values[3],source.values[4],source.values[5]},point={source.values[6],source.values[7],source.values[8]},normal={source.values[9],source.values[10],source.values[11]};float margin=source.values[12];void* object=reinterpret_cast<void*>(0xdeadbeef);
 using Fn=bool(__thiscall*)(void*,void*,float*,float*,float*,float*,float*,void**,unsigned,unsigned);bool clear=reinterpret_cast<Fn>(body.code)(owner,excluded,start.data(),end.data(),point.data(),normal.data(),&margin,&object,source.mask,source.mode);
 std::array<uint32_t,10> actual{};for(unsigned i=0;i<3;++i){actual[i]=slopport::sphereBits(point[i]);actual[i+3]=slopport::sphereBits(normal[i]);}actual[6]=slopport::sphereBits(margin);actual[7]=object==entity?0x10203040:uint32_t(reinterpret_cast<uintptr_t>(object));actual[8]=clear;actual[9]=host.events;auto expected=worldQueryFixtureResult(modeled);
 std::printf("%u\t%u",index,precision==0x200?53:64);for(const auto& words:{actual,expected})for(uint32_t x:words)std::printf("\t%u",x);std::printf("\n");for(unsigned i=0;i<10;++i)if(actual[i]!=expected[i])++differing;
 __asm fldcw previous
 }++index;
 }
 std::fprintf(stderr,"world_query_cases=%u differing_words=%u\n",index,differing);return 0;
}catch(const std::exception& e){std::fprintf(stderr,"FAIL %s\n",e.what());return 1;}}
