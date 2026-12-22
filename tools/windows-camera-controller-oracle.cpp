// Bounded original facing-angle/RHS construction; authored modulo/acos CRT boundaries.
#include "windows-oracle-support.hpp"
#include "../native/scripted-camera-controller.hpp"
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

static int clockValue;static unsigned clockCalls,entityCalls,positionCalls,subjectMode;static uint8_t entity[256];static float subjectPosition[3];
static int __cdecl clockNow(){++clockCalls;return clockValue;}
static void* __fastcall getEntity(void*,void*){++entityCalls;return subjectMode?entity:nullptr;}
static float* __fastcall position(void*,void*,float* out,float fraction){if(fraction!=1)throw std::runtime_error("Position fraction");++positionCalls;std::copy_n(subjectPosition,3,out);return out;}
static void store(void* memory,unsigned offset,const void* source,unsigned size){std::memcpy(static_cast<uint8_t*>(memory)+offset,source,size);}
static float load(const uint8_t* memory,unsigned offset){float value;std::memcpy(&value,memory+offset,4);return value;}
static std::array<float,12> snapshot(const uint8_t* controller){std::array<float,12> result{};for(unsigned i=0;i<12;++i)result[i]=load(controller,0x54+i*4);return result;}
int main(int argc,char** argv){try{
 if(argc!=3&&argc!=4)return 2;std::ofstream resets;if(argc==4){resets.open(argv[3]);if(!resets)throw std::runtime_error("Reset trace output");}auto retail=loadRetail(argv[1]);Block init(retail,0x851ed0,0x85203d,false),update(retail,0x853580,0x853669,false),done(retail,0x852090,0x8520b9,false),reset(retail,0x852040,0x852084,false);
 init.call(0x85201d,reinterpret_cast<uintptr_t>(&clockNow));init.replace(0x122ded8,reinterpret_cast<uintptr_t>(mapped(retail,0x122ded8,4)),1);
 update.call(0x853586,reinterpret_cast<uintptr_t>(&clockNow));for(unsigned site:{0x8535d5u,0x8535e0u,0x8535f0u})update.call(site,reinterpret_cast<uintptr_t>(&getEntity));update.call(0x853602,reinterpret_cast<uintptr_t>(&position));done.call(0x8520a4,reinterpret_cast<uintptr_t>(&clockNow));for(Block* b:{&init,&update,&done,&reset})b->enable();
 std::ifstream input(argv[2]);unsigned index=0,terminate,stepCount,mismatches=0;int start,duration;uint32_t fovBits;
 while(input>>start>>duration>>terminate>>fovBits>>stepCount){std::array<float,12> vectors;for(float& x:vectors){uint32_t word;input>>word;x=slopport::sphereFloat(word);}if(!input)throw std::runtime_error("Controller corpus");
 struct Step{int now;unsigned subject;float eye[3],position[3];};std::vector<Step> steps(stepCount);for(auto& step:steps){input>>step.now>>step.subject;for(float* vector:{step.eye,step.position})for(unsigned i=0;i<3;++i){uint32_t word;input>>word;vector[i]=slopport::sphereFloat(word);}}if(!input)throw std::runtime_error("Controller steps");
 for(unsigned precision:{0x200u,0x300u}){unsigned short previous,current;__asm fnstcw previous
 current=static_cast<unsigned short>((previous&~0xf00u)|precision);__asm fldcw current
 uint8_t controller[160]{},owner[160]{};uintptr_t ownerAddress=reinterpret_cast<uintptr_t>(owner);store(controller,0x38,&ownerAddress,4);controller[0x40]=uint8_t(terminate);clockValue=start;clockCalls=entityCalls=positionCalls=0;
 using Init=void(__thiscall*)(void*,const float*,const float*,const float*,const float*,int,float);reinterpret_cast<Init>(init.code)(controller,vectors.data(),vectors.data()+3,vectors.data()+6,vectors.data()+9,duration,slopport::sphereFloat(fovBits));
 auto model=slopport::ScriptedCameraController::create(vectors,start,duration,slopport::sphereFloat(fovBits),terminate!=0);
 int originalDeadline;std::memcpy(&originalDeadline,controller+0x84,4);if(originalDeadline!=model.deadline||bool(controller[0x8c])!=model.stationary||slopport::sphereBits(load(controller,0x88))!=slopport::sphereBits(model.fov)||clockCalls!=1)throw std::runtime_error("Controller initialization metadata mismatch");
 for(unsigned tick=0;tick<stepCount;++tick){const auto& step=steps[tick];clockValue=step.now;subjectMode=step.subject;entity[0x91]=subjectMode==2?1:0;std::copy_n(step.position,3,subjectPosition);store(owner,0x54,step.eye,12);clockCalls=entityCalls=positionCalls=0;
 using Update=void(__thiscall*)(void*);using Done=bool(__thiscall*)(void*);reinterpret_cast<Update>(update.code)(controller);bool finished=reinterpret_cast<Done>(done.code)(controller);
 slopport::CameraVector eye={step.eye[0],step.eye[1],step.eye[2]},subject={step.position[0],step.position[1],step.position[2]};model.update(eye,step.now,step.subject==1?&subject:nullptr);
 auto original=snapshot(controller);std::array<float,12> modeled{};for(unsigned i=0;i<3;++i){modeled[i]=model.eyeDelta[i];modeled[3+i]=model.targetDelta[i];modeled[6+i]=model.target[i];modeled[9+i]=model.initialEye[i];}
 std::printf("%u\t%u\t%u",index,precision==0x200?53:64,tick);for(float x:original)std::printf("\t%u",slopport::sphereBits(x));for(unsigned i=0;i<3;++i)std::printf("\t%u",slopport::sphereBits(load(owner,0x54+i*4)));for(unsigned i=0;i<3;++i)std::printf("\t%u",slopport::sphereBits(load(owner,0x10+i*4)));std::printf("\t%u\t%d\t%u\t%u\t%u",slopport::sphereBits(load(owner,0x84)),finished,clockCalls,entityCalls,positionCalls);
 for(float x:modeled)std::printf("\t%u",slopport::sphereBits(x));for(float x:eye)std::printf("\t%u",slopport::sphereBits(x));for(float x:model.target)std::printf("\t%u",slopport::sphereBits(x));std::printf("\t%u\t%d\n",slopport::sphereBits(model.fov),model.finished(step.now));
 for(unsigned i=0;i<12;++i)if(std::abs(original[i]-modeled[i])>0.00002f)++mismatches;for(unsigned i=0;i<3;++i)if(std::abs(load(owner,0x54+i*4)-eye[i])>0.00002f||slopport::sphereBits(load(owner,0x10+i*4))!=slopport::sphereBits(model.target[i]))++mismatches;if(finished!=model.finished(step.now))++mismatches;
 if(resets.is_open()){
  uint8_t alternate[160];std::memset(alternate,0x5a,sizeof(alternate));uint8_t before[160];std::memcpy(before,alternate,sizeof(before));uint8_t savedController[160];
  uintptr_t alternateAddress=reinterpret_cast<uintptr_t>(alternate);store(controller,0x38,&alternateAddress,4);std::memcpy(savedController,controller,sizeof(controller));
  reinterpret_cast<Update>(reset.code)(controller);
  if(std::memcmp(savedController,controller,sizeof(controller)))throw std::runtime_error("Reset mutated controller");
  for(unsigned i=0;i<sizeof(alternate);++i){bool written=(i>=0x10&&i<0x1c)||(i>=0x54&&i<0x60)||(i>=0x84&&i<0x88);if(!written&&alternate[i]!=before[i])throw std::runtime_error("Reset overwrote unrelated owner state");}
  auto initialEye=model.resetEye();resets<<index<<'\t'<<(precision==0x200?53:64)<<'\t'<<tick;
  for(unsigned offset:{0x54u,0x58u,0x5cu,0x10u,0x14u,0x18u,0x84u})resets<<'\t'<<slopport::sphereBits(load(alternate,offset));
  for(float x:initialEye)resets<<'\t'<<slopport::sphereBits(x);for(float x:model.target)resets<<'\t'<<slopport::sphereBits(x);resets<<'\t'<<slopport::sphereBits(model.fov)<<'\n';
  for(unsigned i=0;i<3;++i)if(slopport::sphereBits(load(alternate,0x54+i*4))!=slopport::sphereBits(initialEye[i])||slopport::sphereBits(load(alternate,0x10+i*4))!=slopport::sphereBits(model.target[i]))++mismatches;
  store(controller,0x38,&ownerAddress,4);
 }

 }__asm fldcw previous
 }++index;
 }
 std::fprintf(stderr,"controller_cases=%u mismatches=%u\n",index,mismatches);return mismatches?1:0;
}catch(const std::exception& e){std::fprintf(stderr,"FAIL %s\n",e.what());return 1;}}
