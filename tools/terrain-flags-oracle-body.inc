__declspec(naked) static void __cdecl invoke(void*,void*,unsigned,const uint8_t*,unsigned){__asm {
 push ebp
 push ebx
 push esi
 push edi
 sub esp,0a0h
 xor eax,eax
 mov ecx,0a0h
 mov edi,esp
 rep stosb
 mov esi,dword ptr [esp+0c0h]
 lea edi,[esp+080h]
 mov ecx,21
 rep movsb
 mov esi,dword ptr [esp+0b8h]
 mov ebx,dword ptr [esp+0bch]
 mov eax,dword ptr [esp+0c4h]
 mov dword ptr [esp+010h],eax
 mov dword ptr [esp+060h],3
 call dword ptr [esp+0b4h]
 add esp,0a0h
 pop edi
 pop esi
 pop ebx
 pop ebp
 ret
}}
int main(int argc,char** argv){try{
 if(argc!=3)return 2;auto retail=loadRetail(argv[1]);Block body(retail,0x821fe3,0x822089,true);body.replace(0x12724c0,reinterpret_cast<uintptr_t>(mapped(retail,0x12724c0,4)),1);body.enable();std::ifstream input(argv[2]);unsigned index=0,previousFlag,differing=0;
 while(input>>previousFlag){std::array<uint8_t,21> source{};for(auto& x:source){unsigned value;input>>value;if(value>255)throw std::runtime_error("Cell byte range");x=uint8_t(value);}if(!input)throw std::runtime_error("Cell input shape");
 for(unsigned precision:{0x200u,0x300u}){unsigned short previous,current;__asm fnstcw previous
 current=static_cast<unsigned short>((previous&~0xf00u)|precision);__asm fldcw current
 uint8_t owner[0x1a80]{},grid[0x214]{};std::array<uint8_t,300> cells{};for(unsigned j=0;j<cells.size();++j)cells[j]=uint8_t(index*73+j*17);unsigned linear=index%25,target=(4-linear/5)*5+linear%5;cells[target*12+9]=uint8_t(previousFlag);auto expected=cells;uint32_t rawBits;std::memcpy(&rawBits,source.data()+5,4);float height=slopport::sphereFloat(rawBits)*2048.0f;std::memcpy(expected.data()+target*12,&height,4);expected[target*12+9]=slopport::terrainCellFlags(source.data(),uint8_t(previousFlag));
 uintptr_t gridAddress=reinterpret_cast<uintptr_t>(grid),cellAddress=reinterpret_cast<uintptr_t>(cells.data());std::memcpy(owner+0x1a7c,&gridAddress,4);std::memcpy(grid+0x10,&cellAddress,4);unsigned four=4;std::memcpy(grid+0x204,&four,4);std::memcpy(grid+0x208,&four,4);invoke(body.code,owner,linear,source.data(),5);
 if(cells!=expected)++differing;uint32_t actualHeight;std::memcpy(&actualHeight,cells.data()+target*12,4);std::printf("%u\t%u\t%u\t%u\t%u\t%u\n",index,precision==0x200?53:64,unsigned(cells[target*12+9]),unsigned(expected[target*12+9]),actualHeight,slopport::sphereBits(height));
 __asm fldcw previous
 }++index;
 }
 std::fprintf(stderr,"cell_cases=%u differing_runtime_grids=%u\n",index,differing);return differing?1:0;
}catch(const std::exception& e){std::fprintf(stderr,"FAIL %s\n",e.what());return 1;}}
