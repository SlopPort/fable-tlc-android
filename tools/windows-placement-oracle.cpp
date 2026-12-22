// Test only. No retail bytes are embedded or distributed.
#include "windows-oracle-support.hpp"
#include <array>
#include <cmath>
int main(int argc,char** argv) {
 static_assert(sizeof(void*)==4,"Requires x86");
 try {
  if(argc!=4)throw std::runtime_error("usage: oracle Fable.exe inputs.bin outputs.bin");
  auto file=loadRetail(argv[1]);
  auto release=[](uint8_t* p){if(p)VirtualFree(p,0,MEM_RELEASE);};
  std::unique_ptr<uint8_t,decltype(release)> page(static_cast<uint8_t*>(VirtualAlloc(nullptr,4096,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE)),release);
  if(!page)throw std::runtime_error("Allocation failed");
  std::memcpy(page.get(),mapped(file,0x00a357b0,318),318);
  DWORD old;
  if(!VirtualProtect(page.get(),4096,PAGE_EXECUTE_READ,&old)||!FlushInstructionCache(GetCurrentProcess(),page.get(),4096))throw std::runtime_error("Code protection failed");
  using Build=void(__thiscall*)(void*,const float*,const float*,float);
  auto build=reinterpret_cast<Build>(page.get());
  std::ifstream input(argv[2],std::ios::binary);std::ofstream output(argv[3],std::ios::binary);
  uint32_t count=0;input.read(reinterpret_cast<char*>(&count),4);
  if(!input||count==0||count>2048)throw std::runtime_error("Input count out of bounds");
  output.write(reinterpret_cast<const char*>(&count),4);
  for(uint32_t i=0;i<count;++i) {
   std::array<float,10> values{},before{};input.read(reinterpret_cast<char*>(values.data()),sizeof(values));
   if(!input)throw std::runtime_error("Truncated inputs");
   for(float v:values)if(!std::isfinite(v))throw std::runtime_error("Non-finite input");
   before=values;alignas(16) uint8_t object[80];std::memset(object,0xa5,sizeof(object));
   build(object,values.data(),values.data()+3,values[9]);
   if(values!=before)throw std::runtime_error("Input modified");
   for(size_t j=0;j<sizeof(object);++j)if((j<16||j>=64)&&object[j]!=0xa5)throw std::runtime_error("Object guard modified");
   output.write(reinterpret_cast<const char*>(object+16),48);
  }
  if(input.peek()!=EOF||!output)throw std::runtime_error("Trailing input or output failure");
  return 0;
 }catch(const std::exception& e){std::fprintf(stderr,"FAIL: %s\n",e.what());return 1;}
}
