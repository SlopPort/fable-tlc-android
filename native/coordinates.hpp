#pragma once
#include <array>
#include <cmath>
#include <stdexcept>

namespace slopport { namespace coordinates {
using Vec3 = std::array<float,3>;
using Mat4 = std::array<float,16>; // Column major; column vectors, parent * local.
inline void finite(float x) { if(!std::isfinite(x)) throw std::runtime_error("Non-finite coordinate"); }
template<size_t N> inline void finite(const std::array<float,N>& a) { for(float x:a) finite(x); }
inline Vec3 cross(const Vec3& a,const Vec3& b) {
 return {a[1]*b[2]-a[2]*b[1],a[2]*b[0]-a[0]*b[2],a[0]*b[1]-a[1]*b[0]};
}
inline float dot(const Vec3& a,const Vec3& b) { return a[0]*b[0]+a[1]*b[1]+a[2]*b[2]; }
inline Vec3 unit(Vec3 a) {
 finite(a); float length=std::sqrt(dot(a,a));
 if(!std::isfinite(length)||length<1e-12f) throw std::runtime_error("Degenerate direction");
 for(float& v:a) v/=length;
 return a;
}
inline Vec3 localToWorld(const Vec3& origin,const Vec3& local) {
 finite(origin);finite(local);Vec3 out{};for(size_t i=0;i<3;++i)out[i]=origin[i]+local[i];finite(out);return out;
}
// Binary32 boundary from PC appearance construction, not a claim about SI metres.
inline float modelScale(float appearance,float instance) {
 finite(appearance);finite(instance);float result=(appearance*instance)*0.01f;finite(result);return result;
}
// Original 0x00A357B0 takes raw RHS floats: Up then Forward. Confirmed by
// physics serialization 0x00724290 and GetRHSet 0x00723C80 in the pinned PC EXE.
inline Mat4 placement(const Vec3& position,const std::array<float,6>& rhs,float scale) {
 finite(position);finite(rhs);finite(scale);
 Vec3 a{rhs[0],rhs[1],rhs[2]},b{rhs[3],rhs[4],rhs[5]};auto right=cross(b,a);
 Mat4 out{};
 for(size_t i=0;i<3;++i){out[i]=-right[i]*scale;out[4+i]=-b[i]*scale;out[8+i]=a[i]*scale;out[12+i]=position[i];}
 out[15]=1;finite(out);return out;
}
inline Mat4 modelPlacement(const Vec3& position,const Vec3& up,const Vec3& forward,float appearance,float instance) {
 return placement(position,{up[0],up[1],up[2],forward[0],forward[1],forward[2]},modelScale(appearance,instance));
}
inline Mat4 multiply(const Mat4& a,const Mat4& b) {
 finite(a);finite(b);Mat4 out{};
 for(size_t c=0;c<4;++c)for(size_t r=0;r<4;++r)for(size_t k=0;k<4;++k)out[c*4+r]+=a[k*4+r]*b[c*4+k];
 finite(out);return out;
}
inline std::array<float,4> apply(const Mat4& a,const Vec3& point) {
 finite(a);finite(point);std::array<float,4> out{};
 for(size_t r=0;r<4;++r)out[r]=a[r]*point[0]+a[4+r]*point[1]+a[8+r]*point[2]+a[12+r];
 finite(out);return out;
}
inline Mat4 inverseAffine(const Mat4& m) {
 finite(m);
 if(m[3]!=0||m[7]!=0||m[11]!=0||m[15]!=1)throw std::runtime_error("Expected affine matrix");
 const double a=m[0],b=m[4],c=m[8],d=m[1],e=m[5],f=m[9],g=m[2],h=m[6],i=m[10];
 const double determinant=a*(e*i-f*h)-b*(d*i-f*g)+c*(d*h-e*g);
 const double volume=std::sqrt(a*a+d*d+g*g)*std::sqrt(b*b+e*e+h*h)*std::sqrt(c*c+f*f+i*i);
 if(volume==0||std::abs(determinant)<=1e-12*volume)throw std::runtime_error("Singular affine matrix");
 const double inv[9]={(e*i-f*h)/determinant,(c*h-b*i)/determinant,(b*f-c*e)/determinant,
 (f*g-d*i)/determinant,(a*i-c*g)/determinant,(c*d-a*f)/determinant,
 (d*h-e*g)/determinant,(b*g-a*h)/determinant,(a*e-b*d)/determinant};
 Mat4 out{};
 for(size_t r=0;r<3;++r){for(size_t col=0;col<3;++col)out[col*4+r]=float(inv[r*3+col]);out[12+r]=float(-(inv[r*3]*m[12]+inv[r*3+1]*m[13]+inv[r*3+2]*m[14]));}
 out[15]=1;finite(out);return out;
}
// Port camera convention: right handed, world Z up, eye looks down camera -Z.
inline Mat4 lookAt(const Vec3& eye,const Vec3& target,const Vec3& up) {
 finite(eye);finite(target);auto f=unit(Vec3{target[0]-eye[0],target[1]-eye[1],target[2]-eye[2]});
 auto s=unit(cross(f,unit(up)));auto u=cross(s,f);
 Mat4 out{s[0],u[0],-f[0],0,s[1],u[1],-f[1],0,s[2],u[2],-f[2],0,-dot(s,eye),-dot(u,eye),dot(f,eye),1};
 finite(out);return out;
}
// OpenGL ES clip depth [-1,1]; fov is vertical radians.
inline Mat4 perspective(float fov,float aspect,float nearPlane,float farPlane) {
 finite(fov);finite(aspect);finite(nearPlane);finite(farPlane);
 if(fov<=0||fov>=3.14159265358979323846f||aspect<=0||nearPlane<=0||farPlane<=nearPlane)throw std::runtime_error("Invalid projection");
 float y=1/std::tan(fov/2);Mat4 out{};out[0]=y/aspect;out[5]=y;out[10]=(farPlane+nearPlane)/(nearPlane-farPlane);out[11]=-1;out[14]=(2*nearPlane*farPlane)/(nearPlane-farPlane);finite(out);return out;
}
}}
