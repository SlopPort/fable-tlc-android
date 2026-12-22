#include "../native/world-layout.hpp"
#include <cstring>
#include <fstream>
#include <cstdio>
int main(int argc,char** argv){try{
 bool layout=argc==3&&std::strcmp(argv[2],"layout")==0;
 if(argc!=2&&!layout)throw std::runtime_error("Expected TNG input");std::ifstream input(argv[1],std::ios::binary|std::ios::ate);auto size=input.tellg();if(!input||size<0||size>8*1024*1024)throw std::runtime_error("Input size");std::vector<uint8_t> bytes(static_cast<size_t>(size));input.seekg(0);input.read(reinterpret_cast<char*>(bytes.data()),size);if(!input)throw std::runtime_error("Input read");auto report=layout?slopport::worldLayoutReport(slopport::parseWorldLayout(bytes)):slopport::placementsReport(slopport::parsePlacements(bytes));std::puts(report.c_str());return 0;
}catch(const std::exception& e){std::fprintf(stderr,"%s\n",e.what());return 1;}}
