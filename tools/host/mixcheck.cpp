#include "anim.hpp"
#include <cstdio>
#include <random>
using namespace slopport;
int main(){std::mt19937 g(1);std::normal_distribution<float> n;double e1=0,e2=0,e3=0;for(int i=0;i<200000;++i){auto rq=[&]{std::array<float,4> q{n(g),n(g),n(g),n(g)};float l=std::sqrt(q[0]*q[0]+q[1]*q[1]+q[2]*q[2]+q[3]*q[3]);for(auto&x:q)x/=l;return q;};auto a=rq(),b=rq();
 auto A=affineFromQuat(a[0],a[1],a[2],a[3],{1,2,3}),B=affineFromQuat(b[0],b[1],b[2],b[3],{4,5,6});auto q=quatOf(A);auto A2=affineFromQuat(q[0],q[1],q[2],q[3],{1,2,3});for(int k=0;k<12;++k)e1=std::max(e1,(double)std::fabs(A2[k]-A[k]));
 double d=0;for(int k=0;k<4;++k)d+=a[k]*b[k];d=std::fabs(d);float t=.3f;auto m=quatMix(a,b,t);double dm=0,l=0;for(int k=0;k<4;++k){dm+=m[k]*a[k];l+=m[k]*m[k];}if(1-d>.05){e2=std::max(e2,std::fabs(std::acos(std::min(1.,std::fabs(dm)))-.3*std::acos(d)));e3=std::max(e3,std::fabs(l-1));}}
 std::printf("roundtrip %.2g slerp angle %.2g length %.2g\n",e1,e2,e3);}
