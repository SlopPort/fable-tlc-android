// Original D3DX25 image loader and bounded original colour lookup; no full game execution.
#include "windows-oracle-support.hpp"
#include <d3d9.h>
static void check(HRESULT h,const char* where){if(FAILED(h))throw std::runtime_error(where);}
template<class T>struct Com{T* p=nullptr;~Com(){if(p)p->Release();}T* operator->()const{return p;}T** out(){return &p;}};
struct Window{HWND p=CreateWindowExA(0,"STATIC","SlopPort lighting lookup",WS_POPUP,0,0,8,8,nullptr,nullptr,GetModuleHandleA(nullptr),nullptr);~Window(){if(p)DestroyWindow(p);}};
int main(int argc,char** argv){try{
 if(argc!=5)throw std::runtime_error("Expected EXE, TGA, BGRA output, float output");auto retail=loadRetail(argv[1]);
 Window window;Com<IDirect3D9> api;api.p=Direct3DCreate9(D3D_SDK_VERSION);if(!window.p||!api.p)throw std::runtime_error("D3D setup failed");
 D3DPRESENT_PARAMETERS pp{};pp.Windowed=TRUE;pp.SwapEffect=D3DSWAPEFFECT_DISCARD;pp.hDeviceWindow=window.p;pp.BackBufferFormat=D3DFMT_UNKNOWN;
 Com<IDirect3DDevice9> device;check(api->CreateDevice(D3DADAPTER_DEFAULT,D3DDEVTYPE_HAL,window.p,D3DCREATE_SOFTWARE_VERTEXPROCESSING|D3DCREATE_FPU_PRESERVE,&pp,device.out()),"Create HAL failed");
 Com<IDirect3DSurface9> surface;check(device->CreateOffscreenPlainSurface(190,21,D3DFMT_A8R8G8B8,D3DPOOL_SYSTEMMEM,surface.out(),nullptr),"Create lookup surface failed");
 HMODULE dll=LoadLibraryA("d3dx9_25.dll");if(!dll)throw std::runtime_error("Original D3DX25 unavailable");using Load=HRESULT(WINAPI*)(IDirect3DSurface9*,const PALETTEENTRY*,const RECT*,LPCWSTR,const RECT*,DWORD,D3DCOLOR,void*);auto load=reinterpret_cast<Load>(GetProcAddress(dll,"D3DXLoadSurfaceFromFileW"));if(!load)throw std::runtime_error("Original surface loader unavailable");
 wchar_t path[32768];if(!MultiByteToWideChar(CP_ACP,0,argv[2],-1,path,32768))throw std::runtime_error("Lookup path conversion failed");check(load(surface.p,nullptr,nullptr,path,nullptr,1,0,nullptr),"Original D3DX image load failed");
 std::vector<uint8_t> pixels(190*21*4);D3DLOCKED_RECT locked{};check(surface->LockRect(&locked,nullptr,D3DLOCK_READONLY),"Lock failed");for(size_t row=0;row<21;++row)std::memcpy(pixels.data()+row*190*4,static_cast<const uint8_t*>(locked.pBits)+row*locked.Pitch,190*4);check(surface->UnlockRect(),"Unlock failed");
 auto release=[](uint8_t* p){if(p)VirtualFree(p,0,MEM_RELEASE);};using Page=std::unique_ptr<uint8_t,decltype(release)>;
 Page code(static_cast<uint8_t*>(VirtualAlloc(nullptr,4096,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE)),release),constants(static_cast<uint8_t*>(VirtualAlloc(nullptr,4096,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE)),release);
 if(!code||!constants)throw std::runtime_error("Private allocation failed");std::memcpy(code.get(),mapped(retail,0x008860d0,134),134);std::memcpy(constants.get(),mapped(retail,0x012316f0,8),8);std::memcpy(constants.get()+8,mapped(retail,0x01278088,8),8);
 unsigned bias=0,scale=0;for(size_t i=0;i+4<=134;++i){uint32_t value;std::memcpy(&value,code.get()+i,4);uint32_t replacement=value;if(value==0x012316f0){replacement=reinterpret_cast<uint32_t>(constants.get());++bias;}if(value==0x01278088){replacement=reinterpret_cast<uint32_t>(constants.get()+8);++scale;}if(value!=replacement)std::memcpy(code.get()+i,&replacement,4);}
 if(bias!=4||scale!=4)throw std::runtime_error("Unexpected colour lookup relocations");DWORD previous;if(!VirtualProtect(code.get(),4096,PAGE_EXECUTE_READ,&previous)||!VirtualProtect(constants.get(),4096,PAGE_READONLY,&previous)||!FlushInstructionCache(GetCurrentProcess(),code.get(),4096))throw std::runtime_error("Page protection failed");
 uint32_t object[]={190,21,190*4,reinterpret_cast<uint32_t>(pixels.data())};using Lookup=void(__thiscall*)(void*,float*,int,int);
 std::ofstream floatOutput(argv[4],std::ios::binary);for(int x=0;x<190;++x){float values[6]={1234,0,0,0,0,5678};reinterpret_cast<Lookup>(code.get())(object,values+1,x,4);if(values[0]!=1234||values[5]!=5678)throw std::runtime_error("Lookup write outside result");floatOutput.write(reinterpret_cast<const char*>(values+1),16);}if(!floatOutput)throw std::runtime_error("Float output failed");
 std::ofstream output(argv[3],std::ios::binary);output.write(reinterpret_cast<const char*>(pixels.data()),pixels.size());if(!output)throw std::runtime_error("Pixel output failed");std::puts("PASS: original D3DX25 image orientation and 190 original lookup samples");return 0;
}catch(const std::exception& e){std::fprintf(stderr,"Lighting lookup oracle: %s\n",e.what());return 1;}}
