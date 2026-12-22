"""Run the actual Java walker with authored scene/Android boundaries."""
import json,subprocess,sys
from pathlib import Path
root=Path(__file__).resolve().parents[1];out=root/'build/npc-walker-check';out.mkdir(parents=True,exist_ok=True)
files={
'android/os/ParcelFileDescriptor.java':'''package android.os; public final class ParcelFileDescriptor implements java.io.Closeable {public static final int MODE_READ_ONLY=0;public static ParcelFileDescriptor open(java.io.File f,int mode)throws java.io.IOException{return new ParcelFileDescriptor();}public int getFd(){return 0;}public void close(){}}''',
'android/util/Log.java':'''package android.util; public final class Log {public static int i(String tag,String message){return 0;}public static int w(String tag,String message){return 0;}}''',
'org/slopport/fable/NativeScene.java':'''package org.slopport.fable; final class NativeScene {final float[][] p={{3500,3500,0},{3502,3500,0}};String actorName(int actor){return "CREATURE_VILLAGER_MAN";}float[] actorPosition(int actor){return p[actor].clone();}float actorLoop(int fd,int actor,String clip){return 1;}float groundHeight(float x,float y){return 0;}void moveActor(int actor,float x,float y,float z,float fx,float fy){p[actor]=new float[]{x,y,z};}float[] collideMove(float x,float y,float feet,float nx,float ny,float r){return new float[]{nx,ny};}byte[] blockedGrid(float x0,float y0,float c,int w,int h,float r){return new byte[w*h];}float[] actorPositions(){return new float[]{Float.NaN,Float.NaN,Float.NaN,Float.NaN};}long collisionRevision(){return 0;}} /* Claude step 121: methods NpcWalker uses since steps 112-119 (open scene, no actors as obstacles) */''',
'org/slopport/fable/WalkerCheck.java':'''package org.slopport.fable; public final class WalkerCheck {static void check(boolean yes,String message){if(!yes)throw new AssertionError(message);}static void settle(NpcWalker w){for(int k=0;k<2000&&w.planning();++k){w.tick(0f);try{Thread.sleep(1);}catch(InterruptedException e){throw new AssertionError(e);}}check(!w.planning(),"Path plan did not finish");} /* Claude step 121: plans are asynchronous since step 113 */public static void main(String[] args){
NativeScene scene=new NativeScene();NpcWalker walker=new NpcWalker(scene,new java.io.File("."));int[] oldCalls={0},newCalls={0};
walker.walkTo(0,3500,3500,0,false,()->walker.walkTo(1,3512,3500,0,false,()->newCalls[0]++));
walker.walkTo(1,3502,3500,0,false,()->oldCalls[0]++);
walker.tick(.1f);check(walker.walking(1),"Arrival of another actor cancelled a replacement walk");check(oldCalls[0]==0,"Obsolete arrival callback ran");
settle(walker);walker.tick(20);walker.tick(.1f);settle(walker);walker.tick(20);walker.tick(.1f);check(newCalls[0]==1&&!walker.walking(1),"Replacement walk failed to complete once");
walker.goHome(1,.5f);walker.tick(.25f);check(!walker.walking(1),"Home timer fired early");walker.tick(.3f);check(walker.walking(1),"Home timer failed");settle(walker);walker.tick(20);walker.tick(.1f);check(!walker.walking(1)&&Math.abs(scene.p[1][0]-3502)<.35f,"Return home failed");
NativeScene rounded=new NativeScene();NpcWalker boundary=new NpcWalker(rounded,new java.io.File("."));int[] reached={0};boundary.walkTo(0,3501.3000721f,3500,1.3f,false,()->reached[0]++);settle(boundary);boundary.tick(.01f);check(reached[0]==1&&!boundary.walking(0),"World-coordinate arrival tolerance regressed");
System.out.println("PASS replacement callback, completion, home timer/return, float arrival");}}'''}
paths=[]
for name,text in files.items():
 path=out/name;path.parent.mkdir(parents=True,exist_ok=True);path.write_text(text,encoding='utf-8');paths.append(str(path))
classes=out/'classes';classes.mkdir(exist_ok=True)
javac=Path(sys.argv[1]);java=javac.with_name('java.exe')
subprocess.run([str(javac),'-encoding','UTF-8','-d',str(classes),str(Path(sys.argv[2]) if len(sys.argv)>2 else root/'android/src/org/slopport/fable/NpcWalker.java')]+paths,check=True)
subprocess.run([str(java),'-cp',str(classes),'org.slopport.fable.WalkerCheck'],check=True)
(out/'report.json').write_text(json.dumps({'status':'pass','scope':'Actual NpcWalker Java with authored scene/clip/file/log boundaries; no Android navigation or animation parity claim.','checks':['replacement callback identity','new walk completes once','home timer and return','arrival tolerance at world coordinate3500']},indent=2)+'\n',encoding='utf-8')
