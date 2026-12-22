// Test-only bounded execution of retail UpdateLocalisedSphereMapping.
#include "windows-oracle-support.hpp"
static float captured[8];static unsigned calls=0;
static HRESULT __stdcall capture(void*,unsigned start,const float* values,unsigned count){
 if(start!=9||count!=2)return E_INVALIDARG;
 std::memcpy(captured,values,sizeof(captured));++calls;return S_OK;
}
int main(int argc,char** argv){try{
 static_assert(sizeof(void*)==4,"x86 oracle required");
 if(argc!=5)throw std::runtime_error("Expected EXE, verified table, matrix corpus, output");
 auto retail=loadRetail(argv[1]);uint32_t tableWords[128];std::ifstream tableInput(argv[2],std::ios::binary);tableInput.read(reinterpret_cast<char*>(tableWords),512);if(!tableInput||tableInput.peek()!=EOF||tableWords[64]!=255)throw std::runtime_error("Table input invalid");
 std::ifstream input(argv[3],std::ios::binary|std::ios::ate);auto bytes=input.tellg();if(!input||bytes<=0||bytes%128||bytes>128*1024)throw std::runtime_error("Matrix corpus bounds");std::vector<float> matrices(size_t(bytes)/4);input.seekg(0);input.read(reinterpret_cast<char*>(matrices.data()),bytes);if(!input)throw std::runtime_error("Corpus read failed");
 auto release=[](uint8_t* p){if(p)VirtualFree(p,0,MEM_RELEASE);};using Page=std::unique_ptr<uint8_t,decltype(release)>;
 Page code(static_cast<uint8_t*>(VirtualAlloc(nullptr,4096,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE)),release);
 Page data(static_cast<uint8_t*>(VirtualAlloc(nullptr,4096,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE)),release);
 if(!code||!data)throw std::runtime_error("Private page allocation failed");
 std::memcpy(code.get(),mapped(retail,0x00988e80,917),917);std::memcpy(code.get()+1024,mapped(retail,0x009881f0,160),160);std::memcpy(code.get()+1280,mapped(retail,0x00988350,154),154);std::memcpy(data.get(),tableWords,512);std::memcpy(data.get()+512,mapped(retail,0x0122ded4,4),4);std::memcpy(data.get()+516,mapped(retail,0x0122f59c,4),4);
 unsigned refs[4]={0,0,0,0};
 for(size_t i=0;i+4<=917;++i){uint32_t value;std::memcpy(&value,code.get()+i,4);uint32_t replacement=value;
  const uint32_t addresses[]={0x013ce558,0x0122ded4,0x0122f59c,0x013d2880};const size_t offsets[]={0,512,516,520};
  for(unsigned j=0;j<4;++j)if(value==addresses[j]){replacement=reinterpret_cast<uint32_t>(data.get()+offsets[j]);++refs[j];}
  if(value!=replacement)std::memcpy(code.get()+i,&replacement,4);
 }
 if(refs[0]!=2||refs[1]!=2||refs[2]!=8||refs[3]!=1)throw std::runtime_error("Sphere relocation sites differ");
 DWORD previous;if(!VirtualProtect(code.get(),4096,PAGE_EXECUTE_READ,&previous)||!FlushInstructionCache(GetCurrentProcess(),code.get(),4096))throw std::runtime_error("Code protection failed");
 std::ofstream output(argv[4],std::ios::binary);if(!output)throw std::runtime_error("Cannot open result");
 uint32_t vtable[95]={};vtable[94]=reinterpret_cast<uint32_t>(&capture);uint32_t device=reinterpret_cast<uint32_t>(vtable);
 uint32_t layout[64]={};layout[0x9c/4]=9;layout[0xa0/4]=2;
 for(unsigned mode=0;mode<2;++mode){data.get()[520]=uint8_t(mode);if(!VirtualProtect(data.get(),4096,PAGE_READONLY,&previous))throw std::runtime_error("Data protection failed");
  for(size_t offset=0;offset<matrices.size();offset+=32){alignas(16) uint8_t manager[1024]={};auto put=[&](size_t where,uint32_t value){std::memcpy(manager+where,&value,4);};
   put(4,reinterpret_cast<uint32_t>(layout));put(0x1d4,reinterpret_cast<uint32_t>(&device));put(0x3d8,0xffffffff);
   for(unsigned matrix=0;matrix<2;++matrix){const float* matrixValues=matrices.data()+offset+matrix*16;float source[12];for(unsigned row=0;row<3;++row){for(unsigned column=0;column<3;++column)source[column*3+row]=matrixValues[row*4+column];source[9+row]=matrixValues[row*4+3];}using Set=void(__thiscall*)(void*,const float*);reinterpret_cast<Set>(code.get()+(matrix?1280:1024))(manager,source);if(std::memcmp(manager+(matrix?0x230:0x1f0),matrixValues,64))throw std::runtime_error("Original matrix setter disagrees with corpus layout");}
   calls=0;reinterpret_cast<void(__fastcall*)(void*)>(code.get())(manager);
   uint32_t flags;std::memcpy(&flags,manager+0x3d8,4);if(calls!=1||flags!=0xffff7fff)throw std::runtime_error("Unexpected capture or dirty flags");
   output.write(reinterpret_cast<const char*>(captured),sizeof(captured));
  }
  if(!VirtualProtect(data.get(),4096,PAGE_READWRITE,&previous))throw std::runtime_error("Data release failed");
 }
 if(!output)throw std::runtime_error("Result write failed");std::printf("PASS: %zu matrices through original world/view setters and sphere mapping, scalar and SSE paths\n",matrices.size()/32);return 0;
}catch(const std::exception& e){std::fprintf(stderr,"%s\n",e.what());return 1;}}
