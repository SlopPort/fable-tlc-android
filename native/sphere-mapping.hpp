#pragma once
#include <array>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <stdexcept>
namespace slopport {
inline uint32_t sphereBits(float value){uint32_t word;std::memcpy(&word,&value,4);return word;}
inline float sphereFloat(uint32_t word){float value;std::memcpy(&value,&word,4);return value;}
inline const std::array<uint32_t,128>& sphereReciprocalTable(){
 static const auto table=[](){std::array<uint32_t,128> out{};for(uint32_t i=0;i<128;++i){float x=sphereFloat((i|0x1f80u)<<17);float reciprocal=float(1.0/std::sqrt(double(x)));out[i]=((sphereBits(reciprocal)+0x2000u)>>15)&255u;}out[64]=255;return out;}();return table;
}
// Retail setter output, row-major: translation at 3/7/11, final row 0/0/0/1.
// Input is world[16] followed by view[16].
// Verified PC sphere-coordinate preparation; this does not bind a material.
inline std::array<float,8> sphereCoordinates(const float* matrices){
 for(size_t i=0;i<32;++i)if(!std::isfinite(matrices[i])||std::abs(matrices[i])>1000000.f)throw std::runtime_error("Sphere matrix outside finite bounds");
 for(size_t start:{size_t(0),size_t(16)})if(matrices[start+12]!=0||matrices[start+13]!=0||matrices[start+14]!=0||matrices[start+15]!=1)throw std::runtime_error("Sphere matrix must be affine");
 std::array<float,8> out{};const auto& table=sphereReciprocalTable();
 for(size_t row=0;row<2;++row){float axis[3];for(size_t column=0;column<3;++column){double value=0;for(size_t k=0;k<4;++k)value+=double(matrices[16+row*4+k])*matrices[k*4+column];axis[column]=float(value)*(row?-1.f:1.f);}
  float square=float(double(axis[0])*axis[0]+double(axis[1])*axis[1]+double(axis[2])*axis[2]);
  if(!std::isfinite(square)||square<1e-20f)throw std::runtime_error("Degenerate sphere axis");
  uint32_t word=sphereBits(square);float seed=sphereFloat((((380u-((word>>23)&255u))*0x400000u)&0xff800000u)|(table[(word>>17)&127u]<<15));
  float reciprocal=float((3.0-double(seed)*seed*square)*seed*0.5);
  for(size_t j=0;j<3;++j)out[row*4+j]=float(double(axis[j])*reciprocal*0.5);out[row*4+3]=0.5f;
 }
 return out;
}
inline std::array<float,8> sphereCoordinatesFromColumnMajor(const std::array<float,16>& world,const std::array<float,16>& view){
 float matrices[32];for(size_t r=0;r<4;++r)for(size_t c=0;c<4;++c){matrices[r*4+c]=world[c*4+r];matrices[16+r*4+c]=view[c*4+r];}return sphereCoordinates(matrices);
}

}
