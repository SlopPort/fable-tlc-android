#include <windows.h>
#include <d3d9.h>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <stdexcept>
#include <vector>

static void check(HRESULT hr,const char* where){if(FAILED(hr)){char text[160];std::snprintf(text,sizeof(text),"%s HRESULT %08lx",where,static_cast<unsigned long>(hr));throw std::runtime_error(text);}}
template<class T> struct Com{T* value=nullptr;~Com(){if(value)value->Release();}T* operator->()const{return value;}T** out(){return &value;}};
struct Window{HWND value=CreateWindowExA(0,"STATIC","SlopPort shader oracle",WS_POPUP,0,0,8,8,nullptr,nullptr,GetModuleHandleA(nullptr),nullptr);~Window(){if(value)DestroyWindow(value);}};
struct Vertex{float x,y,z,rhw;DWORD color;float u,v,u1,v1;};

int main(int argc,char** argv){try{
 if(argc!=2&&argc!=3)throw std::runtime_error("Expected one bounded original shader file");
 std::ifstream file(argv[1],std::ios::binary);if(!file)throw std::runtime_error("Cannot open shader code");
 std::vector<DWORD> code(26);file.read(reinterpret_cast<char*>(code.data()),104);if(file.gcount()!=104||file.peek()!=EOF||code.front()!=0xffff0101||code.back()!=0x0000ffff)throw std::runtime_error("Unexpected selected shader framing");
 Window window;if(!window.value)throw std::runtime_error("Cannot create hidden test window");
 Com<IDirect3D9> api;api.value=Direct3DCreate9(D3D_SDK_VERSION);if(!api.value)throw std::runtime_error("Direct3D9 unavailable");
 D3DPRESENT_PARAMETERS pp{};pp.Windowed=TRUE;pp.SwapEffect=D3DSWAPEFFECT_DISCARD;pp.hDeviceWindow=window.value;pp.BackBufferWidth=8;pp.BackBufferHeight=8;pp.BackBufferFormat=D3DFMT_UNKNOWN;pp.PresentationInterval=D3DPRESENT_INTERVAL_IMMEDIATE;
 Com<IDirect3DDevice9> device;check(api->CreateDevice(D3DADAPTER_DEFAULT,D3DDEVTYPE_HAL,window.value,D3DCREATE_SOFTWARE_VERTEXPROCESSING|D3DCREATE_FPU_PRESERVE,&pp,device.out()),"Create HAL device");
 D3DCAPS9 caps{};check(device->GetDeviceCaps(&caps),"Get caps");
 Com<IDirect3DPixelShader9> shader;check(device->CreatePixelShader(code.data(),shader.out()),"Create original shader");
 Com<IDirect3DSurface9> target,readback;check(device->CreateRenderTarget(8,8,D3DFMT_A8R8G8B8,D3DMULTISAMPLE_NONE,0,FALSE,target.out(),nullptr),"Create target");check(device->CreateOffscreenPlainSurface(8,8,D3DFMT_A8R8G8B8,D3DPOOL_SYSTEMMEM,readback.out(),nullptr),"Create readback");check(device->SetRenderTarget(0,target.value),"Set target");
 Com<IDirect3DTexture9> texture;check(device->CreateTexture(1,1,1,0,D3DFMT_A8R8G8B8,D3DPOOL_MANAGED,texture.out(),nullptr),"Create texture");
 check(device->SetPixelShader(shader.value),"Set shader");check(device->SetFVF(D3DFVF_XYZRHW|D3DFVF_DIFFUSE|D3DFVF_TEX2),"Set FVF");
 for(auto setting:std::vector<std::pair<D3DRENDERSTATETYPE,DWORD>>{{D3DRS_ZENABLE,D3DZB_FALSE},{D3DRS_ZWRITEENABLE,FALSE},{D3DRS_CULLMODE,D3DCULL_NONE},{D3DRS_LIGHTING,FALSE},{D3DRS_FOGENABLE,FALSE},{D3DRS_ALPHATESTENABLE,TRUE},{D3DRS_ALPHAFUNC,D3DCMP_GREATER},{D3DRS_SEPARATEALPHABLENDENABLE,FALSE},{D3DRS_SRCBLEND,D3DBLEND_SRCALPHA},{D3DRS_DESTBLEND,D3DBLEND_INVSRCALPHA},{D3DRS_SRGBWRITEENABLE,FALSE},{D3DRS_DITHERENABLE,FALSE},{D3DRS_COLORWRITEENABLE,15}})check(device->SetRenderState(setting.first,setting.second),"Set state");
 check(device->SetSamplerState(0,D3DSAMP_MINFILTER,D3DTEXF_POINT),"Min filter");check(device->SetSamplerState(0,D3DSAMP_MAGFILTER,D3DTEXF_POINT),"Mag filter");check(device->SetSamplerState(0,D3DSAMP_MIPFILTER,D3DTEXF_NONE),"Mip filter");
 const DWORD whiteHalfRGB=D3DCOLOR_ARGB(255,128,128,128);const Vertex vertices[]={{-0.5f,-0.5f,0,1,whiteHalfRGB,0.5f,0.5f,0.5f,0.5f},{7.5f,-0.5f,0,1,whiteHalfRGB,0.5f,0.5f,0.5f,0.5f},{-0.5f,7.5f,0,1,whiteHalfRGB,0.5f,0.5f,0.5f,0.5f},{7.5f,7.5f,0,1,whiteHalfRGB,0.5f,0.5f,0.5f,0.5f}};
 Com<IDirect3DTexture9> reflection;check(device->CreateTexture(1,1,1,0,D3DFMT_A8R8G8B8,D3DPOOL_MANAGED,reflection.out(),nullptr),"Create reflection");D3DLOCKED_RECT lock{};check(reflection->LockRect(0,&lock,nullptr,0),"Lock reflection");*static_cast<DWORD*>(lock.pBits)=D3DCOLOR_ARGB(255,100,160,220);check(reflection->UnlockRect(0),"Unlock reflection");check(device->SetTexture(1,reflection.value),"Bind reflection");
 check(device->SetSamplerState(1,D3DSAMP_MINFILTER,D3DTEXF_POINT),"Reflection min");check(device->SetSamplerState(1,D3DSAMP_MAGFILTER,D3DTEXF_POINT),"Reflection mag");check(device->SetSamplerState(1,D3DSAMP_MIPFILTER,D3DTEXF_NONE),"Reflection mip");
 const float factors[][4]={{0,0,0,0},{0.25f,0.25f,0.25f,0},{0.5f,0.5f,0.5f,0},{1,1,1,0},{0.2f,0.6f,0.9f,0},{float(17.5/255),float(101.5/255),float(233.5/255),0},{2,1.5f,0.5f,0},{-0.5f,0.25f,-0.25f,0}};
 if(argc==3){
  Com<IDirect3DTexture9> patterns[2];
  for(unsigned unit=0;unit<2;++unit){
   check(device->CreateTexture(4,4,1,0,D3DFMT_A8R8G8B8,D3DPOOL_MANAGED,patterns[unit].out(),nullptr),"Pattern texture");
   check(patterns[unit]->LockRect(0,&lock,nullptr,0),"Pattern lock");
   for(unsigned y=0;y<4;++y)for(unsigned x=0;x<4;++x){unsigned r=unit?12+13*x+9*y:20+31*x+7*y,g=unit?18+5*x+23*y:15+11*x+29*y,b=unit?22+19*x+3*y:10+17*x+13*y;reinterpret_cast<DWORD*>(static_cast<unsigned char*>(lock.pBits)+y*lock.Pitch)[x]=D3DCOLOR_ARGB(255,r,g,b);}
   check(patterns[unit]->UnlockRect(0),"Pattern unlock");check(device->SetTexture(unit,patterns[unit].value),"Pattern bind");
  }
  const float coordinates[][2]={{.125f,.125f},{.875f,.125f},{.125f,.875f},{.875f,.875f},{.25f,.5f},{.5f,.25f},{-.25f,.375f},{1.25f,.625f},{.375f,-.25f},{.625f,1.25f},{-.125f,1.125f},{1.125f,-.125f}};
  const float output[]={.5f,.5f,.5f,1},input[]={.25f,.5f,.75f,0};check(device->SetPixelShaderConstantF(0,output,1),"Pattern output");check(device->SetPixelShaderConstantF(1,input,1),"Pattern input");check(device->SetRenderState(D3DRS_ALPHATESTENABLE,FALSE),"Pattern no cutout");check(device->SetRenderState(D3DRS_ALPHABLENDENABLE,FALSE),"Pattern no blend");
  std::puts("filter\twrap\tcoordinate\tr\tg\tb\ta");
  for(unsigned filter=0;filter<2;++filter)for(unsigned wrap=0;wrap<2;++wrap)for(unsigned i=0;i<12;++i){
   for(unsigned unit=0;unit<2;++unit){check(device->SetSamplerState(unit,D3DSAMP_MINFILTER,filter?D3DTEXF_LINEAR:D3DTEXF_POINT),"Pattern min");check(device->SetSamplerState(unit,D3DSAMP_MAGFILTER,filter?D3DTEXF_LINEAR:D3DTEXF_POINT),"Pattern mag");check(device->SetSamplerState(unit,D3DSAMP_ADDRESSU,wrap?D3DTADDRESS_WRAP:D3DTADDRESS_CLAMP),"Pattern U");check(device->SetSamplerState(unit,D3DSAMP_ADDRESSV,wrap?D3DTADDRESS_WRAP:D3DTADDRESS_CLAMP),"Pattern V");}
   Vertex quad[4];for(unsigned j=0;j<4;++j){quad[j]=vertices[j];quad[j].u=coordinates[i][1];quad[j].v=coordinates[i][0];quad[j].u1=coordinates[i][0];quad[j].v1=coordinates[i][1];}
   check(device->Clear(0,nullptr,D3DCLEAR_TARGET,D3DCOLOR_ARGB(255,0,0,255),1,0),"Pattern clear");check(device->BeginScene(),"Pattern begin");check(device->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP,2,quad,sizeof(Vertex)),"Pattern draw");check(device->EndScene(),"Pattern end");check(device->GetRenderTargetData(target.value,readback.value),"Pattern read");check(readback->LockRect(&lock,nullptr,D3DLOCK_READONLY),"Pattern read lock");DWORD value=*reinterpret_cast<const DWORD*>(static_cast<const unsigned char*>(lock.pBits)+4*lock.Pitch+4*4);check(readback->UnlockRect(),"Pattern read unlock");
   std::printf("%u\t%u\t%u\t%u\t%u\t%u\t%u\n",filter,wrap,i,(value>>16)&255,(value>>8)&255,value&255,value>>24);
  }
  return 0;
 }
 std::puts("factor\tdraw_alpha\ttexture_alpha\talpha_ref\tr\tg\tb\ta");
 for(unsigned f=0;f<8;++f)for(unsigned alpha:{255u,128u,64u,1u})for(unsigned sample:{0u,128u,238u,239u,240u,241u,255u}){
  check(device->SetTexture(0,nullptr),"Unbind diffuse");check(texture->LockRect(0,&lock,nullptr,0),"Lock diffuse");*static_cast<DWORD*>(lock.pBits)=D3DCOLOR_ARGB(sample,120,50,30);check(texture->UnlockRect(0),"Unlock diffuse");check(device->SetTexture(0,texture.value),"Bind diffuse");
  const float output[]={0.5f,0.5f,0.5f,float(alpha)/255};check(device->SetPixelShaderConstantF(0,output,1),"Output factor");check(device->SetPixelShaderConstantF(1,factors[f],1),"Input factor");check(device->SetRenderState(D3DRS_ALPHAREF,(240*alpha)>>8),"Reference");check(device->SetRenderState(D3DRS_ALPHABLENDENABLE,alpha<255?TRUE:FALSE),"Blend");
  check(device->Clear(0,nullptr,D3DCLEAR_TARGET,D3DCOLOR_ARGB(255,0,0,255),1,0),"Clear");check(device->BeginScene(),"Begin");check(device->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP,2,vertices,sizeof(Vertex)),"Draw");check(device->EndScene(),"End");check(device->GetRenderTargetData(target.value,readback.value),"Read target");check(readback->LockRect(&lock,nullptr,D3DLOCK_READONLY),"Read lock");DWORD value=*reinterpret_cast<const DWORD*>(static_cast<const unsigned char*>(lock.pBits)+4*lock.Pitch+4*4);check(readback->UnlockRect(),"Read unlock");
  std::printf("%u\t%u\t%u\t%u\t%u\t%u\t%u\t%u\n",f,alpha,sample,(240*alpha)>>8,(value>>16)&255,(value>>8)&255,value&255,value>>24);
 }
 return 0;
}catch(const std::exception& e){std::fprintf(stderr,"Environment shader oracle: %s\n",e.what());return 1;}}
