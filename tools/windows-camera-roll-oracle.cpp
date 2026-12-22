// Bounded original facing-angle/RHS construction; authored modulo/acos CRT boundaries.
#include "windows-oracle-support.hpp"
#include "../native/camera-view.hpp"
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


static bool equalValue(uint32_t a,uint32_t b,float tolerance){float x=slopport::sphereFloat(a),y=slopport::sphereFloat(b);return (std::isnan(x)&&std::isnan(y))||(a==b)||(std::isfinite(x)&&std::isfinite(y)&&std::abs(x-y)<=tolerance);}
int main(int argc,char** argv){try{
 if(argc!=3)return 2;auto retail=loadRetail(argv[1]);Block point(retail,0xa0c2b0,0xa0c380,false),unit(retail,0xa14440,0xa1447d,false),fov(retail,0xa0bed0,0xa0bf00,false),roll(retail,0x84cd10,0x84cdd2,false),rotate(retail,0xa13c60,0xa13cd8,false),matrix(retail,0xa55f90,0xa56093,false),basis(retail,0xa0be30,0xa0be74,false);
 for(unsigned site:{0xa0c304u,0xa0c30cu,0xa0c36bu,0xa0c373u})point.call(site,reinterpret_cast<uintptr_t>(unit.code));
 point.replace(0x122dedc,reinterpret_cast<uintptr_t>(mapped(retail,0x122dedc,4)),1);point.replace(0x122ded8,reinterpret_cast<uintptr_t>(mapped(retail,0x122ded8,4)),1);unit.replace(0x122ded8,reinterpret_cast<uintptr_t>(mapped(retail,0x122ded8,4)),1);fov.replace(0x122dedc,reinterpret_cast<uintptr_t>(mapped(retail,0x122dedc,4)),1);
 roll.call(0x84cda2,reinterpret_cast<uintptr_t>(unit.code));roll.call(0x84cdb5,reinterpret_cast<uintptr_t>(rotate.code));roll.call(0x84cdc6,reinterpret_cast<uintptr_t>(basis.code));rotate.call(0xa13c74,reinterpret_cast<uintptr_t>(matrix.code));basis.call(0xa0be63,reinterpret_cast<uintptr_t>(unit.code));basis.call(0xa0be6b,reinterpret_cast<uintptr_t>(unit.code));
 matrix.replace(0x124f2b8,reinterpret_cast<uintptr_t>(mapped(retail,0x124f2b8,8)),1);
 for(Block* b:{&point,&unit,&fov,&roll,&rotate,&matrix,&basis})b->enable();std::ifstream input(argv[2]);unsigned index=0,mode,mismatches=0;
 while(input>>mode){slopport::CameraViewWords source;for(auto& x:source)input>>x;std::array<float,3> target;for(float& x:target){uint32_t word;input>>word;x=slopport::sphereFloat(word);}uint32_t fovWord,auxiliary;input>>fovWord>>auxiliary;uint32_t turnsWord;input>>turnsWord;if(!input)throw std::runtime_error("View corpus");
 for(unsigned precision:{0x200u,0x300u}){unsigned short previous,current;__asm fnstcw previous
 current=static_cast<unsigned short>((previous&~0xf00u)|precision);__asm fldcw current
 auto original=source,modeled=source;
 if(mode&1){using Point=void(__thiscall*)(void*,const float*);reinterpret_cast<Point>(point.code)(original.data(),target.data());modeled=slopport::cameraViewPointAt(modeled,target);}
 if(mode&4){using Roll=void(__thiscall*)(void*,uint32_t);reinterpret_cast<Roll>(roll.code)(original.data(),turnsWord);modeled=slopport::cameraViewRoll(modeled,slopport::sphereFloat(turnsWord));}
 if(mode&2){using Fov=void(__thiscall*)(void*,uint32_t,uint32_t);reinterpret_cast<Fov>(fov.code)(original.data(),fovWord,auxiliary);modeled=slopport::cameraViewFov(modeled,fovWord,auxiliary);}
 std::printf("%u\t%u",index,precision==0x200?53:64);for(auto x:original)std::printf("\t%u",x);for(auto x:modeled)std::printf("\t%u",x);std::printf("\n");
 for(unsigned i=0;i<14;++i){bool computed=(mode&5)&&i>=3&&i<9;if(computed?!equalValue(original[i],modeled[i],(mode&1)?1e-12f:0.00002f):original[i]!=modeled[i])++mismatches;}
 __asm fldcw previous
 }++index;
 }
 std::fprintf(stderr,"view_cases=%u mismatches=%u\n",index,mismatches);return mismatches?1:0;
}catch(const std::exception& e){std::fprintf(stderr,"FAIL %s\n",e.what());return 1;}}
