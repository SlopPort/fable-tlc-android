package org.slopport.fable;
/** CPU session lifetime is synchronized; surface/draw must run on the GL thread. */
public final class NativeScene implements AutoCloseable {
 static {System.loadLibrary("slopport");}
 /** CPU reflection-coordinate preparation for two retail row-major affine matrices. */
 public static native float[] sphereCoordinates(float[] matrices);
 public static native float[] sphereCoordinatesColumnMajor(float[] matrices);
 /** Retail selector for feature/runtime-flag pairs; mode does not imply GPU support. */
 public static native int[] materialModes(int[] pairs);
 private long handle=create();
 private static native long create();
 private static native void surface(long h);
 private static native void reset(long h);
 private static native double[] draw(long h,long now,boolean animated);
 private static native void destroy(long h);
 private static native void loadTerrain(long h,byte[] source);
 private static native void loadMesh(long h,int fd,String name);
 private static native String loadPlacedObject(long h,int wadFd,int namesFd,int gameFd,int graphicsFd,byte[] world,String level,String uid,String bank,float appearance);
 /** Explicit diagnostic selection and appearance scale; does not activate a section. */
 public synchronized String loadPlacedObject(int wadFd,int namesFd,int gameFd,int graphicsFd,byte[] world,String level,String uid,String bank,float appearance){requireOpen();return loadPlacedObject(handle,wadFd,namesFd,gameFd,graphicsFd,world,level,uid,bank,appearance);}

 private static native String loadPlacedMap(long h,int wadFd,int namesFd,int gameFd,int graphicsFd,byte[] world,String level,String uid,String bank,float appearance);
 /** Load selected original map terrain and one explicit UID in the same scene. */
 public synchronized String loadPlacedMap(int wadFd,int namesFd,int gameFd,int graphicsFd,byte[] world,String level,String uid,String bank,float appearance){requireOpen();return loadPlacedMap(handle,wadFd,namesFd,gameFd,graphicsFd,world,level,uid,bank,appearance);}
 private static native void setPlacedObjectVisible(long h,boolean visible);
 public synchronized void setPlacedObjectVisible(boolean visible){requireOpen();setPlacedObjectVisible(handle,visible);}
 private static native String loadPlacedBatch(long h,int wadFd,int namesFd,int gameFd,int graphicsFd,byte[] world,String level,String[] uids,String bank,float appearance);
 public synchronized String loadPlacedBatch(int wadFd,int namesFd,int gameFd,int graphicsFd,byte[] world,String level,String[] uids,String bank,float appearance){requireOpen();return loadPlacedBatch(handle,wadFd,namesFd,gameFd,graphicsFd,world,level,uids,bank,appearance);}
 private static native void setBatchCamera(long h,boolean enabled,float ex,float ey,float ez,float tx,float ty,float tz,float far);
 /** World-space camera for batch scenes; disabled = automatic whole-map framing. far<=0 keeps the automatic far plane. */
 public synchronized void setBatchCamera(boolean enabled,float ex,float ey,float ez,float tx,float ty,float tz,float far){requireOpen();setBatchCamera(handle,enabled,ex,ey,ez,tx,ty,tz,far);}
 private static native String loadBatchMaterials(long h,int texturesFd,int maxDimension);
 /** Diffuse textures (textures.big) for the loaded batch; each texture once, largest mip <= maxDimension. Returns JSON report. */
 public synchronized String loadBatchMaterials(int texturesFd,int maxDimension){requireOpen();return loadBatchMaterials(handle,texturesFd,maxDimension);}
 private static native boolean blockedHere(long h,float x,float y,float feet,float radius);
 public synchronized boolean blockedHere(float x,float y,float feet,float radius){requireOpen();return blockedHere(handle,x,y,feet,radius);}
 private static native String wallCrossed(long h,float ax,float ay,float bx,float by,float feet);public synchronized String wallCrossed(float ax,float ay,float bx,float by,float feet){requireOpen();return wallCrossed(handle,ax,ay,bx,by,feet);} /* step 439 */
 private static native float[] collideMove(long h,float x,float y,float feet,float nx,float ny,float radius);
 /** Slide-collide a move (x,y)->(nx,ny) against placed object boxes; returns allowed {x,y}. */
 public synchronized float[] collideMove(float x,float y,float feet,float nx,float ny,float radius){requireOpen();return collideMove(handle,x,y,feet,nx,ny,radius);}
 private static native long collisionRevision(long h);
 /** Step 119: changes whenever door/barrel/section collision changes. */
 public synchronized long collisionRevision(){requireOpen();return collisionRevision(handle);}
 private static native byte[] blockedGrid(long h,float x0,float y0,float cell,int w,int hgt,float radius);
 /** Step 99: 1 = blocked cell (see scene-jni.cpp blockedGrid). */
 public synchronized byte[] blockedGrid(float x0,float y0,float cell,int w,int hgt,float radius){requireOpen();return blockedGrid(handle,x0,y0,cell,w,hgt,radius);}
 private static native float groundHeight(long h,float x,float y);
 /** Original alternating-triangle height at world x,y; NaN outside loaded maps. */
 public synchronized float groundHeight(float x,float y){requireOpen();return groundHeight(handle,x,y);}
 private static native float[] groundNormal(long h,float x,float y);
 /** Original valid-cell normal; three NaNs outside loaded cells (upper edges exclusive). */
 public synchronized float[] groundNormal(float x,float y){requireOpen();return groundNormal(handle,x,y);}
 private static native int groundCellFlags(long h,float x,float y);
 private static native boolean standOk(long h,float x,float y,float feet);
 private static native float[] reach(long h,float x,float y,float z,float[] targets,float radius,boolean useFlag,boolean doorsOpen);
 /** Step 439 bug hunt, see scene-jni.cpp reach. */
 public synchronized float[] reach(float x,float y,float z,float[] targets,float radius,boolean useFlag,boolean doorsOpen){requireOpen();return reach(handle,x,y,z,targets,radius,useFlag,doorsOpen);}
 /** Step 439: walkable LEV cell or an object floor above a forbidden one. */
 public synchronized boolean standOk(float x,float y,float feet){requireOpen();return standOk(handle,x,y,feet);}
 /** Step 439: feet height of a creature now at height z: terrain, but the object floor (pier, bridge) over ground where nobody may walk. */
 public synchronized float footHeight(float x,float y,float z){int f=groundCellFlags(x,y);if(f<0||(f&2)!=0||Float.isNaN(z))return groundHeight(x,y);return surfaceHeight(x,y,z);}
 /** Step 439: height for a new or moved body without a known height: the deck up to 8 m above forbidden ground, else the terrain. */
 public synchronized float spawnHeight(float x,float y){float g=groundHeight(x,y);if(Float.isNaN(g))return g;return footHeight(x,y,g+8f);}
 /** Runtime cell bits1..4 for loaded version7 cells; -1 when unavailable. */
 public synchronized int groundCellFlags(float x,float y){requireOpen();return groundCellFlags(handle,x,y);}
 private static native float loadedTerrainWaterHeight(long h,float x,float y);
 /** Original additional-height category on loaded map snapshots; NaN if required data are unavailable. */
 public synchronized float loadedTerrainWaterHeight(float x,float y){requireOpen();return loadedTerrainWaterHeight(handle,x,y);}
 private static native float[] loadedTerrainSurface(long h,float[] start,float[] end,boolean includeWater);
 /** [status, pointXYZ, normalXYZ]: 1 correction, 0 clear, -1 required data unavailable; vectors NaN unless status1. */
 public synchronized float[] loadedTerrainSurface(float[] start,float[] end,boolean includeWater){requireOpen();if(start==null||end==null||start.length!=3||end.length!=3)throw new IllegalArgumentException("Surface requires3D points");return loadedTerrainSurface(handle,start,end,includeWater);}
 private static native float[] loadedTerrainBoundary(long h,float[] start,float[] end,boolean bit3);
 /** Loaded snapshot only: [status, pointXYZ, normalXYZ]; status -1 unavailable,0 clear,1 correction. */
 public synchronized float[] loadedTerrainBoundary(float[] start,float[] end,boolean bit3){requireOpen();if(start==null||end==null||start.length!=3||end.length!=3)throw new IllegalArgumentException("Boundary requires3D points");return loadedTerrainBoundary(handle,start,end,bit3);}
 private static native void setBatchCulling(long h,boolean enabled);
 /** Step 148: animation names in graphics.big MBANK_ALLMESHES starting with prefix (sorted). */
 public static native String[] animationNames(int graphicsFd,String prefix);
 private static native int removeRuntimeActors(long h,String prefix);
 public synchronized int removeRuntimeActors(String prefix){requireOpen();return removeRuntimeActors(handle,prefix);}
 private static native void setCreatureTemplates(long h,String list);
 private static native void setCreatureWeapons(long h,String list); /* step 269 */
 private static native void setHeroWeaponShown(long h,boolean on); /* step 274 */
 private static native void setHeroBow(long h,boolean on);private static native void fireArrow(long h,float x0,float y0,float z0,float x1,float y1,float z1,float sec); /* step 295 */
 private static native void setHeroBase(long h,int clip,float time);public synchronized void setHeroBase(int clip,float time){requireOpen();setHeroBase(handle,clip,time);}
 private static native void setBoltTexture(long h,int[] argb,int w,int ht);private static native void setBolts(long h,float[] segments,boolean leftHand); /* step 296 */
 public synchronized void setBoltTexture(int[] argb,int w,int ht){requireOpen();setBoltTexture(handle,argb,w,ht);}
 /** 6 floats per bolt (start, end); the first start is replaced by the hero's hand; null = none. */public synchronized void setBolts(float[] s,boolean leftHand){requireOpen();setBolts(handle,s,leftHand);}
 private static native void setHeroLegs(long h,int clip,float time,float weight,boolean arrow);/** Step 298: legs from another clip under the current pose (weight 0..1) and the arrow on the bow string. */public synchronized void setHeroLegs(int clip,float time,float weight,boolean arrow){requireOpen();setHeroLegs(handle,clip,time,weight,arrow);}
 private static native void setGlows(long h,float[] glows,boolean leftHand);/** Step 297: 7 floats per additive sprite (x, y, z, radius, tile 0..7 or 100+tile = relative to the casting hand, brightness, angle); null = none. */public synchronized void setGlows(float[] g,boolean leftHand){requireOpen();setGlows(handle,g,leftHand);}
 public synchronized void setHeroBow(boolean on){requireOpen();setHeroBow(handle,on);}
 public synchronized void fireArrow(float x0,float y0,float z0,float x1,float y1,float z1,float sec){requireOpen();fireArrow(handle,x0,y0,z0,x1,y1,z1,sec);}
 private static native void fireProjectile(long h,float x0,float y0,float z0,float x1,float y1,float z1,float sec); /* step 278 */
 public synchronized void fireProjectile(float x0,float y0,float z0,float x1,float y1,float z1,float sec){requireOpen();fireProjectile(handle,x0,y0,z0,x1,y1,z1,sec);}
 public synchronized void setHeroWeaponShown(boolean on){requireOpen();setHeroWeaponShown(handle,on);}
 public synchronized void setCreatureWeapons(String list){requireOpen();setCreatureWeapons(handle,list);}
 /** Step 141: ';'-separated creature definitions to load as limbo appearance templates (call before loadCreatures). */
 public synchronized void setCreatureTemplates(String list){requireOpen();setCreatureTemplates(handle,list);}
 private static native void setFadeCulling(long h,boolean enabled);
 /** Step 137: cull objects beyond their definition RenderFadeDistance (walk only; changes the image). */
 public synchronized void setFadeCulling(boolean enabled){requireOpen();setFadeCulling(handle,enabled);}
 /** Per-instance bounding-sphere frustum culling (default on). */
 public synchronized void setBatchCulling(boolean enabled){requireOpen();setBatchCulling(handle,enabled);}
 private static native void setFog(long h,float start,float end);
 public synchronized void setFog(float start,float end){requireOpen();setFog(handle,start,end);}
 /** Every oriented OBJECT of the map that resolves in the given bank, plus terrain; unresolved records are reported in "skipped". */
 private static native String loadPlacedPopulation(long h,int wadFd,int namesFd,int gameFd,int graphicsFd,byte[] world,String level,String bank,float appearance);
 public synchronized String loadPlacedPopulation(int wadFd,int namesFd,int gameFd,int graphicsFd,byte[] world,String level,String bank,float appearance){requireOpen();return loadPlacedPopulation(handle,wadFd,namesFd,gameFd,graphicsFd,world,level,bank,appearance);}
 private static native void loadMaterials(long h,int textureFd);
 private static native byte[] materialPixels(long h,int textureId);
 private static native int[] probeEnvironmentShader(long h);
 /** Controlled original ENV comparison; current GL thread only. */
 public synchronized int[] probeEnvironmentShader(){requireOpen();return probeEnvironmentShader(handle);}
 private static native int[] probeBumpShader(long h);
 /** Controlled pixel-stage comparison only; owning GL thread required. */
 public synchronized int[] probeBumpShader(){requireOpen();return probeBumpShader(handle);}
 private static native int[] probeMaterialShader(long h);
 private static native void reverseCamera(long h,boolean reverse);
 public synchronized void reverseCamera(boolean reverse){requireOpen();reverseCamera(handle,reverse);}
 private static native void setLightingColumn(long h,int column);
 /** Explicit preview column, not world time/theme selection. */
 public synchronized void setLightingColumn(int column){requireOpen();setLightingColumn(handle,column);}
 private static native void loadLighting(long h,int namesFd,int gameFd,String filename,byte[] tga);
 private static native int[] lightingState(long h);
 private static native float[] lightingRow(long h,int kind);
 public synchronized void loadLighting(int namesFd,int gameFd,String filename,byte[] tga){requireOpen();loadLighting(handle,namesFd,gameFd,filename,tga);}
 public synchronized int[] lightingState(){requireOpen();return lightingState(handle);}
 public synchronized float[] lightingRow(int kind){requireOpen();return lightingRow(handle,kind);}
 private static native int[] loadEnginePolicy(long h,int namesFd,int gameFd);
 private static native int[] enginePolicy(long h);
 public synchronized int[] loadEnginePolicy(int namesFd,int gameFd){requireOpen();return loadEnginePolicy(handle,namesFd,gameFd);}
 public synchronized int[] enginePolicy(){requireOpen();return enginePolicy(handle);}
 private static native void setDrawAlpha(long h,int alpha);
 public synchronized void setDrawAlpha(int alpha){requireOpen();setDrawAlpha(handle,alpha);}
 private static native byte[] probeMaterialGrid(long h);
 /** Controlled full alpha grid; current GL thread only, outside profiling. */
 public synchronized byte[] probeMaterialGrid(){requireOpen();return probeMaterialGrid(handle);}
 private void requireOpen(){if(handle==0)throw new IllegalStateException("Scene closed");}
 public synchronized void surface(){requireOpen();surface(handle);}
 public synchronized void resetClock(){requireOpen();reset(handle);}
 public synchronized void loadTerrain(byte[] bytes){requireOpen();loadTerrain(handle,bytes);}
 public synchronized void loadMesh(int fd,String name){requireOpen();loadMesh(handle,fd,name);}
 public synchronized void loadMaterials(int fd){requireOpen();loadMaterials(handle,fd);}
 /** Explicit diagnostic copy of one loaded RGBA image; never called by the frame loop. */
 public synchronized byte[] materialPixels(int id){requireOpen();return materialPixels(handle,id);}
 /** Controlled UV/cutout readback using the production shader; GL thread only. */
 public synchronized int[] probeMaterialShader(){requireOpen();return probeMaterialShader(handle);}
 /** ticks, X, context generations, draws, draw calls/frame, triangles/frame, VBO bytes, dropped ticks. */
 public synchronized double[] draw(long now,boolean animated){requireOpen();return draw(handle,now,animated);}
 @Override public synchronized void close(){if(handle!=0){destroy(handle);handle=0;}}
 // Claude 2026-11-28: hero mesh (bind pose) + pose.
 private static native String loadHero(long h,int fd,String name);
 private static native void setHero(long h,boolean visible,float x,float y,float z,float yaw);
 public synchronized String loadHero(int fd,String name){requireOpen();return loadHero(handle,fd,name);}
 private static native String loadDebris(long h,int fd,String name);
 /** Step 121: debris mesh for broken barrels (after the population, before loadBatchMaterials). */
 public synchronized String loadDebris(int fd,String name){requireOpen();return loadDebris(handle,fd,name);}
 public synchronized void setHero(boolean visible,float x,float y,float z,float yaw){requireOpen();setHero(handle,visible,x,y,z,yaw);}
 private static native void setSky(long h,float r,float g,float b);
 public synchronized void setSky(float r,float g,float b){requireOpen();setSky(handle,r,g,b);} // Claude 2026-11-28: clear + fog colour
 // Claude 2026-11-28: hero animation clips (CPU skinning).
 private static native String loadHeroAnimation(long h,int fd,String name);
 private static native void setHeroAnimation(long h,int clip,float time);
 public synchronized String loadHeroAnimation(int fd,String name){requireOpen();return loadHeroAnimation(handle,fd,name);}
 public synchronized void setHeroAnimation(int clip,float time){requireOpen();setHeroAnimation(handle,clip,time);}
 // Claude 2026-11-28: time-of-day world lighting.
 private static native String loadWorldLighting(long h,int namesFd,int gameFd,byte[] tga,String themeSet);
 private static native void setWorldHour(long h,float hour);
 private static native float[] worldLightSample(long h);
 public synchronized float[] worldLightSample(){requireOpen();return worldLightSample(handle);}
 private static native float worldHour(long h);
 private static native String worldLightingTheme(long h);
 private static native void selectWorldLighting(long h,String theme);
 public synchronized float worldHour(){requireOpen();return worldHour(handle);}
 public synchronized String worldLightingTheme(){requireOpen();return worldLightingTheme(handle);}
 public synchronized void selectWorldLighting(String theme){requireOpen();selectWorldLighting(handle,theme);}

 public synchronized String loadWorldLighting(int namesFd,int gameFd,byte[] tga,String themeSet){requireOpen();return loadWorldLighting(handle,namesFd,gameFd,tga,themeSet);}
 public synchronized void setWorldHour(float hour){requireOpen();setWorldHour(handle,hour);}
 private static native void setHeroBlend(long h,int from,float time,float fade);
 public synchronized void setHeroBlend(int from,float time,float fade){requireOpen();setHeroBlend(handle,from,time,fade);} // Claude 2026-11-28: clip crossfade
 private static native int nearestActor(long h,float x,float y,float maxDist);
 public synchronized int nearestActor(float x,float y,float maxDist){requireOpen();return nearestActor(handle,x,y,maxDist);} // Claude 2026-11-29: step 28 NPC interaction
 private static native String actorName(long h,int i);
 public synchronized String actorName(int i){requireOpen();return actorName(handle,i);}
 private static native float[] weaponShotPoint(long h,int i); /* step 290: world bolt origin or null */
 public synchronized float[] weaponShotPoint(int i){requireOpen();return weaponShotPoint(handle,i);}
 private static native float[] actorPosition(long h,int i);
 public synchronized float[] actorPosition(int i){requireOpen();return actorPosition(handle,i);}
 private static native float[] actorPositions(long h);
 /** Step 114: x,y pairs of all actor spawns (NaN when hidden). */
 public synchronized float[] actorPositions(){requireOpen();return actorPositions(handle);}
 private static native void faceActor(long h,int i,float x,float y);
 private static native void moveActor(long h,int i,float x,float y,float z,float fx,float fy);
 private static native float actorLoop(long h,int graphicsFd,int actor,String clip);
 /** Claude 2026-12-05 (step 97): place an NPC at (x,y,z) facing direction (fx,fy). */
 public synchronized void moveActor(int i,float x,float y,float z,float fx,float fy){requireOpen();moveActor(handle,i,x,y,z,fx,fy);}
 /** Claude 2026-12-05 (step 97): looping clip instead of idle ("" stops); returns its root-motion speed in m/s. */
 public synchronized float actorLoop(int graphicsFd,int actor,String clip){requireOpen();return actorLoop(handle,graphicsFd,actor,clip);}
 public synchronized void faceActor(int i,float x,float y){requireOpen();faceActor(handle,i,x,y);}
 // Claude 2026-11-30: step 32 game text (text.big)
 private static native String loadTextBank(long h,int fd);
 public synchronized String loadTextBank(int fd){requireOpen();return loadTextBank(handle,fd);}
 private static native Object[] textLines(long h,String name);
 /** Lines of a text line or group: {speaker, text}. */
 public synchronized String[][] textLines(String name){requireOpen();Object[] raw=textLines(handle,name);String[][] out=new String[raw.length][];for(int i=0;i<raw.length;i++){String v=new String((byte[])raw[i],java.nio.charset.StandardCharsets.UTF_8);int t=v.indexOf('\t'),u=v.indexOf('\t',t+1);out[i]=new String[]{v.substring(t+1,u),v.substring(u+1),v.substring(0,t)};}return out;} // {speaker, text, entry name}
 // Claude 2026-11-30: step 38 terrain theme under a point ("" if none)
 private static native String groundTheme(long h,float x,float y);
 public synchronized String groundTheme(float x,float y){requireOpen();return groundTheme(handle,x,y);}
 // Claude 2026-11-30: step 37 sound-effect banks (.lug)
 private static native int openSoundBank(long h,int fd);
 public synchronized int openSoundBank(int fd){requireOpen();return openSoundBank(handle,fd);}
 private static native short[] soundClip(long h,int slot,int id);
 /** Interleaved PCM16, prefixed by {channels, rate/10}. */
 public synchronized short[] soundClip(int slot,int id){requireOpen();return soundClip(handle,slot,id);}
 private static native int[] soundTag(long h,int slot,String tag);
 public synchronized int[] soundTag(int slot,String tag){requireOpen();return soundTag(handle,slot,tag);}
 // Claude 2026-11-30: step 34 lipsync
 private static native String loadLipsync(long h,int dialogueFd,int graphicsFd);
 public synchronized String loadLipsync(int dialogueFd,int graphicsFd){requireOpen();return loadLipsync(handle,dialogueFd,graphicsFd);}
 private static native float speakActor(long h,int actor,String line);
 /** Starts the NPC's mouth animation for a text line; returns seconds (0 = no lipsync). */
 public synchronized float speakActor(int actor,String line){requireOpen();return speakActor(handle,actor,line);}
 // Claude 2026-11-30: step 33 voice-over
 private static native String loadVoices(long h,byte[] snds,int lutFd);
 public synchronized String loadVoices(byte[] snds,int lutFd){requireOpen();return loadVoices(handle,snds,lutFd);}
 private static native String loadHeroMorph(long h,int texturesFd);private static native void setHeroMorph(long h,float[] weights,float halo);private static native void setActorHeadless(long h,int actor,boolean on);private static native void setFlyingHeads(long h,float[] matrices);
 /** Step 316. */public synchronized void setActorHeadless(int actor,boolean on){requireOpen();setActorHeadless(handle,actor,on);}/** Step 316: 12 numbers (3 rows of 4, metres) per severed head. */public synchronized void setFlyingHeads(float[] matrices){requireOpen();setFlyingHeads(handle,matrices);}
 private static native void setHeroShape(long h,String[] bones,float[] scales);
 /** Step 315: scale (x,y,z) per bone of the hero. */public synchronized void setHeroShape(String[] bones,float[] scales){requireOpen();setHeroShape(handle,bones,scales);}
 /** Step 313: skin layers for good and evil (after loadBatchMaterials). */public synchronized String loadHeroMorph(int texturesFd){requireOpen();return loadHeroMorph(handle,texturesFd);}
 /** Step 314: weight of every layer kind (12, null = leave the skin), halo opacity. */public synchronized void setHeroMorph(float[] weights,float halo){requireOpen();setHeroMorph(handle,weights,halo);}
 private static native String loadShield(long h,int fd,String name);private static native void setShield(long h,int kind,float opacity,float turn);
 /** Step 301: shield meshes (0..3 in load order), loaded like the debris. */public synchronized String loadShield(int fd,String name){requireOpen();return loadShield(handle,fd,name);}
 /** Step 301: shield round the hero, kind -1 = none. */public synchronized void setShield(int kind,float opacity,float turn){requireOpen();setShield(handle,kind,opacity,turn);}
 private static native void setWorldSlow(long h,float by);/** Step 307: the clock of everything but the hero runs 1/by as fast. */public synchronized void setWorldSlow(float by){requireOpen();setWorldSlow(handle,by);}
 private static native void setSaturation(long h,float k);/** Step 307: colour of the whole picture, 1 = normal, 0 = grey. */public synchronized void setSaturation(float k){requireOpen();setSaturation(handle,k);}
 private static native void setHeroTint(long h,float other);/** Step 306: green and blue light factor of the hero, 1 = normal, 0 = pure red. */public synchronized void setHeroTint(float other){requireOpen();setHeroTint(handle,other);}
 private static native void setActorTint(long h,int actor,float light);/** Step 300: light factor of one creature, 0 = black, 1 = normal. */public synchronized void setActorTint(int actor,float light){requireOpen();setActorTint(handle,actor,light);}
 private static native void setActorAlpha(long h,int actor,float light);/** Step 300: light factor of one creature, 0 = black, 1 = normal. */public synchronized void setActorAlpha(int actor,float light){requireOpen();setActorAlpha(handle,actor,light);}
 private static native void setActorHidden(long h,int actor,boolean hidden);
 private static native String addMeshLike(long h,int fd,String mesh,String definition);
 public synchronized String addMeshLike(int fd,String mesh,String definition){requireOpen();return addMeshLike(handle,fd,mesh,definition);}
 private static native float[] markerPositions(long h,String name);
 public synchronized float[] markerPositions(String name){requireOpen();return markerPositions(handle,name);}
 private static native void setNoCull(long h,boolean v);
 public synchronized void setNoCull(boolean v){requireOpen();setNoCull(handle,v);}
 private static native String addHeroPart(long h,int fd,String name);
 public synchronized String addHeroPart(int fd,String name){requireOpen();return addHeroPart(handle,fd,name);}
 private static native String breakInstance(long h,float x,float y,float range,String definition);
 /** Claude 2026-11-30 (step 43): hide an NPC spawn (not drawn, not talkable). */
 public synchronized void setActorHidden(int actor,boolean hidden){requireOpen();setActorHidden(handle,actor,hidden);}
 /** Claude 2026-11-30 (step 43): hide the closest placed object with this DefinitionType within range; "index\tmesh" or "". */
 public synchronized String breakInstance(float x,float y,float range,String definition){requireOpen();return breakInstance(handle,x,y,range,definition);}
 private static native float[] doorPose(long h,int actor);
 public synchronized float[] doorPose(int actor){requireOpen();return doorPose(handle,actor);}
 private static native boolean markerWithinRadius(long h,String script,float x,float y,float z,float radius);
 public synchronized boolean markerWithinRadius(String script,float x,float y,float z,float radius){requireOpen();return markerWithinRadius(handle,script,x,y,z,radius);}
 /** Creates geometry from a loaded appearance; does not execute the full cutscene Create verb. */
 private static native int spawnLoadedCreature(long h,String definition,String marker,String script,String section);
 public synchronized int spawnLoadedCreature(String definition,String marker,String script,String section){requireOpen();return spawnLoadedCreature(handle,definition,marker,script,section);}
 private static native float[] markerPosition(long h,String script);
 public synchronized float[] markerPosition(String script){requireOpen();return markerPosition(handle,script);}
 private static native int[] sectionPopulation(long h,String section);
 public synchronized int[] sectionPopulation(String section){requireOpen();return sectionPopulation(handle,section);}
 private static native void setCreatureSections(long h,String[] sections);
 private static native boolean actorActive(long h,int actor);
 /** Selects TNG sections for NPCs, static objects and doors. */
 public synchronized void setWorldSections(String[] sections){requireOpen();setCreatureSections(handle,sections);}
 public synchronized void setCreatureSections(String[] sections){setWorldSections(sections);}
 public synchronized boolean actorActive(int actor){requireOpen();return actorActive(handle,actor);}
 private static native String[] creatureSections(long h);
 public synchronized String[] worldSections(){requireOpen();return creatureSections(handle);}
 public synchronized String[] creatureSections(){return worldSections();}
 public synchronized void restoreWorld(String[] barrels,String[] doors,String[] sections){requireOpen();restoreWorld(handle,barrels,doors,sections,Float.NaN,null,null,null,null,null);}
 private static native String[] openDoors(long h);
 private static native void restoreWorld(long h,String[] barrels,String[] doors,String[] sections,float hour,String theme,String[] fields,float[] models,boolean[] hidden,NativeCreatureState creatures);
 private static native NativeCreatureState creatureState(long h);
 public synchronized NativeCreatureState creatureState(){requireOpen();return creatureState(handle);}
 public synchronized void restoreWorld(String[] barrels,String[] doors,String[] sections,float hour,String theme,NativeRuntimeActors actors,NativeCreatureState creatures){requireOpen();restoreWorld(handle,barrels,doors,sections,hour,theme,actors==null?null:actors.fields,actors==null?null:actors.models,actors==null?null:actors.hidden,creatures);}
 private static native NativeRuntimeActors runtimeActors(long h);
 private static native long runtimeActorRevision(long h);
 public synchronized NativeRuntimeActors runtimeActors(){requireOpen();return runtimeActors(handle);}
 public synchronized long runtimeActorRevision(){requireOpen();return runtimeActorRevision(handle);}
 public synchronized void restoreWorld(String[] barrels,String[] doors,String[] sections,float hour,String theme,NativeRuntimeActors actors){requireOpen();restoreWorld(handle,barrels,doors,sections,hour,theme,actors==null?null:actors.fields,actors==null?null:actors.models,actors==null?null:actors.hidden,null);}
 public synchronized void restoreWorld(String[] barrels,String[] doors,String[] sections,float hour,String theme){requireOpen();restoreWorld(handle,barrels,doors,sections,hour,theme,null,null,null,null);}
 public synchronized String[] openDoors(){requireOpen();return openDoors(handle);}
 public synchronized void restoreWorld(String[] barrels,String[] doors){requireOpen();restoreWorld(handle,barrels,doors,null,Float.NaN,null,null,null,null,null);}
 private static native String[] brokenBarrels(long h);
 private static native int brokenBarrelCount(long h);
 private static native void restoreBrokenBarrels(long h,String[] uids);
 public synchronized String[] brokenBarrels(){requireOpen();return brokenBarrels(handle);}
 public synchronized int brokenBarrelCount(){requireOpen();return brokenBarrelCount(handle);}
 public synchronized void restoreBrokenBarrels(String[] uids){requireOpen();restoreBrokenBarrels(handle,uids);}
 private static native float actorReact(long h,int graphicsFd,int actor,String clip);
 /** Claude 2026-11-30 (step 42): one-shot clip on an NPC instead of its idle; returns its duration in seconds. */
 public synchronized float actorReact(int graphicsFd,int actor,String clip){requireOpen();return actorReact(handle,graphicsFd,actor,clip);}
 private static native String actorUid(long h,int actor);
 private static native int actorIndexByUid(long h,String uid);
 public synchronized String actorUid(int actor){requireOpen();return actorUid(handle,actor);}
 /** The returned index is transient; retain the UID across a world restore. */
 public synchronized int actorIndexByUid(String uid){requireOpen();return actorIndexByUid(handle,uid);}
 private int requireActorUid(String uid){int i=actorIndexByUid(handle,uid);if(i<0)throw new IllegalStateException("Actor UID is absent: "+uid);return i;}
 private static native boolean actorBare(long h,int actor); /* step 438 */public synchronized boolean actorBare(int actor){requireOpen();return actorBare(handle,actor);}
 private static native String actorDefinition(long h,int actor); /* step 438 */String actorDefinitionOf(int actor){requireOpen();return actorDefinition(handle,actor);}
 public synchronized String actorDefinitionByUid(String uid){requireOpen();return actorDefinition(handle,requireActorUid(uid));}
 public synchronized String actorScriptByUid(String uid){requireOpen();return actorScript(handle,requireActorUid(uid));}
 private static native float[] actorPlacement(long h,int actor);
 private static native void setActorPlacement(long h,int actor,float[] placement);
 /** PositionXYZ, UpXYZ, ForwardXYZ, independent render scale. Null if an
  * arbitrary legacy affine edit has no retained physics representation. */
 public synchronized float[] actorPlacementByUid(String uid){requireOpen();return actorPlacement(handle,requireActorUid(uid));}
 /** Own placement inputs, not full original Teleport/controller effects. */
 public synchronized void setActorPlacementByUid(String uid,float[] placement){requireOpen();setActorPlacement(handle,requireActorUid(uid),placement);}
 private static native void relocateActor(long h,int actor,float x,float y,float z,float yawTurns);
 /** Position/yaw placement core, preserving independent scale and extracting old
  * pitch/roll. Original Teleport controller/nav notifications remain separate. */
 public synchronized void relocateActorByUid(String uid,float x,float y,float z,float yawTurns){requireOpen();relocateActor(handle,requireActorUid(uid),x,y,z,yawTurns);}
 private static native String findLoadedThing(long h,String script);
 private static native float[] splineCamera(long h,String script);
 /** Step 144: spline camera keys (see scene-jni.cpp), or null. */
 public synchronized float[] splineCamera(String script){requireOpen();return splineCamera(handle,script);}
 private static native NativeScriptedCameraPoint scriptedCameraPoint(long h,String query,boolean byUid);
 public synchronized NativeScriptedCameraPoint scriptedCameraPoint(String script){requireOpen();return scriptedCameraPoint(handle,script,false);}
 public synchronized NativeScriptedCameraPoint scriptedCameraPointByUid(String uid){requireOpen();return scriptedCameraPoint(handle,uid,true);}
 private static native boolean loadedScriptNameAbsent(long h,String script);
 /** Absence within full active source records of this loaded population and
  * runtime actors. False also means incomplete coverage/unrepresented entity. */
 public synchronized boolean loadedScriptNameAbsent(String script){requireOpen();return loadedScriptNameAbsent(handle,script);}
 /** Exact active-section name lookup. Includes invisible/limbo representations;
  * ambiguity throws. HERO is supplied separately by the script host. */
 public synchronized NativeWorldThing findLoadedThing(String script)throws java.io.IOException{requireOpen();String json=findLoadedThing(handle,script);return json==null?null:NativeWorldThing.parse(json);}
 private static native String[] loadedCreatureUids(long h,boolean includeLimbo);
 /** Loaded NPCs only; drawing/legacy hidden flags do not filter existence. */
 public synchronized String[] loadedCreatureUids(boolean includeLimbo){requireOpen();return loadedCreatureUids(handle,includeLimbo);}
 // Resolve and use under the same monitor as restoreWorld, including hidden actors.
 public synchronized float[] actorPositionByUid(String uid){requireOpen();return actorPosition(handle,requireActorUid(uid));}
 public synchronized boolean actorActiveByUid(String uid){requireOpen();int i=actorIndexByUid(handle,uid);return i>=0&&actorActive(handle,i);}
 public synchronized void setActorHiddenByUid(String uid,boolean hidden){requireOpen();setActorHidden(handle,requireActorUid(uid),hidden);}
 private static native boolean actorDrawable(long h,int actor);
 private static native void setActorDrawable(long h,int actor,boolean value);
 private static native boolean actorLimbo(long h,int actor);
 private static native void setActorLimbo(long h,int actor,boolean value);
 private static native float[] actorModel(long h,int actor);
 private static native void setActorModel(long h,int actor,float[] model);
 public synchronized boolean actorDrawableByUid(String uid){requireOpen();return actorDrawable(handle,requireActorUid(uid));}
 public synchronized void setActorDrawableByUid(String uid,boolean value){requireOpen();setActorDrawable(handle,requireActorUid(uid),value);}
 public synchronized boolean actorLimboByUid(String uid){requireOpen();return actorLimbo(handle,requireActorUid(uid));}
 public synchronized void setActorLimboByUid(String uid,boolean value){requireOpen();setActorLimbo(handle,requireActorUid(uid),value);}
 public synchronized float[] actorModelByUid(String uid){requireOpen();return actorModel(handle,requireActorUid(uid));}
 /** Own loaded representation; not the original script Teleport controller. */
 public synchronized void setActorModelByUid(String uid,float[] model){requireOpen();setActorModel(handle,requireActorUid(uid),model);}
 private static native String actorScript(long h,int actor);
 /** Claude 2026-11-30 (step 40): .tng ScriptName of an actor ("" if none). */
 public synchronized String actorScript(int actor){requireOpen();return actorScript(handle,actor);}
 private static native String loadScriptVoices(long h,byte[] snds,int lutFd,int dialogueFd);
 /** Claude 2026-11-30 (step 39): ScriptDialogue.lug voices + LIPSYNC_ENGLISH_SCRIPT; voiceClip/speakActor fall back to it. */
 public synchronized String loadScriptVoices(byte[] snds,int lutFd,int dialogueFd){requireOpen();return loadScriptVoices(handle,snds,lutFd,dialogueFd);}
 private static native short[] voiceClip(long h,String name);
 /** PCM16 mono 22050 Hz of the line's voice clip, or null. */
 public synchronized short[] voiceClip(String name){requireOpen();return voiceClip(handle,name);}
 // Claude 2026-11-30: step 31 doors
 private static native String loadDoors(long h,int graphicsFd);
 public synchronized String loadDoors(int graphicsFd){requireOpen();return loadDoors(handle,graphicsFd);}
 private static native int nearestDoor(long h,float x,float y,float maxDist);
 public synchronized int nearestDoor(float x,float y,float maxDist){requireOpen();return nearestDoor(handle,x,y,maxDist);}
 private static native boolean toggleDoor(long h,int i);
 public synchronized boolean toggleDoor(int i){requireOpen();return toggleDoor(handle,i);}
 private static native boolean setLoadedDoorOpen(long h,String script,boolean open);
 /** True if a unique active loaded door was handled, including an unchanged state.
  * False leaves the world unchanged and means the adapter lacks that target.
  */
 public synchronized boolean setLoadedDoorOpen(String script,boolean open){requireOpen();return setLoadedDoorOpen(handle,script,open);}
 private static native String buildWalkCollision(long h);
 public synchronized String buildWalkCollision(){requireOpen();return buildWalkCollision(handle);} // Claude 2026-11-29: step 29
 private static native float surfaceHeight(long h,float x,float y,float feet);
 public synchronized float surfaceHeight(float x,float y,float feet){requireOpen();return surfaceHeight(handle,x,y,feet);}
 private static native float segmentClear(long h,float ax,float ay,float az,float bx,float by,float bz);
 public synchronized float segmentClear(float ax,float ay,float az,float bx,float by,float bz){requireOpen();return segmentClear(handle,ax,ay,az,bx,by,bz);} // Claude 2026-11-28: camera occlusion
 private static native String loadCreatures(long h,int wadFd,int namesFd,int gameFd,int graphicsFd,byte[] world,String level);
 public synchronized String loadCreatures(int wadFd,int namesFd,int gameFd,int graphicsFd,byte[] world,String level){requireOpen();return loadCreatures(handle,wadFd,namesFd,gameFd,graphicsFd,world,level);} // Claude 2026-11-29: NPCs
}
