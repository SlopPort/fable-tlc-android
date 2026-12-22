struct HeightGrid {unsigned width=4,height=4;std::vector<float> heights;float at(unsigned x,unsigned y)const{return heights.at(y*5+x);}};
int main(int argc,char** argv){try{
 if(argc!=3)return 2;auto retail=loadRetail(argv[1]);Block body(retail,0x81ea50,0x81ebd7,false);body.replace(0x122f59c,reinterpret_cast<uintptr_t>(mapped(retail,0x122f59c,4)),2);body.replace(0x122ded8,reinterpret_cast<uintptr_t>(mapped(retail,0x122ded8,4)),3);body.enable();
 std::ifstream input(argv[2]);unsigned index=0,differing=0;uint32_t xBits,yBits;
 while(input>>xBits>>yBits){HeightGrid terrain;for(unsigned i=0;i<25;++i){uint32_t bits;input>>bits;terrain.heights.push_back(slopport::sphereFloat(bits));}if(!input)throw std::runtime_error("Height input shape");float point[2]={slopport::sphereFloat(xBits),slopport::sphereFloat(yBits)};
 for(unsigned precision:{0x200u,0x300u}){unsigned short previous,current;__asm fnstcw previous
 current=static_cast<unsigned short>((previous&~0xf00u)|precision);__asm fldcw current
 uint8_t owner[0x1a80]{},grid[0x214]{},cells[25*12]{};uintptr_t gridAddress=reinterpret_cast<uintptr_t>(grid),cellAddress=reinterpret_cast<uintptr_t>(cells);std::memcpy(owner+0x1a7c,&gridAddress,4);std::memcpy(grid+0x10,&cellAddress,4);unsigned four=4,five=5;std::memcpy(grid+0x204,&four,4);std::memcpy(grid+0x208,&four,4);std::memcpy(grid+0x20c,&five,4);std::memcpy(grid+0x210,&five,4);
 for(unsigned y=0;y<5;++y)for(unsigned x=0;x<5;++x){float value=terrain.at(x,y);std::memcpy(cells+((4-y)*5+x)*12,&value,4);}
 using Fn=float(__thiscall*)(void*,float*);float actual=reinterpret_cast<Fn>(body.code)(owner,point),expected=slopport::terrainHeight(terrain,point[0],point[1]);std::printf("%u\t%u\t%u\t%u\n",index,precision==0x200?53:64,slopport::sphereBits(actual),slopport::sphereBits(expected));if(slopport::sphereBits(actual)!=slopport::sphereBits(expected))++differing;
 __asm fldcw previous
 }++index;
 }
 std::fprintf(stderr,"height_cases=%u differing_words=%u\n",index,differing);return 0;
}catch(const std::exception& e){std::fprintf(stderr,"FAIL %s\n",e.what());return 1;}}
