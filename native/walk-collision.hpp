#pragma once
// Claude 2026-11-29 (step 29): triangle collision for the walk scene, built from the RENDER geometry of placed static
// objects (Fable's own physics/collision data is not decoded). World-space triangles go into a 2 m XY grid.
//  * surface(x,y,feet): highest upward-facing triangle (normal z >= 0.55) under (x,y) whose height is <= feet+STEP.
//    Lets the hero walk up stairs, porches, bridges. Terrain is handled separately (heightmap) by the caller.
//  * blocked(x,y,feet,r): the player is a vertical cylinder; it is cut by horizontal planes at feet+{0.55,1.0,1.6}.
//    Every non-walkable (steep) triangle crossing such a plane gives a segment; a segment closer than r to (x,y) blocks. Anything lower
//    than STEP above the feet is therefore climbable (it never reaches the first plane).
// Transparent (alpha-tested foliage) materials and degenerate materials are skipped; objects under 0.4 m tall too.
#include "placed-static-batch.hpp"
#include <cmath>
#include <algorithm>
#include <unordered_map>
namespace slopport {
struct WalkCollision {
 static constexpr float CELL=2.f,STEP=0.45f;
 std::vector<float> tri; // 9 floats per triangle (world space)
 std::unordered_map<int64_t,std::vector<uint32_t>> grid;
 std::vector<uint32_t> owner;std::vector<char> off; // Claude 2026-11-30 step 31: triangle -> batch instance; off[instance] disables it (open doors)
 bool disabled(uint32_t t)const{uint32_t o=owner[t];return o<off.size()&&off[o];}
 static int64_t key(int cx,int cy){return (int64_t(cx)<<32)^uint32_t(cy);}
 size_t triangles()const{return tri.size()/9;}
 static bool walkable(const float* v){float e1x=v[3]-v[0],e1y=v[4]-v[1],e1z=v[5]-v[2],e2x=v[6]-v[0],e2y=v[7]-v[1],e2z=v[8]-v[2];
  float nx=e1y*e2z-e1z*e2y,ny=e1z*e2x-e1x*e2z,nz=e1x*e2y-e1y*e2x,len=std::sqrt(nx*nx+ny*ny+nz*nz);return len>1e-9f&&std::abs(nz)/len>=0.55f;}
 template<class F> void forCells(float xa,float ya,float xb,float yb,F f)const{
  int ax=int(std::floor(xa/CELL)),ay=int(std::floor(ya/CELL)),bx=int(std::floor(xb/CELL)),by=int(std::floor(yb/CELL));
  for(int cx=ax;cx<=bx;++cx)for(int cy=ay;cy<=by;++cy){auto it=grid.find(key(cx,cy));if(it!=grid.end())for(auto t:it->second)f(t);}}
 float surface(float x,float y,float feet)const{float best=-INFINITY;
  forCells(x,y,x,y,[&](uint32_t t){if(disabled(t))return;const float* v=&tri[size_t(t)*9];
   float e1x=v[3]-v[0],e1y=v[4]-v[1],e1z=v[5]-v[2],e2x=v[6]-v[0],e2y=v[7]-v[1],e2z=v[8]-v[2];
   float nx=e1y*e2z-e1z*e2y,ny=e1z*e2x-e1x*e2z,nz=e1x*e2y-e1y*e2x,len=std::sqrt(nx*nx+ny*ny+nz*nz);if(len<1e-9f)return;
   if(std::abs(nz)/len<0.55f)return; // walls/steep slopes are not ground (both windings accepted: meshes mix them)
   float d=e1x*e2y-e1y*e2x;if(std::abs(d)<1e-9f)return;float px=x-v[0],py=y-v[1];float u=(px*e2y-py*e2x)/d,w=(e1x*py-e1y*px)/d;
   if(u<-1e-4f||w<-1e-4f||u+w>1+1e-4f)return;float z=v[2]+u*e1z+w*e2z;if(z<=feet+STEP&&z>best)best=z;});
  return best;}
 bool blocked(float x,float y,float feet,float r)const{bool hit=false;
  forCells(x-r,y-r,x+r,y+r,[&](uint32_t t){if(hit||disabled(t))return;const float* v=&tri[size_t(t)*9];
   if(walkable(v))return; // floors/slopes never block: stepping onto them is decided by surface()
   for(float hz:{feet+0.55f,feet+1.0f,feet+1.6f}){float pts[4];int n=0;
    for(int e=0;e<3&&n<4;++e){const float* a=v+e*3;const float* b=v+((e+1)%3)*3;float da=a[2]-hz,db=b[2]-hz;
     if((da<0)!=(db<0)){float k=da/(da-db);pts[n++]=a[0]+(b[0]-a[0])*k;pts[n++]=a[1]+(b[1]-a[1])*k;}}
    if(n<4)continue;float sx=pts[2]-pts[0],sy=pts[3]-pts[1],l2=sx*sx+sy*sy;float k=l2>0?((x-pts[0])*sx+(y-pts[1])*sy)/l2:0;k=std::max(0.f,std::min(1.f,k));
    float qx=pts[0]+sx*k-x,qy=pts[1]+sy*k-y;if(qx*qx+qy*qy<r*r){hit=true;return;}}});
  return hit;}
 // step 439: distance from (x,y) to the nearest wall at the blocked() heights, at most r.
 float clearance(float x,float y,float feet,float r)const{float best=r*r;
  forCells(x-r,y-r,x+r,y+r,[&](uint32_t t){if(disabled(t))return;const float* v=&tri[size_t(t)*9];if(walkable(v))return;
   for(float hz:{feet+0.55f,feet+1.0f,feet+1.6f}){float q[4];int n=0;
    for(int e=0;e<3&&n<4;++e){const float* a=v+e*3;const float* b=v+((e+1)%3)*3;float da=a[2]-hz,db=b[2]-hz;if((da<0)!=(db<0)){float k=da/(da-db);q[n++]=a[0]+(b[0]-a[0])*k;q[n++]=a[1]+(b[1]-a[1])*k;}}
    if(n<4)continue;float sx=q[2]-q[0],sy=q[3]-q[1],l2=sx*sx+sy*sy,k=l2>0?((x-q[0])*sx+(y-q[1])*sy)/l2:0;k=std::max(0.f,std::min(1.f,k));float dx=q[0]+sx*k-x,dy=q[1]+sy*k-y;best=std::min(best,dx*dx+dy*dy);}});
  return std::sqrt(best);}
 // step 439: may a body of radius r step a->b? Free start: b must be free. Touching a wall already: slide and leave, but never nearer than min(now, 0.15 m). Never through a wall.
 bool stepOk(float ax,float ay,float bx,float by,float feet,float r)const{
  if(crossed(ax,ay,bx,by,feet)>=0)return false;if(!blocked(ax,ay,feet,r))return !blocked(bx,by,feet,r);
  return clearance(bx,by,feet,r)>=std::min(clearance(ax,ay,feet,r),0.15f)-1e-4f;}
 // step 439: batch instance of the wall that the straight path a->b goes THROUGH (same planes and triangles as blocked()), -1 = none.
 int64_t crossed(float ax,float ay,float bx,float by,float feet)const{int64_t hit=-1;float dx=bx-ax,dy=by-ay;if(dx*dx+dy*dy<1e-10f)return -1;
  forCells(std::min(ax,bx),std::min(ay,by),std::max(ax,bx),std::max(ay,by),[&](uint32_t t){if(hit>=0||disabled(t))return;const float* v=&tri[size_t(t)*9];if(walkable(v))return;
   for(float hz:{feet+0.55f,feet+1.0f,feet+1.6f}){float q[4];int n=0;
    for(int e=0;e<3&&n<4;++e){const float* a=v+e*3;const float* b=v+((e+1)%3)*3;float da=a[2]-hz,db=b[2]-hz;if((da<0)!=(db<0)){float k=da/(da-db);q[n++]=a[0]+(b[0]-a[0])*k;q[n++]=a[1]+(b[1]-a[1])*k;}}
    if(n<4)continue;float sx=q[2]-q[0],sy=q[3]-q[1],det=dx*sy-dy*sx;if(std::abs(det)<1e-12f)continue;float ox=q[0]-ax,oy=q[1]-ay,u=(ox*sy-oy*sx)/det,w=(ox*dy-oy*dx)/det;
    if(u>=0&&u<=1&&w>=0&&w<=1){hit=owner[t];return;}}});
  return hit;}
};
inline WalkCollision buildWalkCollision(const PlacedStaticBatch& b){WalkCollision c;
 c.off.assign(b.instances.size(),0);for(const auto& in:b.instances){const uint32_t inst=uint32_t(&in-b.instances.data());const auto& mesh=b.assets.at(in.asset);const auto& m=in.model;
  float sz=std::sqrt(m[8]*m[8]+m[9]*m[9]+m[10]*m[10]);if((mesh.maximum[2]-mesh.minimum[2])*sz<.4f)continue;
  for(const auto& p:mesh.primitives){size_t nt=p.indices.size()/3,nv=p.positions.size()/3;
   for(size_t t=0;t<nt;++t){if(t<p.triangleMaterials.size()){uint32_t s=p.triangleMaterials[t];if(s<mesh.materials.size()&&(mesh.materials[s].transparent||mesh.materials[s].degenerate))continue;}
    float w[9];bool ok=true;for(int k=0;k<3;++k){size_t i=p.indices[t*3+k];if(i>=nv){ok=false;break;}auto q=coordinates::apply(m,{p.positions[i*3],p.positions[i*3+1],p.positions[i*3+2]});w[k*3]=q[0];w[k*3+1]=q[1];w[k*3+2]=q[2];}
    if(!ok)continue;uint32_t id=uint32_t(c.tri.size()/9);c.tri.insert(c.tri.end(),w,w+9);c.owner.push_back(inst);
    float xa=std::min({w[0],w[3],w[6]}),xb=std::max({w[0],w[3],w[6]}),ya=std::min({w[1],w[4],w[7]}),yb=std::max({w[1],w[4],w[7]});
    int ax=int(std::floor(xa/c.CELL)),ay=int(std::floor(ya/c.CELL)),bx=int(std::floor(xb/c.CELL)),by=int(std::floor(yb/c.CELL));
    if(int64_t(bx-ax+1)*(by-ay+1)>4096)continue; // absurdly large triangle: skip
    for(int cx=ax;cx<=bx;++cx)for(int cy=ay;cy<=by;++cy)c.grid[WalkCollision::key(cx,cy)].push_back(id);}}}
 return c;}
}
