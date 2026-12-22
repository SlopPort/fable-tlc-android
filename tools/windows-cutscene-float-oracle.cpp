// Executes original GFCharStringToFloat at three x87 precision controls.
#include "windows-oracle-support.hpp"
#include "../native/cutscene-float.hpp"
static void convert(void* code,void* token,float* value,uint8_t* extended){
 __asm {
  mov ecx,token
  mov eax,code
  call eax
  mov edx,extended
  fstp tbyte ptr [edx]
  fld tbyte ptr [edx]
  mov edx,value
  fstp dword ptr [edx]
 }
}
int main(int argc,char** argv){try{
 static_assert(sizeof(void*)==4,"Requires x86");if(argc!=3)return 2;auto retail=loadRetail(argv[1]);constexpr unsigned start=0x99e690,end=0x99e744;
 auto release=[](uint8_t* p){if(p)VirtualFree(p,0,MEM_RELEASE);};std::unique_ptr<uint8_t,decltype(release)> code(static_cast<uint8_t*>(VirtualAlloc(nullptr,4096,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE)),release);if(!code)throw std::runtime_error("Allocation failed");std::memcpy(code.get(),mapped(retail,start,end-start),end-start);
 unsigned references=0;for(size_t i=0;i+4<=end-start;++i){uint32_t value;std::memcpy(&value,code.get()+i,4);if(value==0x122dedc||value==0x1237f0c||value==0x129a7b0||value==0x129aaf4){uint32_t ptr=uint32_t(reinterpret_cast<uintptr_t>(mapped(retail,value,1)));std::memcpy(code.get()+i,&ptr,4);++references;i+=3;}}if(references!=6)throw std::runtime_error("Unexpected absolute references");DWORD old;if(!VirtualProtect(code.get(),4096,PAGE_EXECUTE_READ,&old)||!FlushInstructionCache(GetCurrentProcess(),code.get(),4096))throw std::runtime_error("Cannot enable block");
 std::ifstream input(argv[2]);if(!input)throw std::runtime_error("Missing fixtures");std::string line;unsigned index=0;
 while(std::getline(input,line)){
  struct Node {const char* text;unsigned length;}node{line.c_str(),unsigned(line.size())};struct String {Node* node;}token{index==0?nullptr:&node};if(line.size()>32768)throw std::runtime_error("Token limit");
  unsigned short modelPrevious,modelCurrent;__asm {fnstcw modelPrevious}
  modelCurrent=static_cast<unsigned short>((modelPrevious&~0xf00u)|0x200u);__asm fldcw modelCurrent
  const float modeled=slopport::cutsceneFloat53(index==0?std::string():line);uint32_t modelBits;std::memcpy(&modelBits,&modeled,4);__asm fldcw modelPrevious
  for(unsigned precision:{0u,0x200u,0x300u}){
   unsigned short previous,current;__asm {fnstcw previous}current=static_cast<unsigned short>((previous&~0xf00u)|precision);__asm fnclex
   __asm fldcw current
   float value;uint8_t extended[10];convert(code.get(),&token,&value,extended);__asm fnclex
   __asm fldcw previous
   uint32_t bits;std::memcpy(&bits,&value,4);
   std::printf("%u\t%u\t%u\t",index,precision==0?24:precision==0x200?53:64,bits);for(unsigned char byte:extended)std::printf("%02x",unsigned(byte));std::printf("\t%u\n",modelBits);
  }++index;
 }
 return 0;
}catch(const std::exception& e){std::fprintf(stderr,"FAIL: %s\n",e.what());return 1;}}
