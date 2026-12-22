// Step 427: can the hero walk from outside into every house with an interior mesh? Same collision code as the port, flat ground at z=0, doors open.
// house_entry graphics.big SHELL INTERIOR [SHELL INTERIOR ...]
#include "../../native/walk-collision.hpp"
#include <cstdio>
#include <queue>
using namespace slopport;
int main(int n,char** a){FILE* f=fopen(a[1],"rb");Input in(f);for(int i=2;i+1<n;i+=2)try{PlacedStaticBatch b;for(int k=0;k<2;++k){b.assets.push_back(loadStaticMesh(in,std::string(a[i+k])));PlacedStaticBatch::Instance t;t.model={.01f,0,0,0,0,.01f,0,0,0,0,.01f,0,0,0,0,1};t.asset=size_t(k);b.instances.push_back(t);}
 auto c=buildWalkCollision(b);const auto& I=b.assets[1];const float S=.15f,R=.3f;auto lim=[&](int k,bool hi){return (hi?b.assets[0].maximum[k]:b.assets[0].minimum[k])*.01f;};
 float x0=lim(0,0)-2,y0=lim(1,0)-2;int W=int((lim(0,1)+2-x0)/S),H=int((lim(1,1)+2-y0)/S);std::vector<float> z(size_t(W*H),-99);std::queue<int> q;z[0]=0;q.push(0);int inside=0,total=0;float floorZ=I.minimum[2]*.01f;float top=-99;int up=0;
 while(!q.empty()){int p=q.front();q.pop();int px=p%W,py=p/W;for(int d=0;d<4;++d){int nx=px+(d==0)-(d==1),ny=py+(d==2)-(d==3);if(nx<0||ny<0||nx>=W||ny>=H||z[size_t(ny*W+nx)]>-90)continue;float x=x0+nx*S,y=y0+ny*S,feet=z[size_t(p)];float s=c.surface(x,y,feet);float to=std::max(0.f,s);if(c.blocked(x,y,to,R))continue;z[size_t(ny*W+nx)]=to;q.push(ny*W+nx);}}
 for(int y=0;y<H;++y)for(int x=0;x<W;++x){float X=x0+x*S,Y=y0+y*S;if(X<I.minimum[0]*.01f+.4f||X>I.maximum[0]*.01f-.4f||Y<I.minimum[1]*.01f+.4f||Y>I.maximum[1]*.01f-.4f)continue;++total;float v=z[size_t(y*W+x)];if(v>-90){++inside;top=std::max(top,v);if(v<floorZ-.2f)++up;}}
 printf("%-42s floor %5.2f reached %3d%% under floor %3d%% top %.2f\n",a[i],floorZ,100*inside/std::max(1,total),100*up/std::max(1,total),top);}catch(const std::exception& e){printf("%s: %s\n",a[i],e.what());}}
