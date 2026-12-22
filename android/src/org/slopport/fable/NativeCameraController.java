package org.slopport.fable;
import java.io.IOException;
import java.util.Arrays;
/** Native scripted-camera update core. Clock units, owner binding and renderer
 * scheduling are supplied by the caller; this class does not activate a view. */
public final class NativeCameraController {
 static {System.loadLibrary("slopport");}
 /** Source FOV/TransitionTime conversion and optional FOV override. Returns
  * signed32 duration and raw binary32 FOV-turn bits; precision is53 or64.
  * The caller supplies the original clock frequency, without a guessed default. */
 public static native int[] configuration(float sourceFov,float transition,float overrideFov,int frequency,int precision)throws IOException;
 private int[] state;
 /** Vectors: start target, end target, start eye, end eye. FOV is already in
  * controller units; this API performs no source-FOV conversion. */
 public NativeCameraController(float[] vectors,int now,int duration,float fov,boolean selfTerminate)throws IOException{state=initialize(vectors,now,duration,fov,selfTerminate);}
 /** One original update invocation. Pass a subject position only when its entity
  * exists and is not removed; null follows the interpolated target instead.
  * ownerEye is the current owner position, which may have changed externally. */
 public synchronized Frame step(float[] ownerEye,int now,float[] subject)throws IOException{
  int[] result=advance(state,ownerEye,now,subject);state=Arrays.copyOf(result,16);
  return new Frame(result);
 }
 /** Prepare owner-reset fields: initial eye, current target and FOV. The caller
  * applies this detached frame to its owner. Controller state/deadline are kept;
  * finished is queried separately at now, rather than resetting elapsed time. */
 public synchronized Frame resetOwner(int now)throws IOException{return new Frame(reset(state,now));}
 private static native int[] reset(int[] state,int now)throws IOException;
 /** Compose owner-reset fields with wrapper value staging. The original common
  * camera update after initialization is a separate, not-yet-integrated stage. */
 public synchronized NativeCameraShot stageShot(int[] view,int now,float roll,boolean present,int flags,int type,float measurement)throws IOException{Frame frame=resetOwner(now);return NativeCameraView.stageShot(view,frame.eye(),frame.target(),Float.floatToRawIntBits(frame.fov),roll,present,flags,type,measurement);}
 /** Own detached state layout, not an original object image or scene checkpoint. */
 public synchronized int[] stateWords(){return state.clone();}
 public static final class Frame {
  private final float[] eye,target;public final float fov;public final boolean finished;
  private Frame(int[] words){eye=new float[3];target=new float[3];for(int i=0;i<3;i++){eye[i]=Float.intBitsToFloat(words[16+i]);target[i]=Float.intBitsToFloat(words[6+i]);}fov=Float.intBitsToFloat(words[19]);finished=words[20]!=0;}
  public float[] eye(){return eye.clone();}public float[] target(){return target.clone();}
 }
 private static native int[] initialize(float[] vectors,int now,int duration,float fov,boolean selfTerminate)throws IOException;
 private static native int[] advance(int[] state,float[] eye,int now,float[] subject)throws IOException;
}
