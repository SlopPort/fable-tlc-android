#include "windows-oracle-support.hpp"
#include <array>
#include <sstream>
#include <map>
struct Block {
 uint8_t* code;unsigned start,end;
 Block(const std::vector<uint8_t>& file,unsigned a,unsigned b):start(a),end(b){code=static_cast<uint8_t*>(VirtualAlloc(nullptr,4096,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE));if(!code)throw std::runtime_error("Allocation failed");std::memcpy(code,mapped(file,a,b-a),b-a);}
 ~Block(){VirtualFree(code,0,MEM_RELEASE);}
 void call(unsigned site,uintptr_t target){if(code[site-start]!=0xe8)throw std::runtime_error("Expected call");int32_t d=int32_t(target-reinterpret_cast<uintptr_t>(code+site-start+5));std::memcpy(code+site-start+1,&d,4);}
 void enable(){DWORD old;if(!VirtualProtect(code,4096,PAGE_EXECUTE_READ,&old)||!FlushInstructionCache(GetCurrentProcess(),code,4096))throw std::runtime_error("Enable failed");}
};
struct Actor {unsigned id;};static std::string events;static std::map<uintptr_t,unsigned> nodeIds;
static void event(char type,unsigned id){if(!events.empty())events+='|';events+=type;events+=std::to_string(id);}
static void __fastcall destroyed(Actor* actor,void*){event('D',actor->id);}
static void __fastcall refreshed(Actor* actor,void*){event('R',actor->id);}
static void __cdecl freedControl(uintptr_t* ref){event('C',reinterpret_cast<Actor*>(ref[2])->id);}
static void __cdecl freedNode(uintptr_t* node){event('N',nodeIds.at(reinterpret_cast<uintptr_t>(node)));}
int main(int argc,char** argv){try{
 static_assert(sizeof(void*)==4,"Requires x86");if(argc!=2)return 2;auto file=loadRetail(argv[1]);Block frame(file,0x7047d0,0x704852);
 frame.call(0x704811,reinterpret_cast<uintptr_t>(&freedControl));frame.call(0x704820,reinterpret_cast<uintptr_t>(&freedNode));frame.call(0x704843,reinterpret_cast<uintptr_t>(&refreshed));frame.enable();
 using Frame=void(__thiscall*)(void*);
 for(unsigned scenario=0;scenario<64;++scenario){
  uintptr_t head[6]{},nodes[3][6]{},refs[3][3]{},manager=reinterpret_cast<uintptr_t>(head);Actor actors[3]={{1},{2},{3}};unsigned counts[3]={1+scenario/16,1+(scenario/4)%4,1+scenario%4};
  head[0]=reinterpret_cast<uintptr_t>(nodes[0]);head[1]=reinterpret_cast<uintptr_t>(nodes[2]);
  for(unsigned i=0;i<3;++i){nodes[i][0]=reinterpret_cast<uintptr_t>(i==2?head:nodes[i+1]);nodes[i][1]=reinterpret_cast<uintptr_t>(i==0?head:nodes[i-1]);nodes[i][4]=reinterpret_cast<uintptr_t>(&actors[i]);nodes[i][5]=reinterpret_cast<uintptr_t>(refs[i]);refs[i][0]=counts[i];refs[i][1]=reinterpret_cast<uintptr_t>(&destroyed);refs[i][2]=reinterpret_cast<uintptr_t>(&actors[i]);}
  nodeIds.clear();for(unsigned i=0;i<3;++i)nodeIds[reinterpret_cast<uintptr_t>(nodes[i])]=i+1;
  events.clear();reinterpret_cast<Frame>(frame.code)(&manager);unsigned mask=0;auto* cursor=reinterpret_cast<uintptr_t*>(head[0]);unsigned visited=0;
  while(cursor!=head){if(++visited>3)throw std::runtime_error("Cyclic list");auto id=reinterpret_cast<Actor*>(cursor[4])->id;mask|=1u<<(id-1);if(reinterpret_cast<uintptr_t*>(cursor[0])[1]!=reinterpret_cast<uintptr_t>(cursor))throw std::runtime_error("Broken links");cursor=reinterpret_cast<uintptr_t*>(cursor[0]);}
  std::printf("%u\t%u\t%u\t%u\t%u\t%s\n",scenario,counts[0],counts[1],counts[2],mask,events.c_str());
 }
 return 0;
}catch(const std::exception& e){std::fprintf(stderr,"FAIL: %s\n",e.what());return 1;}}
