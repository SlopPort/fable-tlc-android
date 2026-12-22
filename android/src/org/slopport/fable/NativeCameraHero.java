package org.slopport.fable;
import java.io.IOException;
/** Geometry needed by the common camera update. Resolving the actual live Hero
 * and animated properties is the caller's responsibility, not a guessed scale. */
public final class NativeCameraHero {
 static {System.loadLibrary("slopport");}
 private NativeCameraHero(){}
 /** Input12 floats: entity rootXYZ, world EYE_SET_L XYZ, world physics anchorXYZ,
  * camera eyeXYZ. Output4 floats: corrected camera eyeXYZ and eye/root distance.
  * eyePointFound=false means a proven missing property and yields distance1;
  * it must not be used to represent an unresolved or absent Hero entity. */
 public static native float[] geometry(float[] sample,boolean eyePointFound)throws IOException;
}
