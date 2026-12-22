struct NormalGrid {unsigned width=4,height=4;std::vector<float> heights;float at(unsigned x,unsigned y)const{return heights.at(y*5+x);}};
int main(int argc,char** argv){try{
 if(argc!=3)return 2;auto retail=loadRetail(argv[1]);
 uint32_t table[128]{};Block init(retail,0xa0db60,0xa0db60+90,false);const uint8_t epilogue[]={0x83,0xc4,8,0xc3};std::memcpy(init.code+90,epilogue,4);init.replace(0x13ce558,reinterpret_cast<uintptr_t>(table),1);init.replace(0x13ce658,reinterpret_cast<uintptr_t>(table+64),1);init.replace(0x1237f00,reinterpret_cast<uintptr_t>(mapped(retail,0x1237f00,8)),1);init.enable();reinterpret_cast<void(__cdecl*)()>(init.code)();for(unsigned i=0;i<128;++i)if(table[i]!=slopport::sphereReciprocalTable()[i])throw std::runtime_error("Normal reciprocal table mismatch");
 Block body(retail,0x81f6c0,0x81f8e6,false),convert(retail,0xbfea70,0xbfeae5,false);for(unsigned site:{0x81f6cfu,0x81f6ddu,0x81f713u,0x81f748u,0x81f7a5u})body.call(site,reinterpret_cast<uintptr_t>(convert.code));
 for(const auto& entry:{std::pair<unsigned,unsigned>(0x122ded8,4),{0x122dedc,2},{0x122ded4,1},{0x122f59c,1}})body.replace(entry.first,reinterpret_cast<uintptr_t>(mapped(retail,entry.first,4)),entry.second);body.replace(0x13ce558,reinterpret_cast<uintptr_t>(table),1);body.enable();convert.enable();
 std::ifstream input(argv[2]);unsigned index=0,differing=0;uint32_t xBits,yBits;
 while(input>>xBits>>yBits){NormalGrid terrain;for(unsigned i=0;i<25;++i){uint32_t bits;input>>bits;terrain.heights.push_back(slopport::sphereFloat(bits));}if(!input)throw std::runtime_error("Normal input shape");float point[3]={slopport::sphereFloat(xBits),slopport::sphereFloat(yBits),0};
 for(unsigned precision:{0x200u,0x300u}){unsigned short previous,current;__asm fnstcw previous
 current=static_cast<unsigned short>((previous&~0xf00u)|precision);__asm fldcw current
 uint8_t owner[0x1a80]{},grid[0x214]{},cells[25*12]{};uintptr_t gridAddress=reinterpret_cast<uintptr_t>(grid),cellAddress=reinterpret_cast<uintptr_t>(cells);std::memcpy(owner+0x1a7c,&gridAddress,4);std::memcpy(grid+0x10,&cellAddress,4);unsigned four=4;std::memcpy(grid+0x204,&four,4);std::memcpy(grid+0x208,&four,4);
 for(unsigned y=0;y<5;++y)for(unsigned x=0;x<5;++x){float value=terrain.at(x,y);std::memcpy(cells+((4-y)*5+x)*12,&value,4);}
 std::array<float,3> actual{};using Fn=void(__thiscall*)(void*,float*,float*);reinterpret_cast<Fn>(body.code)(owner,actual.data(),point);auto expected=slopport::terrainNormal(terrain,point[0],point[1]);
 std::printf("%u\t%u",index,precision==0x200?53:64);for(const auto& vector:{actual,expected})for(float x:vector)std::printf("\t%u",slopport::sphereBits(x));std::printf("\n");for(unsigned i=0;i<3;++i)if(slopport::sphereBits(actual[i])!=slopport::sphereBits(expected[i]))++differing;
 __asm fldcw previous
 }++index;
 }
 std::fprintf(stderr,"normal_cases=%u differing_words=%u\n",index,differing);return 0;
}catch(const std::exception& e){std::fprintf(stderr,"FAIL %s\n",e.what());return 1;}}
