package org.slopport.fable;
import java.io.IOException;
/** Raw retail view-value arithmetic, without view activation or projection.
 * Fourteen words contain eyeXYZ, UpXYZ, ForwardXYZ, packed flags, mode, FOV,
 * an auxiliary scalar and a retained word. Floats use raw binary32 bits.
 * Degenerate results can contain NaNs; callers must not assume a valid basis. */
public final class NativeCameraView {
 static {System.loadLibrary("slopport");}
 private NativeCameraView(){}
 /** Returns a detached view aimed at target; packed byte at offset0x25
  * selects the original XY-only direction mode. No roll adjustment here. */
 public static native int[] pointAt(int[] view,float[] target)throws IOException;
 /** Aim first, then apply roll around the resulting Forward, preserving the
  * original camera-wrapper ordering. Roll is in turns; this does not install
  * the view or apply the wrapper's distance/epsilon gate. */
 public static native int[] pointAtRoll(int[] view,float[] target,float turns)throws IOException;
 /** Stage wrapper-initialization value effects against an existing view.
  * Entity flags/type/measurement are an explicit stable snapshot supplied by
  * the caller. This does not install an owner, queue a controller or render. */
 public static NativeCameraShot stageShot(int[] view,float[] eye,float[] target,int fovBits,float roll,boolean present,int flags,int type,float measurement)throws IOException{return new NativeCameraShot(stageShotWords(view,eye,target,fovBits,roll,present,flags,type,measurement));}
 private static native int[] stageShotWords(int[] view,float[] eye,float[] target,int fovBits,float roll,boolean present,int flags,int type,float measurement)throws IOException;
 /** Raw setter semantics. This performs no source-FOV conversion or validation. */
 public static native int[] setFov(int[] view,int fovBits,int auxiliaryBits)throws IOException;
}
