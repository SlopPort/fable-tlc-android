static ObstacleFixture* fixture;static uint8_t entity[256];static unsigned entityCalls,anchorCalls,gateCalls;
static bool __fastcall enabled(void*,void*){++gateCalls;return (fixture->controls&2)!=0;}
static void* __fastcall getEntity(void*,void*){++entityCalls;return entity;}
static float* __fastcall anchor(void*,void*,float* out,float fraction){if(fraction!=1)throw std::runtime_error("Camera anchor fraction");++anchorCalls;std::copy_n(fixture->values.begin()+6,3,out);return out;}
static bool __fastcall query(void*,void*,float* start,float* end,float* point,float* normal,float* offset,uint32_t* flags,unsigned mask,unsigned mode){
 slopport::CameraRayValues response;response.offset=*offset;response.entity=*flags;bool result=fixture->query({start[0],start[1],start[2]},{end[0],end[1],end[2]},response,mask,mode);std::copy(response.point.begin(),response.point.end(),point);std::copy(response.normal.begin(),response.normal.end(),normal);*offset=response.offset;*flags=response.entity;return result;
}
int main(int argc,char** argv){try{
 if(argc!=3)return 2;auto retail=loadRetail(argv[1]);Block trace(retail,0x84d2f0,0x84d78d,false),adjust(retail,0x84db30,0x84dc04,false),unit(retail,0xa14440,0xa1447d,false),correction(retail,0x84ccc0,0x84cd0d,false);
 for(unsigned site:{0x84d3aau,0x84d40du,0x84d448u,0x84d4abu})trace.call(site,reinterpret_cast<uintptr_t>(unit.code));
 for(unsigned site:{0x84d4dau,0x84d5bdu,0x84d630u,0x84d699u,0x84d746u})trace.call(site,reinterpret_cast<uintptr_t>(&query));
 for(unsigned site:{0x84d6b9u,0x84d766u})trace.call(site,reinterpret_cast<uintptr_t>(correction.code));
 trace.replace(0x125a678,reinterpret_cast<uintptr_t>(mapped(retail,0x125a678,4)),1);trace.replace(0x129ba3c,reinterpret_cast<uintptr_t>(mapped(retail,0x129ba3c,4)),2);trace.replace(0x125d4f0,reinterpret_cast<uintptr_t>(mapped(retail,0x125d4f0,4)),12);unit.replace(0x122ded8,reinterpret_cast<uintptr_t>(mapped(retail,0x122ded8,4)),1);
 adjust.call(0x84db54,reinterpret_cast<uintptr_t>(&getEntity));adjust.call(0x84db66,reinterpret_cast<uintptr_t>(&anchor));for(unsigned site:{0x84dbacu,0x84dbdfu})adjust.call(site,reinterpret_cast<uintptr_t>(trace.code));
 trace.enable();adjust.enable();unit.enable();correction.enable();std::ifstream input(argv[2]);unsigned index=0,differing=0;
 ObstacleFixture source;
 while(input>>source.controls>>source.pattern){for(float& x:source.values){uint32_t bits;input>>bits;x=slopport::sphereFloat(bits);}if(!input)throw std::runtime_error("Obstacle input shape");
 for(unsigned precision:{0x200u,0x300u}){unsigned short previous,current;__asm fnstcw previous
 current=static_cast<unsigned short>((previous&~0xf00u)|precision);__asm fldcw current
 ObstacleFixture host=source,modeled=source;fixture=&host;entityCalls=anchorCalls=gateCalls=0;
 uint8_t owner[256]{},manager[320]{},resource[128]{};uintptr_t vtable[20]{};vtable[6]=reinterpret_cast<uintptr_t>(&enabled);uintptr_t tableAddress=reinterpret_cast<uintptr_t>(vtable),managerAddress=reinterpret_cast<uintptr_t>(manager),resourceAddress=reinterpret_cast<uintptr_t>(resource);std::memcpy(owner,&tableAddress,4);std::memcpy(owner+0x40,&managerAddress,4);std::memcpy(owner+0x44,&resourceAddress,4);resource[0x74]=(source.controls&4)?1:0;owner[0xa0]=127;
 slopport::CameraPoint start={source.values[0],source.values[1],source.values[2]},end={source.values[3],source.values[4],source.values[5]},out={source.values[9],source.values[10],source.values[11]};bool result=false;
 if(source.controls&1){using Fn=void(__thiscall*)(void*,float*);reinterpret_cast<Fn>(adjust.code)(owner,end.data());out=end;}
 else {using Fn=bool(__thiscall*)(void*,float*,float*,float*);result=reinterpret_cast<Fn>(trace.code)(owner,start.data(),end.data(),out.data());}
 const bool wrapped=(source.controls&1)!=0,active=wrapped&&(source.controls&2);if(gateCalls!=unsigned(wrapped)||entityCalls!=unsigned(active)||anchorCalls!=unsigned(active))throw std::runtime_error("Obstacle wrapper boundary counts");
 std::array<uint32_t,106> actual{};for(unsigned i=0;i<3;++i)actual[i]=slopport::sphereBits(out[i]);actual[3]=result;actual[4]=owner[0xa0];actual[5]=host.count;std::copy(host.observed.begin(),host.observed.end(),actual.begin()+6);auto expected=obstacleFixtureResult(modeled);
 if(modeled.anchors!=unsigned(active)||modeled.gates!=unsigned(wrapped))throw std::runtime_error("Modeled obstacle wrapper boundary counts");
 std::printf("%u\t%u",index,precision==0x200?53:64);for(const auto& words:{actual,expected})for(uint32_t x:words)std::printf("\t%u",x);std::printf("\n");for(unsigned i=0;i<106;++i)if(actual[i]!=expected[i])++differing;
 __asm fldcw previous
 }++index;
 }
 std::fprintf(stderr,"obstacle_cases=%u differing_words=%u\n",index,differing);return 0;
}catch(const std::exception& e){std::fprintf(stderr,"FAIL %s\n",e.what());return 1;}}
