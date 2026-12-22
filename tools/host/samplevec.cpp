// samplevec : reads cases (q0 q1 p0 p1 k) from stdin, writes the port's mixed key (stored quaternion, position). For tools/fable_pc/emu_anim.py (step 337).
#include "anim.hpp"
#include <cstdio>
using namespace slopport;
int main(){std::array<float,4> a,b;float p[3],q[3],k;while(std::scanf("%f %f %f %f %f %f %f %f %f %f %f %f %f %f %f",&a[0],&a[1],&a[2],&a[3],&b[0],&b[1],&b[2],&b[3],p,p+1,p+2,q,q+1,q+2,&k)==15){auto m=quatMix(a,b,k);std::printf("%.9g %.9g %.9g %.9g %.9g %.9g %.9g\n",m[0],m[1],m[2],m[3],p[0]+(q[0]-p[0])*k,p[1]+(q[1]-p[1])*k,p[2]+(q[2]-p[2])*k);}}
