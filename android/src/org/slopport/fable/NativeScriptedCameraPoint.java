package org.slopport.fable;
/** Detached camera-source data. These values do not activate a controller or
 * determine projection/interpolation/relative-frame semantics by themselves. */
public final class NativeScriptedCameraPoint {
 static {System.loadLibrary("slopport");}
 public static final int CUT_INTO=1,CUT_OUT_OF=2,TEST_ANGLE=4,SELF_TERMINATE=8,HERO_SUBJECT=16,BASE_RELATIVE_TO_PARENT=32,RELATIVE_COORDS=64,RELATIVE_ORIENTATION=128;
 public final String uid,script,definition,section;public final int flags;private final float[] values;
 private NativeScriptedCameraPoint(String[] names,float[] values,int flags){uid=names[0];script=names[1];definition=names[2];section=names[3];this.values=values;this.flags=flags;}
 /** FOV, TransitionTime, seven source vectors, parent local position, map origin,
  * parent world position and parent Up/Forward. World position is computed from
  * this record's own map origin; vectors are retained without normalization. */
 public float[] values(){return values.clone();}
 public float fov(){return values[0];}
 public float transitionTime(){return values[1];}
 public float[] parentWorldPosition(){return java.util.Arrays.copyOfRange(values,29,32);}
 /** Evaluate source initialization and four vector getters. Result order is
  * initialized CoordBase, start/end directions, start/end positions. No FOV,
  * interpolation, controller, tracking or view activation is implied. */
 public float[] evaluateVectors(float[] currentParent,float[] base,float[] referenceForward)throws java.io.IOException{return NativeCutscene.cameraPose(values,flags,currentParent,base,referenceForward);}
 /** Source configuration only; does not activate or schedule a controller. */
 public int[] controllerConfiguration(int frequency,float overrideFov,int precision)throws java.io.IOException{return NativeCameraController.configuration(fov(),transitionTime(),overrideFov,frequency,precision);}
 /** Own parser entry for metadata/fixtures, retaining source component fields. */
 public static native NativeScriptedCameraPoint inspect(byte[] tng,float[] mapOrigin,String uid);
}
