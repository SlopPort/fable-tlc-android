package org.slopport.fable;

import android.os.ParcelFileDescriptor;
import java.io.File;
import java.util.ArrayList;
import java.util.HashMap;
import java.util.List;
import java.util.Map;

/**
 * Claude 2026-12-05 (step 97): scripted NPC walking. Step 99: each step goes through NativeScene.collideMove (hero collision with slide, radius 0.35 m); after 3 s without progress the walk ends as arrived (log npc blocked). walkTo(actor, x, y, stopAt, run, onArrive) moves the spawn in a straight line
 * at the root-motion speed of its walk clip (looped natively instead of the idle), facing the direction of travel, with z from the
 * terrain (NativeScene.groundHeight). No pathfinding and no collision with objects: callers pick open targets. Clip choice is by
 * body type (name heuristic): men ANIM_BIPED_GENERIC_MAN_WALK / ANIM_VILLAGER_MALE_RUN_01, women ANIM_VILLAGER_FEMALE_WALK_STANDARD_01 /
 * _WALK_FAST_01, children ANIM_VILLAGER_BOY_WALK_NORMAL_01 / ANIM_VILLAGER_BOY_RUN. The engine's real navigation (CTCPhysicsNavigator)
 * is not decoded. Runs on the render thread. Step 112: A* path over NativeScene.blockedGrid; step 113: grid built over frames (3 ms budget), A* on a background thread; the NPC stands still until its path is ready.
 */
final class NpcWalker {
 private static final class Walk {int actor;float tx,ty,stop,speed,logT,stuck,stuckTotal,dxp,dyp;boolean detour;int side;float[] path;int wp;Runnable arrive;String clip;boolean run,started;Planner pl;int dodge,waitLog;}
 /** Step 113: path plan in progress. The occupancy grid is filled in row bands within a per-frame budget (blockedGrid is ~19 us per
  * cell on the Huawei and needs the scene lock), then A* runs on a background thread (pure Java, no scene access). */
 private static final class Planner {float x0,y0;int W,H,row,si,gi;byte[] g;long t0,gridNs;int open=-1,openS=-1;volatile boolean ready;volatile float[] result;}
 private static final float C=0.75f,M=12f,FRAME_BUDGET_MS=3f;
 private static final java.util.concurrent.ExecutorService SOLVER=java.util.concurrent.Executors.newSingleThreadExecutor(r->{Thread t=new Thread(r,"SlopPortNpcPath");t.setDaemon(true);return t;});
 private final NativeScene scene;private final File graphics;private final Map<Integer,Walk> walks=new HashMap<>();private final Map<Integer,float[]> homes=new HashMap<>();private final Map<Integer,Float> homeTimers=new HashMap<>();
 final Map<Integer,Integer> noPath=new java.util.concurrent.ConcurrentHashMap<>(); /* step 428: plans in a row without any way to the goal */
 NpcWalker(NativeScene scene,File graphics){this.scene=scene;this.graphics=graphics;}

 static String clipFor(String def,boolean run){String d=def.toUpperCase(java.util.Locale.ROOT);
  if(d.contains("GHOSTLY_SWORD"))return "ANIM_CREATURE_GHOST_SWORD_HOVER_FORWARDS_01"; /* step 310 */
  if(d.contains("NYMPH"))return "ANIM_CREATURE_NYMPH_HOVER_IDLE_01"; /* step 295: the game table has no walk clip for it, it hovers */
  if(d.contains("UNDEAD"))return "ANIM_UNDEAD_WALK_01"; /* step 398 */
  if(d.contains("BALVERINE"))return "ANIM_CREATURE_BALVERINE_RUN_01"; /* step 399 */
  if(d.contains("EARTH_TROLL"))return "ANIM_CREATURE_EARTH_TROLL_IDLE_01"; if(d.contains("ROCK_TROLL"))return "ANIM_CREATURE_ROCK_TROLL_NORMAL_WALK_01"; /* step 400 */
  if(d.contains("HOBBE"))return "ANIM_CREATURE_HOBBE_STRAFE_FRONT_01|ANIM_CREATURE_HOBBE_RUN_01"; /* step 334: ST_WALK and ST_RUN of its table */
  if(d.contains("SCORPION"))return "ANIM_CREATURE_SCORPION_WALK_FORWARD_01"; /* step 333 */
  if(d.contains("HORNET"))return "ANIM_HORNET_HOVER_FORWARD_01"; /* step 256 */
  if(d.contains("ARCHER"))return "ANIM_BANDIT_CROSSBOW_WALK_01|ANIM_BANDIT_WALK_01"; /* step 276 */
  if(d.contains("BANDIT"))return "ANIM_BANDIT_WALK_01|ANIM_BANDIT_RUN_WITH_SWORD_01"; /* step 264 */
  if(d.contains("BEETLE"))return "ANIM_STAG_BEETLE_WALK_016|ANIM_STAG_BEETLE_WALK_01"; /* step 245: generator beetles wander */
  if(d.contains("BOY")||d.contains("GIRL")||d.contains("SISTER")||d.contains("BULLY")||d.contains("CHILD"))return run?"ANIM_VILLAGER_BOY_RUN|ANIM_VILLAGER_BOY_RUN_02":"ANIM_VILLAGER_BOY_WALK_NORMAL_01|ANIM_VILLAGER_BOY_WALK_HAPPY_01"; /* step 118: no ANIM_BIPED_BOY_01_* (hero clips: broken pose on Theresa, screenshot build/shots/theresa-walk-1.png) */
  if(d.contains("FEMALE")||d.contains("WOMAN"))return run?"ANIM_VILLAGER_FEMALE_WALK_FAST_01":"ANIM_VILLAGER_FEMALE_WALK_STANDARD_01";
  return run?"ANIM_VILLAGER_MALE_RUN_01":"ANIM_BIPED_GENERIC_MAN_WALK";}

 boolean walking(int actor){return walks.containsKey(actor);}
 boolean any(){return !walks.isEmpty();}
 /** Step 121: true while some walk still waits for its path plan (tests wait on this; plans finish on a background thread). */
 boolean planning(){for(Walk w:walks.values())if(!w.started)return true;return false;}

 /** Start (or redirect) a walk; onArrive runs once within stopAt metres of the target. */
 /** Step 327: with roundWalls only those cells round the target and the start count as free that can be seen from there (0.5 m above the ground), so nobody runs against a wall the target leans on. */
 boolean roundWalls;
 private float groundAt(float x,float y,float z){float g=scene.footHeight(x,y,z);return Float.isNaN(g)||Math.abs(g-z)>2.5f?z:g;}
 private int openCells(Planner p,int c,float x,float y,float z){int m=0;z=groundAt(x,y,z);for(int dj=-1;dj<=1;++dj)for(int di=-1;di<=1;++di){float cx=p.x0+(c%p.W+di+.5f)*C,cy=p.y0+(c/p.W+dj+.5f)*C;if(di==0&&dj==0||scene.segmentClear(x,y,z+0.6f,cx,cy,groundAt(cx,cy,z)+0.6f)>0.99f)m|=1<<((dj+1)*3+di+1);}return m;}
 void walkTo(int actor,float x,float y,float stopAt,boolean run,Runnable onArrive){
  if(!homes.containsKey(actor)){float[] p=scene.actorPosition(actor);homes.put(actor,new float[]{p[0],p[1]});}homeTimers.remove(actor);
  if(roundWalls){Walk o=walks.get(actor);if(o!=null&&o.stop==stopAt&&Math.hypot(o.tx-x,o.ty-y)<0.7)return;} /* step 328: the same goal, so the detour goes on */
  Walk w=new Walk();w.actor=actor;w.tx=x;w.ty=y;w.stop=stopAt;w.arrive=onArrive;w.run=run;w.clip=clipFor(scene.actorName(actor),run);
  float[] a=scene.actorPosition(actor);Planner pl=new Planner();pl.t0=System.nanoTime();pl.x0=(float)Math.floor((Math.min(a[0],x)-M)/C)*C;pl.y0=(float)Math.floor((Math.min(a[1],y)-M)/C)*C; /* step 119: on the global C lattice so cached cells line up */
  pl.W=(int)Math.ceil((Math.abs(a[0]-x)+2*M)/C);pl.H=(int)Math.ceil((Math.abs(a[1]-y)+2*M)/C);
  if(pl.W*pl.H<=150000){pl.g=new byte[pl.W*pl.H];pl.si=cellOf(pl,a[0],a[1]);pl.gi=cellOf(pl,x,y);w.pl=pl;if(roundWalls){pl.open=openCells(pl,pl.gi,x,y,a[2]);pl.openS=openCells(pl,pl.si,a[0],a[1],a[2]);}}else start(w,null);
  walks.put(actor,w);}

 /** Step 119: blockedGrid cells cached in 32x32 tiles keyed by global lattice index (value 2 = unknown). The whole cache is dropped
  * when NativeScene.collisionRevision changes (doors, broken barrels, sections). Only unknown spans of a row are queried. */
 private final Map<Long,byte[]> tiles=new HashMap<>();private long tilesRevision=Long.MIN_VALUE;int cacheHits,cacheMisses;
 private byte[] tile(long tx,long ty){long k=(tx<<32)^(ty&0xffffffffL);byte[] t=tiles.get(k);if(t==null){t=new byte[1024];java.util.Arrays.fill(t,(byte)2);tiles.put(k,t);}return t;}
 private void fillRow(Planner p,int j){long gy=Math.round(p.y0/C)+j,gx0=Math.round(p.x0/C);int i=0;
  while(i<p.W){byte[] t=tile(Math.floorDiv(gx0+i,32),Math.floorDiv(gy,32));int idx=(int)Math.floorMod(gy,32)*32+(int)Math.floorMod(gx0+i,32);
   if(t[idx]!=2){p.g[j*p.W+i]=t[idx];cacheHits++;i++;continue;}
   int e=i;while(e<p.W){byte[] te=tile(Math.floorDiv(gx0+e,32),Math.floorDiv(gy,32));if(te[(int)Math.floorMod(gy,32)*32+(int)Math.floorMod(gx0+e,32)]!=2)break;e++;}
   byte[] band=scene.blockedGrid(p.x0+i*C,p.y0+j*C,C,e-i,1,0.45f); /* step 119: 0.1 m margin over the 0.35 m walk radius */cacheMisses+=e-i;
   for(int k=0;k<band.length;++k){long gx=gx0+i+k;tile(Math.floorDiv(gx,32),Math.floorDiv(gy,32))[(int)Math.floorMod(gy,32)*32+(int)Math.floorMod(gx,32)]=band[k];p.g[j*p.W+i+k]=band[k];}
   i=e;}}

 private static int cellOf(Planner p,float x,float y){return Math.max(0,Math.min(p.W-1,(int)((x-p.x0)/C)))+p.W*Math.max(0,Math.min(p.H-1,(int)((y-p.y0)/C)));}

 /** Plan finished (path may be null = straight line with detours): start the walk clip and move. */
 private void start(Walk w,float[] path){w.path=path;w.started=true;w.pl=null;float speed=0;
  // Step 117: clipFor may list alternatives ("A|B|C"); the first whose root-motion speed is plausible (walk 0.9-2.5, run 2.5-6 m/s) wins.
  String chosen=null;float lo=w.run?2.5f:0.4f,hi=w.run?6f:2.5f; /* step 118: children's walk clips are ~0.5 m/s (their own pace) */StringBuilder tried=new StringBuilder();
  try(ParcelFileDescriptor g=ParcelFileDescriptor.open(graphics,ParcelFileDescriptor.MODE_READ_ONLY)){for(String c:w.clip.split(java.util.regex.Pattern.quote("|"))){float v;try{v=scene.actorLoop(g.getFd(),w.actor,c);}catch(RuntimeException e){tried.append(c).append("=fail ");continue;}
    tried.append(c).append('=').append(v).append(' ');if(chosen==null||(v>=lo&&v<=hi)){chosen=c;speed=v;}if(v>=lo&&v<=hi)break;}
   if(w.clip.contains("|"))android.util.Log.i("SlopPortWalk","npc clip pick "+chosen+" from "+tried);
   if(chosen!=null){scene.actorLoop(g.getFd(),w.actor,chosen);w.clip=chosen;}}catch(Exception e){android.util.Log.w("SlopPortWalk","walk clip "+w.clip+" failed: "+e);}
  if(!(speed>0.3f&&speed<8f))speed=w.run?3.5f:1.4f;w.speed=speed;
  if(startListener!=null){float[] a=scene.actorPosition(w.actor);float bx=path!=null&&path.length>0?path[0]:w.tx,by=path!=null&&path.length>0?path[1]:w.ty;float ex=bx-a[0],ey=by-a[1],el=(float)Math.hypot(ex,ey);
   if(el>0.1f){float k=Math.min(4f,el*0.6f)/el;startListener.started(w.actor,a[0]+ex*k,a[1]+ey*k);}}
  android.util.Log.i("SlopPortWalk","npc walk actor="+w.actor+" clip="+w.clip+" speed="+speed+" to "+w.tx+","+w.ty);}

 /** Fill grid rows of pending plans within the frame budget; hand complete grids to the solver; start walks whose plan is ready. */
 private void advancePlans(){long end=System.nanoTime()+(long)(FRAME_BUDGET_MS*1e6);
  boolean pending=false;for(Walk w:walks.values())if(w.pl!=null&&w.pl.row<w.pl.H){pending=true;break;}
  if(pending){long rev;try{rev=scene.collisionRevision();}catch(RuntimeException e){rev=Long.MIN_VALUE+1;}if(rev!=tilesRevision){if(!tiles.isEmpty())log("npc grid cache dropped (collision changed) tiles="+tiles.size());tiles.clear();tilesRevision=rev;}}
  for(Walk w:walks.values()){Planner p=w.pl;if(p==null)continue;
   if(p.ready){float[] r=p.result;if(r==null)noPath.merge(w.actor,1,Integer::sum);else noPath.remove(w.actor);log("npc path "+(r==null?"none":r.length==0?"straight":"waypoints="+r.length/2)+" actor="+w.actor+" cells="+p.W*p.H+" grid_ms="+p.gridNs/1000000+" cache_hits="+cacheHits+" misses="+cacheMisses+" total_ms="+(System.nanoTime()-p.t0)/1000000);start(w,r);continue;}
   if(p.row>=p.H)continue;
   try{while(p.row<p.H&&System.nanoTime()<end){int rows=Math.min(4,p.H-p.row);long t=System.nanoTime();
     for(int r=0;r<rows;++r)fillRow(p,p.row+r);p.row+=rows;p.gridNs+=System.nanoTime()-t;}}
   catch(RuntimeException e){log("npc path grid failed: "+e);start(w,null);continue;}
   if(p.row>=p.H){final Planner q=p;SOLVER.execute(()->{q.result=astar(q);q.ready=true;});}
   if(System.nanoTime()>=end)break;}}
 // (start() mutates w.pl only, never the walks map, so iterating walks.values() above is safe)

 /** Step 98: walk back to the spawn spot (remembered at the first walkTo) after delay seconds; no-op if the NPC never walked. */
 void goHome(int actor,float delay){if(homes.containsKey(actor)){homeTimers.put(actor,delay);android.util.Log.i("SlopPortWalk","npc home in "+delay+"s actor="+actor);}}
 float[] home(int actor){return homes.get(actor);}

 /** Step 99: probe directions turned +-35..160 deg from the goal (keeping the last successful side first) for a 2.5 m free leg. */
 private boolean pickDetour(Walk w,float[] p,float ux,float uy){int[] order=w.side<0?new int[]{-1,1}:new int[]{1,-1};
  for(int k=1;k<=6;++k){double a=Math.toRadians(10+25*k);for(int sg:order){double c=Math.cos(a*sg),sn=Math.sin(a*sg);float vx=(float)(ux*c-uy*sn),vy=(float)(ux*sn+uy*c);
    float[] m=scene.collideMove(p[0],p[1],p[2],p[0]+vx*2.5f,p[1]+vy*2.5f,0.35f);if(Math.hypot(m[0]-p[0],m[1]-p[1])>2.2f){w.dxp=m[0];w.dyp=m[1];w.side=sg;
     android.util.Log.i("SlopPortWalk","npc detour actor="+w.actor+" angle="+(int)Math.toDegrees(a*sg));return true;}}}
  return false;}

 /** Step 99/113: A* (8-neighbour, octile, no corner cutting) over the planner grid, string-pulled by grid line of sight. Waypoints
  * (x,y pairs, goal excluded), an empty array for a free straight line, or null when there is no path. Background thread. */
 private static float[] astar(Planner p){int W=p.W,H=p.H,si=p.si,gi=p.gi;byte[] g=p.g;g[si]=0;
  for(int dj=-1;dj<=1;++dj)for(int di=-1;di<=1;++di){int q=gi+di+dj*W,bit=1<<((dj+1)*3+di+1);if(q>=0&&q<g.length&&(p.open&bit)!=0)g[q]=0;q=si+di+dj*W;if(p.openS!=-1&&q>=0&&q<g.length&&(p.openS&bit)!=0)g[q]=0;} // goal 3x3 free: reach someone next to a wall
  if(los(g,W,si,gi))return new float[0];
  float[] cost=new float[W*H];java.util.Arrays.fill(cost,Float.MAX_VALUE);int[] from=new int[W*H];cost[si]=0;
  java.util.PriorityQueue<long[]> open=new java.util.PriorityQueue<>((u,v)->Long.compare(u[0],v[0]));open.add(new long[]{0,si});int gxI=gi%W,gyI=gi/W;boolean found=false;
  while(!open.isEmpty()){int c=(int)open.poll()[1];if(c==gi){found=true;break;}int ci=c%W,cj=c/W;
   for(int dj=-1;dj<=1;++dj)for(int di=-1;di<=1;++di){if(di==0&&dj==0)continue;int ni=ci+di,nj=cj+dj;if(ni<0||nj<0||ni>=W||nj>=H)continue;int n=ni+nj*W;if(g[n]!=0)continue;
    if(di!=0&&dj!=0&&(g[ci+di+cj*W]!=0||g[ci+(cj+dj)*W]!=0))continue;float nc=cost[c]+(di!=0&&dj!=0?1.4142f:1f);if(nc<cost[n]){cost[n]=nc;from[n]=c;
     int hx=Math.abs(ni-gxI),hy=Math.abs(nj-gyI);float hh=Math.max(hx,hy)+0.4142f*Math.min(hx,hy);open.add(new long[]{(long)((nc+hh)*1000),n});}}}
  if(!found)return null;
  List<Integer> cells=new ArrayList<>();for(int c=gi;c!=si;c=from[c])cells.add(0,c);cells.add(0,si);
  List<Integer> pulled=new ArrayList<>();int anchor=si;for(int k=1;k<cells.size();++k){if(!los(g,W,anchor,cells.get(k))){anchor=cells.get(k-1);pulled.add(anchor);}}
  float[] out=new float[pulled.size()*2];for(int k=0;k<pulled.size();++k){int c=pulled.get(k);out[k*2]=p.x0+(c%W+.5f)*C;out[k*2+1]=p.y0+(c/W+.5f)*C;}
  return out;}
 private static boolean los(byte[] g,int W,int a,int b){int x=a%W,y=a/W,x1=b%W,y1=b/W,dx=Math.abs(x1-x),dy=-Math.abs(y1-y),sx=x<x1?1:-1,sy=y<y1?1:-1,e=dx+dy;
  while(true){if(g[x+y*W]!=0)return false;if(x==x1&&y==y1)return true;int e2=2*e;if(e2>=dy){e+=dy;x+=sx;}if(e2<=dx){e+=dx;y+=sy;}}}
 private static void log(String m){android.util.Log.i("SlopPortWalk",m);}

 /** Step 114: local avoidance of the hero and other actors (not pathfinding). Obstacles within 1.6 m ahead push the heading
  * sideways (away from them, keeping the side once chosen); an obstacle closer than 0.7 m straight ahead makes the NPC wait
  * (speed factor 0) — the stuck timers do not count waiting. Obstacles within 1.2 m of the walk's goal are ignored, so an NPC
  * can still walk up to the person it is heading for. Returns {ux,uy,speedFactor}. */
 private float[] others;private float heroX=Float.NaN,heroY=Float.NaN;
 void setHero(float x,float y){heroX=x;heroY=y;}
 /** Test hook (block_test): told where an NPC will be ~4 m after it starts walking. */
 interface StartListener{void started(int actor,float x,float y);}
 StartListener startListener;
 private float[] avoid(Walk w,float[] p,float ux,float uy){float lx=0,ly=0;float speed=1f;int n=others==null?0:others.length/2;
  for(int k=-1;k<n;++k){if(k==w.actor)continue;float ox=k<0?heroX:others[k*2],oy=k<0?heroY:others[k*2+1];if(Float.isNaN(ox))continue;
   if(Math.hypot(ox-w.tx,oy-w.ty)<1.2f)continue;float rx=ox-p[0],ry=oy-p[1],r=(float)Math.hypot(rx,ry);if(r>1.6f||r<1e-3f)continue;
   float ahead=(rx*ux+ry*uy)/r;if(ahead<0.2f)continue;float side=rx*uy-ry*ux; // >0: obstacle on the right
   int sg=w.dodge!=0?w.dodge:(side>0?1:-1);if(w.dodge==0)log("npc dodge actor="+w.actor+" around "+(k<0?"hero":"actor "+k)+" r="+r+(sg>0?" left":" right"));w.dodge=sg;float push=(1.6f-r)/1.6f*1.8f;lx+=-uy*sg*push;ly+=ux*sg*push; // left normal = (-uy,ux)
   if(r<0.7f&&ahead>0.85f)speed=w.waitLog>60?0.6f:0f;}
  if(lx==0&&ly==0){w.dodge=0;w.waitLog=0;return new float[]{ux,uy,1f};}
  float vx=ux+lx,vy=uy+ly,vl=(float)Math.hypot(vx,vy);if(speed<1f&&w.waitLog++%60==0)log("npc yield actor="+w.actor);
  return new float[]{vx/vl,vy/vl,speed};}

 void stop(int actor){Walk w=walks.remove(actor);if(w!=null)scene.actorLoop(-1,actor,"");}

 /** Per frame. */
 void tick(float dt){if(!homeTimers.isEmpty()){List<Integer> due=new ArrayList<>();for(Map.Entry<Integer,Float> e:homeTimers.entrySet()){float t=e.getValue()-dt;if(t<=0&&!walks.containsKey(e.getKey()))due.add(e.getKey());else e.setValue(t);}
   for(int a:due){homeTimers.remove(a);float[] h=homes.get(a);walkTo(a,h[0],h[1],0.3f,false,()->android.util.Log.i("SlopPortWalk","npc home actor="+a));}}
  if(walks.isEmpty())return;advancePlans();List<Walk> done=new ArrayList<>();
  others=null;try{others=scene.actorPositions();}catch(RuntimeException e){}
  for(Walk w:walks.values()){if(!w.started)continue;float[] p=scene.actorPosition(w.actor);float dx=w.tx-p[0],dy=w.ty-p[1],d=(float)Math.hypot(dx,dy);
   if(w.path!=null&&w.wp<w.path.length/2&&d>w.stop+0.05f){float ax=w.path[w.wp*2]-p[0],ay=w.path[w.wp*2+1]-p[1],ad=(float)Math.hypot(ax,ay);
    if(ad<0.4f){w.wp++;continue;}float step=Math.min(w.speed*dt,ad);float[] u=avoid(w,p,ax/ad,ay/ad);ax=u[0];ay=u[1];ad=1f;step*=u[2];float[] m=scene.collideMove(p[0],p[1],p[2],p[0]+ax*step,p[1]+ay*step,0.35f);
    if(step>0&&Math.hypot(m[0]-p[0],m[1]-p[1])<step*0.2f){w.stuckTotal+=dt;if(w.stuckTotal>4f){android.util.Log.i("SlopPortWalk","npc path blocked actor="+w.actor+" wp="+w.wp+", direct");w.path=null;}}
    float z=scene.footHeight(m[0],m[1],p[2]);if(Float.isNaN(z))z=p[2];scene.moveActor(w.actor,m[0],m[1],z,ax,ay);continue;}
   if(w.detour){float ex=w.dxp-p[0],ey=w.dyp-p[1],ed=(float)Math.hypot(ex,ey);if(ed<0.3f)w.detour=false;else if(d>w.stop+0.05f){float step=Math.min(w.speed*dt,ed);float[] u=avoid(w,p,ex/ed,ey/ed);ex=u[0];ey=u[1];step*=u[2];float[] m=scene.collideMove(p[0],p[1],p[2],p[0]+ex*step,p[1]+ey*step,0.35f);
     if(step>0&&Math.hypot(m[0]-p[0],m[1]-p[1])<step*0.2f){w.detour=false;}else{float z=scene.footHeight(m[0],m[1],p[2]);if(Float.isNaN(z))z=p[2];scene.moveActor(w.actor,m[0],m[1],z,ex,ey);continue;}}}
   if(d<=w.stop+0.05f){done.add(w);continue;}w.logT+=dt;if(w.logT>3f){w.logT=0;android.util.Log.i("SlopPortWalk","npc walking actor="+w.actor+" at "+p[0]+","+p[1]+" left="+d);}float step=Math.min(w.speed*dt,d-w.stop);float[] u=avoid(w,p,dx/d,dy/d);step*=u[2];float nx=p[0]+u[0]*step,ny=p[1]+u[1]*step;float[] m=scene.collideMove(p[0],p[1],p[2],nx,ny,0.35f);float moved=(float)Math.hypot(m[0]-p[0],m[1]-p[1]);
   if(step>0&&moved<step*0.2f){w.stuck+=dt;w.stuckTotal+=dt;if(w.stuckTotal>12f){android.util.Log.i("SlopPortWalk","npc blocked actor="+w.actor+" at "+p[0]+","+p[1]+" left="+d);done.add(w);continue;}
    if(w.stuck>0.5f){w.stuck=0;w.detour=pickDetour(w,p,dx/d,dy/d);}}else w.stuck=0;nx=m[0];ny=m[1];float z=scene.footHeight(nx,ny,p[2]);if(Float.isNaN(z))z=p[2];
   scene.moveActor(w.actor,nx,ny,z,dx,dy);}
  for(Walk w:done){if(walks.get(w.actor)!=w)continue;walks.remove(w.actor);scene.actorLoop(-1,w.actor,"");android.util.Log.i("SlopPortWalk","npc arrived actor="+w.actor);if(w.arrive!=null)w.arrive.run();}}
}
