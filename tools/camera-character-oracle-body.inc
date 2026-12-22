static float rootPosition[3],resource60,getter664ba0,resource5c,requestedHeight;
static unsigned controls,entityCalls,rootCalls,propertyCalls,eligibilityCalls,reads60,reads5c,readsCurrent,heightCalls,gateCalls;
static uint8_t entity[256];
static bool __fastcall gate(void*,void*){++gateCalls;return (controls&1)!=0;}
static void* __fastcall getEntity(void*,void*){++entityCalls;return entity;}
static void* __fastcall property(void*,void*){++propertyCalls;return entity;}
static bool __fastcall eligibility(void*,void*){++eligibilityCalls;return (controls&4)!=0;}
static float* __fastcall root(void*,void*){++rootCalls;return rootPosition;}
static float __fastcall get60(void*,void*){++reads60;return resource60;}
static float __fastcall get5c(void*,void*){++reads5c;return resource5c;}
static float __fastcall getCurrent(void*,void*){++readsCurrent;return getter664ba0;}
static float __fastcall height(void*,void*){++heightCalls;return requestedHeight;}
int main(int argc,char** argv){try{
 if(argc!=3)return 2;auto retail=loadRetail(argv[1]);Block body(retail,0x84d910,0x84db2e,false);
 for(unsigned site:{0x84d92cu,0x84d944u,0x84d96bu,0x84d99fu})body.call(site,reinterpret_cast<uintptr_t>(&getEntity));
 body.call(0x84d94b,reinterpret_cast<uintptr_t>(&property));body.call(0x84d952,reinterpret_cast<uintptr_t>(&eligibility));body.call(0x84d9a6,reinterpret_cast<uintptr_t>(&root));body.call(0x84d9e1,reinterpret_cast<uintptr_t>(&get60));body.call(0x84d9ec,reinterpret_cast<uintptr_t>(&getCurrent));body.call(0x84da4a,reinterpret_cast<uintptr_t>(&get5c));
 for(auto entry:{std::pair<unsigned,unsigned>(0x122ded8,4),{0x122dedc,3},{0x1231564,1}})body.replace(entry.first,reinterpret_cast<uintptr_t>(mapped(retail,entry.first,4)),entry.second);
 body.enable();std::ifstream input(argv[2]);unsigned index=0,mismatches=0;
 while(input>>controls){std::array<float,13> v;for(float& x:v){uint32_t bits;input>>bits;x=slopport::sphereFloat(bits);}if(!input)throw std::runtime_error("Character input shape");std::copy_n(v.begin()+6,3,rootPosition);resource60=v[9];getter664ba0=v[10];resource5c=v[11];requestedHeight=v[12];entity[0x10]=(controls&2)?2:1;
 for(unsigned precision:{0x200u,0x300u}){unsigned short previous,current;__asm fnstcw previous
 current=static_cast<unsigned short>((previous&~0xf00u)|precision);__asm fldcw current
 uint8_t owner[256]{},manager[320]{};uintptr_t vtable[20]{};vtable[8]=reinterpret_cast<uintptr_t>(&gate);vtable[15]=reinterpret_cast<uintptr_t>(&height);uintptr_t tableAddress=reinterpret_cast<uintptr_t>(vtable),managerAddress=reinterpret_cast<uintptr_t>(manager);std::memcpy(owner,&tableAddress,4);std::memcpy(owner+0x40,&managerAddress,4);
 std::array<float,3> eye={v[0],v[1],v[2]},target={v[3],v[4],v[5]},rootValue={v[6],v[7],v[8]};auto expected=slopport::cameraCharacterAdjust(eye,target,rootValue,resource60,getter664ba0,resource5c,requestedHeight,(controls&1)!=0,(controls&2)!=0,(controls&4)!=0);
 entityCalls=rootCalls=propertyCalls=eligibilityCalls=reads60=reads5c=readsCurrent=heightCalls=gateCalls=0;
 using Fn=void(__thiscall*)(void*,float*,float*);reinterpret_cast<Fn>(body.code)(owner,eye.data(),target.data());
 const bool enabled=(controls&1)!=0,typed=enabled&&(controls&2),active=typed&&(controls&4);
 if(gateCalls!=1||entityCalls!=unsigned(!enabled?0:!typed?1:!active?2:4)||propertyCalls!=unsigned(typed)||eligibilityCalls!=unsigned(typed)||rootCalls!=unsigned(active)||reads60!=unsigned(active)||reads5c!=unsigned(active)||readsCurrent!=unsigned(active)||heightCalls!=unsigned(active))throw std::runtime_error("Character gate/getter coverage");
 std::printf("%u\t%u",index,precision==0x200?53:64);for(const auto& a:{eye,target,expected.eye,expected.target})for(float x:a)std::printf("\t%u",slopport::sphereBits(x));std::printf("\n");
 for(unsigned i=0;i<6;++i){const float a=i<3?eye[i]:target[i-3],b=i<3?expected.eye[i]:expected.target[i-3];if(!(slopport::sphereBits(a)==slopport::sphereBits(b)||(std::isnan(a)&&std::isnan(b))))++mismatches;}
 __asm fldcw previous
 }++index;
 }
 std::fprintf(stderr,"character_cases=%u differing_words=%u\n",index,mismatches);return 0;
}catch(const std::exception& e){std::fprintf(stderr,"FAIL %s\n",e.what());return 1;}}
