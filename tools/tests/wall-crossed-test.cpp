#include "walk-collision.hpp"
#include <cstdio>
using namespace slopport;
int bad=0;void ck(const char*n,bool ok){printf("%s %s\n",ok?"ok  ":"FAIL",n);if(!ok)++bad;}
int main(){WalkCollision c;c.off.assign(2,0); // thin wall x=5, y 0..4, z 0..3 (owner 1)
 float w[18]={5,0,0, 5,4,0, 5,4,3, 5,0,0, 5,4,3, 5,0,3};
 for(int t=0;t<2;++t){c.tri.insert(c.tri.end(),w+t*9,w+t*9+9);c.owner.push_back(1);for(int cy=0;cy<=2;++cy)c.grid[WalkCollision::key(2,cy)].push_back(t);}
 ck("through wall",c.crossed(4.9f,2,5.1f,2,0)==1);ck("back through",c.crossed(5.1f,2,4.9f,2,0)==1);
 ck("long step over 2 m",c.crossed(4,2,6,2,0)==1);ck("end point alone misses it",!c.blocked(6,2,0,.35f));
 ck("parallel",c.crossed(4.9f,1,4.9f,3,0)<0);ck("away",c.crossed(4.9f,2,4.5f,2,0)<0);
 ck("past the wall end",c.crossed(4,4.5f,6,4.5f,0)<0);ck("above the wall",c.crossed(4,2,6,2,3)<0);
 ck("free into wall refused",!c.stepOk(4.5f,2,4.8f,2,0,.35f));ck("touching: slide ok",c.stepOk(4.8f,2,4.8f,2.1f,0,.35f));ck("touching: leave ok",c.stepOk(4.8f,2,4.7f,2,0,.35f));
 ck("touching: creep to the wall refused",!c.stepOk(4.86f,2,4.97f,2,0,.35f));ck("deep: leave ok",c.stepOk(4.98f,2,4.9f,2,0,.35f));ck("deep: through refused",!c.stepOk(4.98f,2,5.02f,2,0,.35f));
 {float x=4.6f;for(int i=0;i<500;++i){float n=x+.02f;if(c.stepOk(x,2,n,2,0,.35f))x=n;}ck("500 pushes never pass",x<5);}
 c.off[1]=1;ck("open door",c.crossed(4,2,6,2,0)<0);printf("failures %d\n",bad);return bad;}
