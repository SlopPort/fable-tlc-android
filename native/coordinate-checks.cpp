#include "coordinates.hpp"
#include <cstdio>
#include <fstream>
#include <cstdint>
#include <limits>
using namespace slopport::coordinates;
static unsigned checks=0;
static void check(bool value){if(!value){std::fprintf(stderr,"Assertion %u\n",checks+1);throw std::runtime_error("Coordinate assertion failed");}++checks;}
static void near(float actual,float expected){if(!std::isfinite(actual)||std::abs(actual-expected)>2e-7f+2e-6f*std::abs(expected))std::fprintf(stderr,"actual %.9g expected %.9g\n",double(actual),double(expected));check(std::isfinite(actual)&&std::abs(actual-expected)<=2e-7f+2e-6f*std::abs(expected));}
template<class F> static void rejects(F f){bool rejected=false;try{f();}catch(const std::runtime_error&){rejected=true;}check(rejected);}
int main(int argc,char** argv) {
 try {
  if(argc!=3)throw std::runtime_error("Expected input and Windows reference files");
  std::ifstream input(argv[1],std::ios::binary),expected(argv[2],std::ios::binary);
  uint32_t count=0,referenceCount=0;input.read(reinterpret_cast<char*>(&count),4);expected.read(reinterpret_cast<char*>(&referenceCount),4);
  check(input&&expected&&count>0&&count<=2048&&count==referenceCount);
  for(uint32_t n=0;n<count;++n){
   std::array<float,10> v{};std::array<float,12> gold{};
   input.read(reinterpret_cast<char*>(v.data()),sizeof(v));expected.read(reinterpret_cast<char*>(gold.data()),sizeof(gold));check(input&&expected);
   auto matrix=placement({v[0],v[1],v[2]},{v[3],v[4],v[5],v[6],v[7],v[8]},v[9]);
   for(size_t c=0;c<4;++c)for(size_t r=0;r<3;++r)near(matrix[c*4+r],gold[c*3+r]);
   // Asymmetric point exposes transposition and misplaced translation.
   auto point=apply(matrix,{2,-3,5});for(size_t r=0;r<3;++r)near(point[r],gold[r]*2-gold[3+r]*3+gold[6+r]*5+gold[9+r]);near(point[3],1);
  }
  check(input.peek()==EOF&&expected.peek()==EOF);
  auto origin=localToWorld({3456,736,0},{39.32666f,130.685486f,15.752234f});near(origin[0],3495.32666f);near(origin[1],866.685486f);near(origin[2],15.752234f);
  near(modelScale(2,3),0.06f);
  auto named=modelPlacement({10,20,30},{0,0,1},{0,1,0},2,3);auto tip=apply(named,{0,0,195.018318f});near(tip[0],10);near(tip[1],20);near(tip[2],30+195.018318f*0.06f);
  auto a=placement({10,20,30},{0,0,1,0,1,0},2);auto b=placement({1,2,3},{0,0,1,0,1,0},3);
  auto composed=apply(multiply(a,b),{2,3,4});auto q=apply(b,{2,3,4});auto sequential=apply(a,{q[0],q[1],q[2]});
  for(size_t i=0;i<4;++i)near(composed[i],sequential[i]);
  near(composed[0],20);near(composed[1],34);near(composed[2],60);
  check(apply(multiply(b,a),{2,3,4})!=composed);
  auto roundTrip=apply(inverseAffine(multiply(a,b)),{composed[0],composed[1],composed[2]});near(roundTrip[0],2);near(roundTrip[1],3);near(roundTrip[2],4);
  auto skew=placement({2,3,4},{1,2,3,2,-1,4},-0.25f);auto identity=multiply(inverseAffine(skew),skew);
  // Inversion then float matrix multiplication accumulates cancellation error.
  for(size_t col=0;col<4;++col)for(size_t row=0;row<4;++row)check(std::abs(identity[col*4+row]-(col==row?1.0f:0.0f))<=1e-6f);
  rejects([]{inverseAffine(placement({0,0,0},{0,0,1,0,1,0},0));});
  rejects([]{Mat4 m{};m[3]=1;inverseAffine(m);});
  auto view=lookAt({0,-10,2},{0,0,2},{0,0,1});auto center=apply(view,{0,0,2});near(center[0],0);near(center[1],0);near(center[2],-10);
  near(apply(view,{1,0,2})[0],1);near(apply(view,{0,0,3})[1],1);
  auto projection=perspective(1.57079632679f,2,1,100);auto n=apply(projection,{0,0,-1}),f=apply(projection,{0,0,-100});near(n[2]/n[3],-1);near(f[2]/f[3],1);
  auto clip=apply(multiply(projection,view),{0,0,2});near(clip[0],0);near(clip[1],0);check(clip[3]>0);
  rejects([]{lookAt({0,0,0},{0,0,0},{0,0,1});});rejects([]{lookAt({0,0,0},{0,0,1},{0,0,1});});
  rejects([]{perspective(1,0,1,10);});rejects([]{perspective(1,1,0,10);});rejects([]{perspective(1,1,10,1);});rejects([]{perspective(4,1,1,10);});
  rejects([]{placement({0,0,std::numeric_limits<float>::quiet_NaN()},{0,0,1,0,1,0},1);});
  rejects([]{modelScale(std::numeric_limits<float>::max(),2);});
  std::printf("{\"status\":\"pass\",\"windows_cases\":%u,\"assertions\":%u}\n",count,checks);return 0;
 }catch(const std::exception& e){std::fprintf(stderr,"FAIL: %s\n",e.what());return 1;}
}
