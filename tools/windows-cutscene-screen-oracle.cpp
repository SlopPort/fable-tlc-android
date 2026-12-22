// Original screen-fade state, request gate, update and coverage functions.
#include "windows-oracle-support.hpp"
static uint8_t interrupted;
struct Block {
 uint8_t* code;unsigned start,end;
 Block(const std::vector<uint8_t>& retail,unsigned a,unsigned b,bool appendReturn):start(a),end(b){code=static_cast<uint8_t*>(VirtualAlloc(nullptr,4096,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE));if(!code)throw std::runtime_error("Allocation failed");std::memset(code,0xcc,4096);std::memcpy(code,mapped(retail,a,b-a),b-a);if(appendReturn)code[b-a]=0xc3;}
 ~Block(){VirtualFree(code,0,MEM_RELEASE);}
 void call(unsigned site,uintptr_t target){if(code[site-start]!=0xe8)throw std::runtime_error("Expected call");uint32_t rel=uint32_t(target-reinterpret_cast<uintptr_t>(code+site-start+5));std::memcpy(code+site-start+1,&rel,4);}
 void branch(unsigned site,unsigned size,uintptr_t target){uint32_t rel=uint32_t(target-reinterpret_cast<uintptr_t>(code+site-start+size));std::memcpy(code+site-start+size-4,&rel,4);}
 void replace(uint32_t old,uintptr_t target,unsigned expected){unsigned count=0;for(size_t i=0;i+4<=end-start;++i){uint32_t value;std::memcpy(&value,code+i,4);if(value==old){uint32_t ptr=uint32_t(target);std::memcpy(code+i,&ptr,4);++count;i+=3;}}if(count!=expected)throw std::runtime_error("Unexpected absolute reference count");}
 void enable(){DWORD old;if(!VirtualProtect(code,4096,PAGE_EXECUTE_READ,&old)||!FlushInstructionCache(GetCurrentProcess(),code,4096))throw std::runtime_error("Cannot enable block");}
};
int main(int argc,char** argv){try{
 if(argc!=2)return 2;auto retail=loadRetail(argv[1]);
 Block start(retail,0x434c00,0x434c90,false);start.replace(0x1375cdc,reinterpret_cast<uintptr_t>(&interrupted),1);start.enable();
 Block begin(retail,0x6e7370,0x6e73a5,false);begin.call(0x6e739c,reinterpret_cast<uintptr_t>(start.code));begin.enable();
 Block request(retail,0x890820,0x890870,false);request.call(0x890865,reinterpret_cast<uintptr_t>(begin.code));request.enable();
 Block inward(retail,0x434c90,0x434ccb,false);inward.replace(0x1375cdc,reinterpret_cast<uintptr_t>(&interrupted),1);inward.enable();
 Block tick(retail,0x434870,0x4348cf,false);tick.replace(0x122dedc,reinterpret_cast<uintptr_t>(mapped(retail,0x122dedc,4)),2);tick.enable();
 Block coverage(retail,0x4348d0,0x43491f,false);coverage.replace(0x129ba3c,reinterpret_cast<uintptr_t>(mapped(retail,0x129ba3c,4)),2);coverage.replace(0x122ded8,reinterpret_cast<uintptr_t>(mapped(retail,0x122ded8,4)),1);coverage.replace(0x122dedc,reinterpret_cast<uintptr_t>(mapped(retail,0x122dedc,4)),1);coverage.enable();
 Block black(retail,0x8907e0,0x89081b,false);black.enable();
 Block inApi(retail,0x6e7270,0x6e7278,false);inApi.branch(0x6e7273,5,reinterpret_cast<uintptr_t>(inward.code));inApi.enable();
 Block fadeIn(retail,0x88e4c0,0x88e4cf,false);fadeIn.branch(0x88e4ca,5,reinterpret_cast<uintptr_t>(inApi.code));fadeIn.enable();
 using Request=bool(__thiscall*)(void*,float,float,uint32_t);using Black=void(__thiscall*)(void*,float,float);using Tick=void(__thiscall*)(void*,float);using In=void(__thiscall*)(void*);using Coverage=float(__thiscall*)(void*);
 const float values[]={0,.5f,-1,.00005f,.0001f,2,1e20f,1.40129846e-45f};unsigned scenario=0;
 for(float out:values)for(float in:values)for(unsigned allow=0;allow<2;++allow)for(unsigned blackMode=0;blackMode<2;++blackMode){
  for(unsigned precision:{0x200u,0x300u}){
   unsigned short previous,current;__asm fnstcw previous
   current=static_cast<unsigned short>((previous&~0xf00u)|precision);__asm fldcw current
   uint8_t state[256]{},api[64]{};void* statePointer=state;std::memcpy(api+12,&statePointer,4);api[0x2d]=uint8_t(allow);void* table[374]{};table[373]=request.code;void* tablePointer=table;std::memcpy(api,&tablePointer,4);
   for(unsigned step=0;step<16;++step){int accepted=-1;
    switch(step){
     case 0:if(blackMode){reinterpret_cast<Black>(black.code)(api,out,in);accepted=1;}else accepted=reinterpret_cast<Request>(request.code)(api,out,in,0xff000000);break;
     case 1:case 7:reinterpret_cast<Tick>(tick.code)(state+0xbc,0);break;
     case 2:case 3:reinterpret_cast<Tick>(tick.code)(state+0xbc,.25f);break;
     case 4:accepted=reinterpret_cast<Request>(request.code)(api,.25f,.75f,0xffffffff);break;
     case 5:case 10:case 13:case 15:reinterpret_cast<Tick>(tick.code)(state+0xbc,1);break;
     case 6:case 11:case 14:reinterpret_cast<In>(fadeIn.code)(api);break;
     case 8:reinterpret_cast<Tick>(tick.code)(state+0xbc,.1f);break;
     case 9:reinterpret_cast<Tick>(tick.code)(state+0xbc,.5f);break;
     case 12:accepted=reinterpret_cast<Request>(request.code)(api,.25f,.25f,0xff984f00);break;
    }
    float alpha=reinterpret_cast<Coverage>(coverage.code)(state+0xbc);uint32_t bits;std::memcpy(&bits,&alpha,4);
    std::printf("%u\t%u\t%u\t%d\t%u\t%u\t%u",scenario,precision==0x200?53:64,step,accepted,unsigned(state[0xbc]),unsigned(state[0xc9]),unsigned(state[0xc8]));
    for(unsigned offset:{0xc0u,0xc4u,0xccu,0xd0u,0xd4u}){uint32_t v;std::memcpy(&v,state+offset,4);std::printf("\t%u",v);}std::printf("\t%u\t%u\n",bits,unsigned(state[0xd8]));
   }
   __asm fldcw previous
  }++scenario;
 }
 return 0;
}catch(const std::exception& e){std::fprintf(stderr,"FAIL: %s\n",e.what());return 1;}}
