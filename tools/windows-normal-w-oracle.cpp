// Original static environment vertex shader with own inputs and UV readout shader.
#include <windows.h>
#include <d3d9.h>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <vector>
#include <stdexcept>
#include <cstring>
static void check(HRESULT h,const char* where){if(FAILED(h)){char b[160];std::snprintf(b,sizeof(b),"%s: %08lx",where,static_cast<unsigned long>(h));throw std::runtime_error(b);}}
template<class T>struct Com{T* p=nullptr;~Com(){if(p)p->Release();}T* operator->()const{return p;}T** out(){return &p;}};
struct Buffer: IUnknown{virtual void* STDMETHODCALLTYPE GetBufferPointer()=0;virtual DWORD STDMETHODCALLTYPE GetBufferSize()=0;};
struct Window{HWND p=CreateWindowExA(0,"STATIC","SlopPort normal W",WS_POPUP,0,0,8,8,nullptr,nullptr,GetModuleHandleA(nullptr),nullptr);~Window(){if(p)DestroyWindow(p);}};
struct Vertex{float position[3],normal[4],uv[2];};
int main(int argc,char** argv){try{
 if(argc!=2)throw std::runtime_error("Expected verified original vertex shader");std::ifstream file(argv[1],std::ios::binary);std::vector<DWORD> code(98);file.read(reinterpret_cast<char*>(code.data()),392);if(file.gcount()!=392||file.peek()!=EOF||code.front()!=0xfffe0101||code.back()!=0xffff)throw std::runtime_error("Unexpected vertex shader framing");
 Window window;if(!window.p)throw std::runtime_error("Cannot create hidden window");Com<IDirect3D9> api;api.p=Direct3DCreate9(D3D_SDK_VERSION);if(!api.p)throw std::runtime_error("D3D9 unavailable");
 D3DPRESENT_PARAMETERS pp{};pp.Windowed=TRUE;pp.SwapEffect=D3DSWAPEFFECT_DISCARD;pp.hDeviceWindow=window.p;pp.BackBufferWidth=8;pp.BackBufferHeight=8;pp.BackBufferFormat=D3DFMT_UNKNOWN;
 Com<IDirect3DDevice9> device;check(api->CreateDevice(D3DADAPTER_DEFAULT,D3DDEVTYPE_HAL,window.p,D3DCREATE_HARDWARE_VERTEXPROCESSING|D3DCREATE_FPU_PRESERVE,&pp,device.out()),"Create HAL");
 Com<IDirect3DVertexShader9> vertex;check(device->CreateVertexShader(code.data(),vertex.out()),"Create original VS");
 HMODULE dll=LoadLibraryA("d3dx9_43.dll");if(!dll)throw std::runtime_error("System D3DX unavailable");using Assemble=HRESULT(WINAPI*)(LPCSTR,UINT,const void*,void*,DWORD,Buffer**,Buffer**);auto assemble=reinterpret_cast<Assemble>(GetProcAddress(dll,"D3DXAssembleShader"));if(!assemble)throw std::runtime_error("Assembler unavailable");
 const char* own="ps_2_0\ndcl t1.xy\ndef c0, 0, 0, 0, 1\nmov r0, c0\nmov r0.xy, t1\nmov oC0, r0\n";Com<Buffer> assembled,errors;check(assemble(own,UINT(std::strlen(own)),nullptr,nullptr,0,assembled.out(),errors.out()),"Assemble own UV readout");
 Com<IDirect3DPixelShader9> pixel;check(device->CreatePixelShader(static_cast<const DWORD*>(assembled->GetBufferPointer()),pixel.out()),"Create own PS");
 Com<IDirect3DSurface9> target,read;check(device->CreateRenderTarget(8,8,D3DFMT_A8R8G8B8,D3DMULTISAMPLE_NONE,0,FALSE,target.out(),nullptr),"Create target");check(device->CreateOffscreenPlainSurface(8,8,D3DFMT_A8R8G8B8,D3DPOOL_SYSTEMMEM,read.out(),nullptr),"Create readback");check(device->SetRenderTarget(0,target.p),"Set target");
 check(device->SetVertexShader(vertex.p),"Set VS");check(device->SetPixelShader(pixel.p),"Set PS");
 check(device->SetRenderState(D3DRS_ZENABLE,FALSE),"Z disable");check(device->SetRenderState(D3DRS_CULLMODE,D3DCULL_NONE),"Cull disable");check(device->SetRenderState(D3DRS_ALPHABLENDENABLE,FALSE),"Blend disable");check(device->SetRenderState(D3DRS_FOGENABLE,FALSE),"Fog disable");check(device->SetRenderState(D3DRS_DITHERENABLE,FALSE),"Dither disable");
 float constants[36][4]={};constants[0][1]=1;for(unsigned i=0;i<4;++i)constants[5+i][i]=1;
 const float normals[][3]={{0,0,0},{1,0,0},{-1,0,0},{0,1,0},{0,-1,0},{0,0,1},{0,0,-1}};
 std::puts("declaration\tnormal\toffset\tr\tg\tb\ta");
 for(unsigned mode=0;mode<3;++mode){D3DVERTEXELEMENT9 elements[]={{0,0,D3DDECLTYPE_FLOAT3,D3DDECLMETHOD_DEFAULT,D3DDECLUSAGE_TEXCOORD,0},{0,12,BYTE(mode?D3DDECLTYPE_FLOAT4:D3DDECLTYPE_FLOAT3),D3DDECLMETHOD_DEFAULT,D3DDECLUSAGE_TEXCOORD,1},{0,28,D3DDECLTYPE_FLOAT2,D3DDECLMETHOD_DEFAULT,D3DDECLUSAGE_TEXCOORD,2},D3DDECL_END()};Com<IDirect3DVertexDeclaration9> declaration;check(device->CreateVertexDeclaration(elements,declaration.out()),"Create declaration");check(device->SetVertexDeclaration(declaration.p),"Set declaration");
  for(unsigned n=0;n<7;++n)for(unsigned o=0;o<3;++o){float offset=0.125f+0.375f*o;constants[9][0]=0.25f;constants[9][3]=offset;constants[10][1]=-0.25f;constants[10][3]=offset;check(device->SetVertexShaderConstantF(0,&constants[0][0],36),"Set constants");
   Vertex vertices[3]={{{-1,-1,0.5f},{0,0,0,0},{0,0}},{{-1,3,0.5f},{0,0,0,0},{0,0}},{{3,-1,0.5f},{0,0,0,0},{0,0}}};for(auto& v:vertices){for(unsigned j=0;j<3;++j)v.normal[j]=normals[n][j];v.normal[3]=mode==2?1.f:0.f;}
   check(device->Clear(0,nullptr,D3DCLEAR_TARGET,0xff0000ff,1,0),"Clear");check(device->BeginScene(),"Begin");check(device->DrawPrimitiveUP(D3DPT_TRIANGLELIST,1,vertices,sizeof(Vertex)),"Draw");check(device->EndScene(),"End");check(device->GetRenderTargetData(target.p,read.p),"Read target");D3DLOCKED_RECT locked{};check(read->LockRect(&locked,nullptr,D3DLOCK_READONLY),"Lock");DWORD value=*reinterpret_cast<const DWORD*>(static_cast<const uint8_t*>(locked.pBits)+4*locked.Pitch+4*4);check(read->UnlockRect(),"Unlock");std::printf("%u\t%u\t%u\t%u\t%u\t%u\t%u\n",mode,n,o,(value>>16)&255,(value>>8)&255,value&255,value>>24);
  }
 }
 return 0;
}catch(const std::exception& e){std::fprintf(stderr,"Normal W oracle: %s\n",e.what());return 1;}}
