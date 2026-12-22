#include <windows.h>
#include <d3d9.h>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <stdexcept>
#include <vector>
static void check(HRESULT hr,const char* where){if(FAILED(hr)){char b[160];std::snprintf(b,sizeof(b),"%s HRESULT %08lx",where,static_cast<unsigned long>(hr));throw std::runtime_error(b);}}
template<class T> struct Com{T* value=nullptr;~Com(){if(value)value->Release();}T* operator->()const{return value;}T** out(){return &value;}};
struct Vertex{float x,y,z,rhw;DWORD ambient,direct;float uv[2],bump[2],light[3],shadow[2];};
struct Window{HWND value=CreateWindowExA(0,"STATIC","SlopPort bump oracle",WS_POPUP,0,0,8,8,nullptr,nullptr,GetModuleHandleA(nullptr),nullptr);~Window(){if(value)DestroyWindow(value);}};
int main(int argc,char** argv){try{
 if(argc!=3)throw std::runtime_error("Expected two bounded original shader files");
 Window window;if(!window.value)throw std::runtime_error("Hidden window unavailable");Com<IDirect3D9> api;api.value=Direct3DCreate9(D3D_SDK_VERSION);if(!api.value)throw std::runtime_error("D3D9 unavailable");
 D3DPRESENT_PARAMETERS pp{};pp.Windowed=TRUE;pp.SwapEffect=D3DSWAPEFFECT_DISCARD;pp.hDeviceWindow=window.value;pp.BackBufferWidth=8;pp.BackBufferHeight=8;pp.BackBufferFormat=D3DFMT_UNKNOWN;pp.PresentationInterval=D3DPRESENT_INTERVAL_IMMEDIATE;
 Com<IDirect3DDevice9> device;check(api->CreateDevice(D3DADAPTER_DEFAULT,D3DDEVTYPE_HAL,window.value,D3DCREATE_SOFTWARE_VERTEXPROCESSING|D3DCREATE_FPU_PRESERVE,&pp,device.out()),"Create HAL device");
 Com<IDirect3DPixelShader9> shaders[2];for(unsigned variant=0;variant<2;++variant){const unsigned size=variant?156:140;std::ifstream file(argv[variant+1],std::ios::binary);std::vector<DWORD> code(size/4);file.read(reinterpret_cast<char*>(code.data()),size);if(!file||file.peek()!=EOF||code.front()!=0xffff0101||code.back()!=0x0000ffff)throw std::runtime_error("Shader framing changed");check(device->CreatePixelShader(code.data(),shaders[variant].out()),"Create original shader");}
 Com<IDirect3DSurface9> target,readback;check(device->CreateRenderTarget(8,8,D3DFMT_A8R8G8B8,D3DMULTISAMPLE_NONE,0,FALSE,target.out(),nullptr),"Target");check(device->CreateOffscreenPlainSurface(8,8,D3DFMT_A8R8G8B8,D3DPOOL_SYSTEMMEM,readback.out(),nullptr),"Readback");check(device->SetRenderTarget(0,target.value),"Bind target");
 check(device->SetFVF(D3DFVF_XYZRHW|D3DFVF_DIFFUSE|D3DFVF_SPECULAR|D3DFVF_TEX4|D3DFVF_TEXCOORDSIZE3(2)),"FVF");
 for(auto s:std::vector<std::pair<D3DRENDERSTATETYPE,DWORD>>{{D3DRS_ZENABLE,D3DZB_FALSE},{D3DRS_ZWRITEENABLE,FALSE},{D3DRS_CULLMODE,D3DCULL_NONE},{D3DRS_LIGHTING,FALSE},{D3DRS_FOGENABLE,FALSE},{D3DRS_ALPHATESTENABLE,FALSE},{D3DRS_ALPHABLENDENABLE,FALSE},{D3DRS_SRGBWRITEENABLE,FALSE},{D3DRS_DITHERENABLE,FALSE},{D3DRS_COLORWRITEENABLE,15}})check(device->SetRenderState(s.first,s.second),"State");
 Com<IDirect3DTexture9> textures[3];const unsigned stages[]={0,1,3};for(unsigned i=0;i<3;++i){check(device->CreateTexture(1,1,1,0,D3DFMT_A8R8G8B8,D3DPOOL_MANAGED,textures[i].out(),nullptr),"Texture");check(device->SetTexture(stages[i],textures[i].value),"Bind texture");for(auto s:{D3DSAMP_MINFILTER,D3DSAMP_MAGFILTER})check(device->SetSamplerState(stages[i],s,D3DTEXF_POINT),"Filter");check(device->SetSamplerState(stages[i],D3DSAMP_MIPFILTER,D3DTEXF_NONE),"Mip");}
 auto pixel=[&](unsigned texture,unsigned r,unsigned g,unsigned b){D3DLOCKED_RECT lock{};check(textures[texture]->LockRect(0,&lock,nullptr,0),"Write lock");*static_cast<DWORD*>(lock.pBits)=D3DCOLOR_ARGB(255,r,g,b);check(textures[texture]->UnlockRect(0),"Write unlock");};pixel(0,120,150,180);
 const unsigned normals[][3]={{128,128,255},{255,128,128},{128,255,128},{0,128,128},{128,0,128},{128,128,0},{255,255,255},{128,128,128}};
 const float lights[][3]={{.5f,.5f,1},{1,.5f,.5f},{.5f,1,.5f},{0,.5f,.5f},{.5f,0,.5f},{.5f,.5f,0},{1,1,1},{.5f,.5f,.5f}};
 const unsigned shadows[][3]={{0,0,0},{64,128,192},{128,128,128},{255,255,255}};
 std::puts("variant\tnormal\tlight\tshadow\tdraw_alpha\tr\tg\tb\ta");
 for(unsigned variant=0;variant<2;++variant)for(unsigned n=0;n<8;++n)for(unsigned l=0;l<8;++l)for(unsigned s=0;s<4;++s)for(unsigned alpha:{255u,128u}){
  pixel(1,normals[n][0],normals[n][1],normals[n][2]);pixel(2,shadows[s][0],shadows[s][1],shadows[s][2]);check(device->SetPixelShader(shaders[variant].value),"Shader");const float factor[]={.5f,.75f,.25f,float(alpha)/255};check(device->SetPixelShaderConstantF(0,factor,1),"Factor");
  Vertex quad[4];for(unsigned i=0;i<4;++i){quad[i]={i&1?7.5f:-.5f,i&2?7.5f:-.5f,0,1,D3DCOLOR_ARGB(255,20,30,40),D3DCOLOR_ARGB(255,80,100,120),{.5f,.5f},{.5f,.5f},{lights[l][0],lights[l][1],lights[l][2]},{.5f,.5f}};}
  check(device->Clear(0,nullptr,D3DCLEAR_TARGET,0xff0000ff,1,0),"Clear");check(device->BeginScene(),"Begin");check(device->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP,2,quad,sizeof(Vertex)),"Draw");check(device->EndScene(),"End");check(device->GetRenderTargetData(target.value,readback.value),"Read");D3DLOCKED_RECT lock{};check(readback->LockRect(&lock,nullptr,D3DLOCK_READONLY),"Read lock");DWORD value=*reinterpret_cast<const DWORD*>(static_cast<const uint8_t*>(lock.pBits)+4*lock.Pitch+16);check(readback->UnlockRect(),"Read unlock");std::printf("%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\n",variant,n,l,s,alpha,(value>>16)&255,(value>>8)&255,value&255,value>>24);
 }
 return 0;
}catch(const std::exception& e){std::fprintf(stderr,"Bump shader oracle: %s\n",e.what());return 1;}}
