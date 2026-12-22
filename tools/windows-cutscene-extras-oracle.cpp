// Original RemoveExtras body with authored entity/vector/world callback boundaries.
#include "windows-oracle-support.hpp"
#include <map>
#include <sstream>
struct Node {const char* text;unsigned length;};struct String {Node* node;};
struct Thing {uint32_t a,id,c;};struct Vec3{float x,y,z;};
template<class T> struct Vec {T* begin;T* end;T* cap;};
struct Actor {Node def,name;bool alive,drawable,limbo;Vec3 pos;float yaw;};
static Actor actors[9];static Actor targetActor;
static Node literals[128];static unsigned nextLiteral;
static std::vector<std::string> events;static bool registeredOther;static unsigned command;
static uint8_t sentinel;
static uint32_t bits(float v){uint32_t b;std::memcpy(&b,&v,4);return b;}
static Actor& actor(Thing* t){if(t->id==100)return targetActor;if(t->id<1||t->id>9)throw std::runtime_error("Invalid authored actor");return actors[t->id-1];}
static void* __fastcall construct(String* out,void*,const char* text,int){if(nextLiteral==128)throw std::runtime_error("Literal limit");auto& n=literals[nextLiteral++];n={text,unsigned(std::strlen(text))};out->node=&n;return out;}
static void* __fastcall empty(String* out,void*){out->node=nullptr;return out;}
static void __fastcall destruct(void*,void*){}
static const char* text(String* s){return s->node?s->node->text:"";}
static const char* __fastcall chars(String* s,void*){return text(s);}
static unsigned __fastcall length(String* s,void*){return s->node?s->node->length:0;}
static void* __fastcall assign(String* out,void*,String* from){*out=*from;return out;}
static void* __fastcall init(Thing* out,void*){*out={0,0,0};return out;}
static void* __fastcall copy(Thing* out,void*,Thing* from){*out=*from;return out;}
static bool __fastcall alive(Thing* t,void*){return t->id&&actor(t).alive;}
static void* __fastcall definition(Thing* t,void*,String* out){out->node=&actor(t).def;return out;}
static String named;
static void* __fastcall name(Thing* t,void*){named.node=&actor(t).name;return &named;}
static void* __fastcall find(void*,void*,void** out,String* query){const char* s=text(query);*out=(!std::strcmp(s,"Theresa")||(registeredOther&&!std::strcmp(s,"OwnOther")))?reinterpret_cast<void*>(1):&sentinel;return out;}
static Vec3 zero{};
static const Vec3* __fastcall position(Thing* t,void*){return t->id?&actor(t).pos:&zero;}
static float __fastcall angle(Thing* t,void*){return t->id?actor(t).yaw:0;}
static void __fastcall appendThing(Vec<Thing>* v,void*,Thing* t){if(v->end==v->cap)throw std::runtime_error("Thing limit");*v->end++=*t;}
static void __fastcall appendPos(Vec<Vec3>* v,void*,const Vec3* p){if(v->end==v->cap)throw std::runtime_error("Position limit");*v->end++=*p;}
static void __fastcall appendAngle(Vec<float>* v,void*,const float* p){if(v->end==v->cap)throw std::runtime_error("Angle limit");*v->end++=*p;}
static Thing population[9];
static void fill(Vec<Thing>* out){unsigned n=0;for(unsigned i=0;i<9;++i)if(i!=7||command>0)population[n++]={0,i+1,0};*out={population,population+n,population+9};}
static void __fastcall all(void*,void*,Vec<Thing>* out){events.push_back("A");fill(out);}
static void __fastcall area(void*,void*,String*,const Vec3*,float radius,Vec<Thing>* out){events.push_back("Q:"+std::to_string(bits(radius)));fill(out);}
static void* __fastcall resolve(Thing* out,String* token,void*){std::string value=text(token);events.push_back("R:"+value);*out={0,(!std::strcmp(value.c_str(),"target")||!std::strcmp(value.c_str(),"false"))?100u:0u,0};return out;}
static void __fastcall drawable(void*,void*,Thing* t,unsigned value){actor(t).drawable=value!=0;events.push_back("D:"+std::to_string(t->id)+":"+std::to_string(value));}
static void __fastcall limbo(void*,void*,Thing* t,unsigned value,unsigned notify){actor(t).limbo=value!=0;events.push_back("L:"+std::to_string(t->id)+":"+std::to_string(value)+":"+std::to_string(notify));}
static void __fastcall teleport(void*,void*,Thing* t,const Vec3* p,float yaw,unsigned a,unsigned b){if(a||b)throw std::runtime_error("Unexpected teleport flags");actor(t).pos=*p;actor(t).yaw=yaw;events.push_back("T:"+std::to_string(t->id)+":"+std::to_string(bits(p->x))+":"+std::to_string(bits(p->y))+":"+std::to_string(bits(p->z))+":"+std::to_string(bits(yaw)));}
__declspec(naked) static void invoke(void*,void*){__asm {
 mov eax,dword ptr [esp+4]
 mov edx,dword ptr [esp+8]
 push ebp
 push ebx
 push esi
 push edi
 mov ebp,edx
 xor edi,edi
 xor esi,esi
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
 if(argc!=3)return 2;auto retail=loadRetail(argv[1]);
 Block comparison(retail,0x4115a0,0x4115f8,false);comparison.enable();
 Block unequal(retail,0x99e960,0x99e9a1,false);unequal.call(0x99e990,reinterpret_cast<uintptr_t>(comparison.code));unequal.replace(0x122d70e,reinterpret_cast<uintptr_t>(mapped(retail,0x122d70e,1)),1);unequal.enable();
 Block falseWord(retail,0xcbee0c,0xcbee5e,false),nullWord(retail,0xcbee5e,0xcbeeb0,false);
 for(Block* b:{&falseWord,&nullWord}){b->call(b->start+17,reinterpret_cast<uintptr_t>(&construct));b->call(b->start+54,reinterpret_cast<uintptr_t>(&_stricmp));b->call(b->start+72,reinterpret_cast<uintptr_t>(&destruct));b->replace(0x129aaf4,reinterpret_cast<uintptr_t>(mapped(retail,0x129aaf4,1)),1);}
 falseWord.replace(0x12c1868,reinterpret_cast<uintptr_t>(mapped(retail,0x12c1868,1)),1);falseWord.enable();nullWord.replace(0x129c450,reinterpret_cast<uintptr_t>(mapped(retail,0x129c450,1)),1);nullWord.enable();
 Block floating(retail,0x99e690,0x99e744,false);for(uint32_t value:{0x122dedcu,0x1237f0cu,0x129a7b0u,0x129aaf4u}){
  unsigned count=0;for(unsigned i=0;i+4<=floating.end-floating.start;++i){uint32_t v;std::memcpy(&v,floating.code+i,4);if(v==value){uint32_t p=uint32_t(reinterpret_cast<uintptr_t>(mapped(retail,value,1)));std::memcpy(floating.code+i,&p,4);++count;i+=3;}}if(!count)throw std::runtime_error("Float literal missing");}floating.enable();
 std::map<unsigned,uintptr_t> calls={{0x6e7b40,reinterpret_cast<uintptr_t>(&init)},{0x99ebf0,reinterpret_cast<uintptr_t>(&construct)},{0x403a10,reinterpret_cast<uintptr_t>(&chars)},{0xbfeba8,reinterpret_cast<uintptr_t>(&_stricmp)},{0x99eae0,reinterpret_cast<uintptr_t>(&destruct)},{0x403a00,reinterpret_cast<uintptr_t>(&length)},{0xcbee5e,reinterpret_cast<uintptr_t>(nullWord.code)},{0xcbf9de,reinterpret_cast<uintptr_t>(&resolve)},{0x8ab980,reinterpret_cast<uintptr_t>(&copy)},{0x4aa840,reinterpret_cast<uintptr_t>(&destruct)},{0x99e690,reinterpret_cast<uintptr_t>(floating.code)},{0x4aa980,reinterpret_cast<uintptr_t>(&position)},{0x99e4b0,reinterpret_cast<uintptr_t>(&empty)},{0x4aa8d0,reinterpret_cast<uintptr_t>(&definition)},{0x99efb0,reinterpret_cast<uintptr_t>(&assign)},{0x99e960,reinterpret_cast<uintptr_t>(unequal.code)},{0x4aa8b0,reinterpret_cast<uintptr_t>(&name)},{0x4baa30,reinterpret_cast<uintptr_t>(&find)},{0x4ab130,reinterpret_cast<uintptr_t>(&alive)},{0x8adf90,reinterpret_cast<uintptr_t>(&appendThing)},{0x66e630,reinterpret_cast<uintptr_t>(&appendPos)},{0x4aaa40,reinterpret_cast<uintptr_t>(&angle)},{0x568850,reinterpret_cast<uintptr_t>(&appendAngle)},{0xcbee0c,reinterpret_cast<uintptr_t>(falseWord.code)},{0x4abe90,reinterpret_cast<uintptr_t>(&copy)}};
 Block body(retail,0xcc6b21,0xcc7081,true);std::ifstream bindings(argv[2]);unsigned site,targetAddress;while(bindings>>std::hex>>site>>targetAddress){auto f=calls.find(targetAddress);if(f==calls.end())throw std::runtime_error("Unmapped helper");body.call(site,f->second);}if(!bindings.eof())throw std::runtime_error("Bad bindings");
 for(uint32_t literal:{0x12c2098u,0x12c2090u,0x122d70eu,0x1259b50u,0x1259b30u})body.replace(literal,reinterpret_cast<uintptr_t>(mapped(retail,literal,1)),1);
 void* table[512]{};table[0x150/4]=reinterpret_cast<void*>(&all);table[0x130/4]=reinterpret_cast<void*>(&area);table[0x7fc/4]=reinterpret_cast<void*>(&drawable);table[0x714/4]=reinterpret_cast<void*>(&limbo);table[0x764/4]=reinterpret_cast<void*>(&teleport);void** api=table;void* apiObject=&api;body.replace(0x143e8f8,reinterpret_cast<uintptr_t>(&apiObject),10);body.enable();
 const char* firsts[]={"true","TRUE","True","false","FALSE","False","0","1","","yes","no"," false ","truex","falsex","null","NULL",nullptr};
 const char* seconds[]={"","null","NULL","false","FALSE","limbo","LIMBO","return","RETURN","target","unknown"," limbo "};unsigned scenario=0;
 const char* defs[]={"CREATURE_YOUNG_SISTER","CREATURE_OWN","CREATURE_DEMON_DOOR_FACE_01","CREATURE_NW_DEMON_DOOR_FACE_01","creature_demon_door_face_01","CREATURE_OWN","CREATURE_OWN","CREATURE_NEW","CREATURE_OWN"};
 const char* names[]={"Theresa","OwnOther","Demon1","Demon2","LowerDef","","Dead","New","theresa"};
 for(const char* setting:firsts)for(const char* mode:seconds)for(unsigned bounded=0;bounded<2;++bounded){
  uint8_t frameBytes[32768]{};auto frame=frameBytes+16384;Thing saved[128]{};Vec3 positions[128]{};float angles[128]{};Vec<Thing> sv{saved,saved,saved+128};Vec<Vec3> pv{positions,positions,positions+128};Vec<float> av{angles,angles,angles+128};std::memcpy(frame-0x50c,&sv,sizeof(sv));std::memcpy(frame-0x880,&pv,sizeof(pv));std::memcpy(frame-0x868,&av,sizeof(av));void* sent=&sentinel;std::memcpy(frame-0xbb8,&sent,4);registeredOther=false;
  for(unsigned i=0;i<9;++i)actors[i]={{defs[i],unsigned(std::strlen(defs[i]))},{names[i],unsigned(std::strlen(names[i]))},i!=6,true,false,{float(i*3+1),float(i*3+2),float(i*3+3)},float(i)*.25f};targetActor={{"",0},{"",0},true,true,false,{90,91,92},1.25f};
  for(command=0;command<6;++command){
   if(command>0)registeredOther=true;if(command==3)actors[1].alive=false;
   const char* a=command==0?setting:(command==1||command==3||command==5)?"false":"true";const char* b=command==0?mode:command==1?"return":command==2?"target":command==3?"":"limbo";
   const char* args[]={a,b,bounded?"target":"",bounded?"2.5":""};Node nodes[4]{};for(unsigned k=0;k<4;++k){const char* q=args[k];nodes[k]={q?q:"",unsigned(q?std::strlen(q):0)};String str{q?&nodes[k]:nullptr};std::memcpy(frame+0x28+k*4,&str,4);}nextLiteral=0;events.clear();invoke(body.code,frame);
   auto* selected=reinterpret_cast<Vec<Thing>*>(frame-0x50c);std::printf("%u\t%u\t%u\t",scenario,command,unsigned(selected->end-selected->begin));
   for(size_t i=0;i<events.size();++i)std::printf("%s%s",i?"|":"",events[i].c_str());std::printf("\t");
   for(unsigned i=0;i<9;++i){auto& x=actors[i];std::printf("%s%u,%u,%u,%u,%u,%u,%u,%u",i?";":"",i+1,unsigned(x.alive),unsigned(x.drawable),unsigned(x.limbo),bits(x.pos.x),bits(x.pos.y),bits(x.pos.z),bits(x.yaw));}std::printf("\n");
  }++scenario;
 }
 return 0;
}catch(const std::exception& e){std::fprintf(stderr,"FAIL: %s\n",e.what());return 1;}}
