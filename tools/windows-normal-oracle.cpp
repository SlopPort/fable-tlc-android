// Test-only retail ConvertFrom, type12 packed normal or type11 signed short4.
// Original bytes are read from the user's verified EXE, never embedded or shipped.
#include "windows-oracle-support.hpp"
int main(int argc,char** argv){try{
 static_assert(sizeof(void*)==4,"x86 oracle required");
 bool short4=argc==5&&std::strcmp(argv[4],"short4")==0;
 if(argc!=4&&!short4)throw std::runtime_error("Expected EXE, packed input and float output paths");
 auto retail=loadRetail(argv[1]);std::ifstream input(argv[2],std::ios::binary|std::ios::ate);auto length=input.tellg();
 if(!input||length<0||length>100000*8||length%(short4?8:4))throw std::runtime_error("Packed normal input bounds");
 std::vector<uint32_t> words(size_t(length)/4);input.seekg(0);input.read(reinterpret_cast<char*>(words.data()),length);if(!input)throw std::runtime_error("Packed input read failed");
 auto release=[](uint8_t* p){if(p)VirtualFree(p,0,MEM_RELEASE);};
 std::unique_ptr<uint8_t,decltype(release)> code(static_cast<uint8_t*>(VirtualAlloc(nullptr,4096,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE)),release);
 std::unique_ptr<uint8_t,decltype(release)> constants(static_cast<uint8_t*>(VirtualAlloc(nullptr,4096,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE)),release);
 if(!code||!constants)throw std::runtime_error("Cannot allocate private normal oracle mappings");
 std::memset(code.get(),0xcc,4096);std::memcpy(code.get(),mapped(retail,0x00ac44d0,0x440),0x440);std::memcpy(constants.get(),mapped(retail,0x0129ef80,16),16);
 // Relocate only the verified jump table and two float constants. Relative
 // branches stay unchanged; all invocations are fixed to data type 12 or 11.
 unsigned tableReferences=0,xyReferences=0,zReferences=0,shortReferences=0;
 for(size_t offset=0;offset+4<=0x3fc;++offset){uint32_t value;std::memcpy(&value,code.get()+offset,4);uint32_t replacement=value;
  if(value==0x00ac48cc){replacement=reinterpret_cast<uint32_t>(code.get()+0x3fc);++tableReferences;}
  if(value==0x0129ef84){replacement=reinterpret_cast<uint32_t>(constants.get()+4);++xyReferences;}
  if(value==0x0129ef80){replacement=reinterpret_cast<uint32_t>(constants.get());++zReferences;}
  if(value==0x0129ef88){replacement=reinterpret_cast<uint32_t>(constants.get()+8);++shortReferences;}
  if(replacement!=value)std::memcpy(code.get()+offset,&replacement,4);
 }
 if(tableReferences!=1||xyReferences!=4||zReferences!=2||shortReferences!=10)throw std::runtime_error("Unexpected original normal relocation sites");
 for(size_t i=0;i<14;++i){uint32_t target;std::memcpy(&target,code.get()+0x3fc+i*4,4);if(target<0x00ac44d0||target>=0x00ac48cc)throw std::runtime_error("Original jump target outside bounded converter");target=reinterpret_cast<uint32_t>(code.get()+(target-0x00ac44d0));std::memcpy(code.get()+0x3fc+i*4,&target,4);}
 DWORD previous;if(!VirtualProtect(code.get(),4096,PAGE_EXECUTE_READ,&previous)||!FlushInstructionCache(GetCurrentProcess(),code.get(),4096)||!VirtualProtect(constants.get(),4096,PAGE_READONLY,&previous))throw std::runtime_error("Cannot protect oracle mappings");
 using Convert=void(__stdcall*)(const uint32_t*,uint32_t,float*,const void*);auto convert=reinterpret_cast<Convert>(code.get());
 std::ofstream output(argv[3],std::ios::binary);if(!output)throw std::runtime_error("Cannot open normal output");
 for(size_t i=0;i<words.size();i+=short4?2:1){uint32_t record[2]={words[i],short4?words[i+1]:0},original[2];std::memcpy(original,record,sizeof(record));float values[6]={1234,0,0,0,0,5678};convert(record,short4?11:12,values+1,nullptr);if(std::memcmp(record,original,sizeof(record))||values[0]!=1234||values[5]!=5678||(!short4&&values[4]!=1))throw std::runtime_error("Unexpected original conversion side effect");output.write(reinterpret_cast<const char*>(values+1),(short4?4:3)*sizeof(float));}
 if(!output)throw std::runtime_error("Normal output failed");std::printf("PASS: %zu original Windows %s conversions\n",words.size()/(short4?2:1),short4?"short4":"packed normal");return 0;
}catch(const std::exception& error){std::fprintf(stderr,"Normal oracle failed: %s\n",error.what());return 1;}}
