package org.slopport.fable;
import java.io.IOException;

/** Global screen-fade stage with an explicit host override policy and delta provider.
 * Does not supply the original game's frame scheduling or other screen-effect locks.
 */
public strictfp final class CutsceneScreenFade implements CutsceneCommandStream.Handler {
 public interface Surface {void show(int argb,float coverage);}
 private final Surface surface;private final boolean allowActiveOverride;
 private boolean active,out,in,locked;
 private float outDuration,inDuration,elapsed,remaining;private int color;
 public CutsceneScreenFade(Surface surface,boolean allowActiveOverride){if(surface==null)throw new IllegalArgumentException("Missing fade surface");this.surface=surface;this.allowActiveOverride=allowActiveOverride;publish();}
 private static void finite(float value){if(!Float.isFinite(value))throw new IllegalArgumentException("Nonfinite fade value");}
 /** Original colored-interface argument order: fade-in duration, fade-out duration. */
 public synchronized boolean request(float secondsIn,float secondsOut,int argb){
  finite(secondsOut);finite(secondsIn);if(active&&!allowActiveOverride)return false;
  if(locked)return true;
  outDuration=secondsOut;inDuration=secondsIn;elapsed=0;remaining=secondsIn;color=argb;active=true;out=true;in=false;publish();return true;
 }
 public synchronized boolean requestBlack(float secondsIn,float secondsOut){boolean accepted=request(secondsIn,secondsOut,0xff000000);if(accepted)locked=true;return accepted;}
 public synchronized void fadeIn(){locked=false;if(active){out=false;in=true;}publish();}
 public synchronized void advance(float delta){
  finite(delta);if(delta<0)throw new IllegalArgumentException("Negative fade delta");
  if(active){if(out){double next=(double)elapsed+delta;elapsed=(float)next;if(next>=outDuration)out=false;}
   else if(in){double next=(double)remaining-delta;remaining=(float)next;if(next<=0){if(next<0)remaining=0;active=false;out=false;in=false;}}}
  publish();
 }
 public synchronized float coverage(){if(out)return outDuration>=0.0001f?(float)((double)elapsed/outDuration):1;
  if(in)return inDuration>=0.0001f?(float)((double)remaining/inDuration):1;return active?1:0;}
 public synchronized boolean active(){return active;}
 public synchronized boolean fadingOut(){return active&&out;}
 /** State snapshot for checkpoint design/reference checks; not a save format. */
 public synchronized int[] state(){return new int[]{active?1:0,out?1:0,in?1:0,Float.floatToRawIntBits(outDuration),Float.floatToRawIntBits(inDuration),Float.floatToRawIntBits(elapsed),Float.floatToRawIntBits(remaining),color,Float.floatToRawIntBits(coverage()),locked?1:0};}
 private void publish(){surface.show(color,coverage());}
 @Override public synchronized boolean execute(int line,int group,String verb,String[] fields)throws IOException{
  if(group!=3)return false;
  if(verb.equals("FadeIn")){fadeIn();return true;}
  if(!verb.equals("FadeOut"))return false;
  if(fadingOut()&&!fields[5].equalsIgnoreCase("override"))return true;
  float first=fields[2].isEmpty()?0.5f:NativeCutscene.floatToken53(fields[2]);
  float second=fields[3].isEmpty()?0.5f:NativeCutscene.floatToken53(fields[3]);
  String name=fields[4];int argb=name.equalsIgnoreCase("white")?0xffffffff:name.equalsIgnoreCase("red")?0xffff0000:name.equalsIgnoreCase("fire")?0xff984f00:0xff000000;
  if(name.isEmpty()||name.equalsIgnoreCase("black"))requestBlack(first,second);else request(first,second,argb);return true;
 }
}
