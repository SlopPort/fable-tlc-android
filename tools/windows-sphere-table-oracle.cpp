// Test-only bounded execution of the retail reciprocal-square-root table initializer.
#include "windows-oracle-support.hpp"
int main(int argc,char** argv){try{
 static_assert(sizeof(void*)==4,"x86 oracle required");
 if(argc!=3)throw std::runtime_error("Expected EXE and table output");
 auto retail=loadRetail(argv[1]);
 auto release=[](uint8_t* p){if(p)VirtualFree(p,0,MEM_RELEASE);};
 using Page=std::unique_ptr<uint8_t,decltype(release)>;
 Page code(static_cast<uint8_t*>(VirtualAlloc(nullptr,4096,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE)),release);
 Page table(static_cast<uint8_t*>(VirtualAlloc(nullptr,4096,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE)),release);
 Page constants(static_cast<uint8_t*>(VirtualAlloc(nullptr,4096,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE)),release);
 if(!code||!table||!constants)throw std::runtime_error("Private page allocation failed");
 std::memset(code.get(),0xcc,4096);std::memset(table.get(),0xa5,4096);
 std::memcpy(code.get(),mapped(retail,0x00a0db60,90),90);
 std::memcpy(constants.get(),mapped(retail,0x01237f00,8),8);
 // The retained prefix balances its 8-byte local stack in this own epilogue.
 const uint8_t epilogue[]={0x83,0xc4,0x08,0xc3};std::memcpy(code.get()+90,epilogue,sizeof(epilogue));
 unsigned base=0,overwrite=0,constant=0;
 for(size_t i=0;i+4<=90;++i){uint32_t value;std::memcpy(&value,code.get()+i,4);uint32_t replacement=value;
  if(value==0x013ce558){replacement=reinterpret_cast<uint32_t>(table.get());++base;}
  if(value==0x013ce658){replacement=reinterpret_cast<uint32_t>(table.get()+256);++overwrite;}
  if(value==0x01237f00){replacement=reinterpret_cast<uint32_t>(constants.get());++constant;}
  if(value!=replacement)std::memcpy(code.get()+i,&replacement,4);
 }
 if(base!=1||overwrite!=1||constant!=1)throw std::runtime_error("Unexpected relocation sites");
 DWORD previous;if(!VirtualProtect(code.get(),4096,PAGE_EXECUTE_READ,&previous)||!VirtualProtect(constants.get(),4096,PAGE_READONLY,&previous)||!FlushInstructionCache(GetCurrentProcess(),code.get(),4096))throw std::runtime_error("Page protection failed");
 reinterpret_cast<void(__cdecl*)()>(code.get())();
 for(size_t i=512;i<4096;++i)if(table.get()[i]!=0xa5)throw std::runtime_error("Table write outside expected range");
 auto words=reinterpret_cast<const uint32_t*>(table.get());for(size_t i=0;i<128;++i)if(words[i]>255)throw std::runtime_error("Invalid table entry");
 if(words[64]!=255)throw std::runtime_error("Missing original table override");
 std::ofstream output(argv[2],std::ios::binary);output.write(reinterpret_cast<const char*>(table.get()),512);if(!output)throw std::runtime_error("Table output failed");
 std::puts("PASS: original x87 initializer executed, 128 bounded table entries");return 0;
}catch(const std::exception& e){std::fprintf(stderr,"%s\n",e.what());return 1;}}
