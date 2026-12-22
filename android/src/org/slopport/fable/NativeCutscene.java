package org.slopport.fable;
import java.io.IOException;
/** Original command text loaded from the user's script.bin; no command execution yet. */
public final class NativeCutscene {
 static {System.loadLibrary("slopport");}
 public static final int MACRO=0,SKIP=1,SETUP=2,LIGHTS=3,LIGHT_SCENE=4,SOUND=5,ANSWER0=6,ANSWER1=7;
 public static final int MATCH_TRUE=1,MATCH_FALSE=2,CREATE_TRACKED=1,CREATE_SCRIPTED=2;
 /** Classifies an already extracted token; does not trim or interpret 0/1. */
 public static native int tokenFlags(String token)throws IOException;
 /** Complete-field camera base initialization and vector getters, without controller activation.
  * Returns initialized CoordBase, start/end directions, start/end positions (15 floats).
  * source uses NativeScriptedCameraPoint.values(); currentParent is physical position now;
  * base and referenceForward are optional three-component vectors. */
 public static native float[] cameraPose(float[] source,int flags,float[] currentParent,float[] base,float[] referenceForward)throws IOException;
 /** Camera orientation/coordinate helpers, without controller activation.
  * Input: vector, CoordBase, component Forward, reference Forward, optional base.
  * Flags64/128 select relative coordinates/orientation; options1/2 enable base/reference.
  * Result: transformed direction then transformed coordinates. */
 public static native float[] cameraVectors(float[] input,int flags,int options)throws IOException;
 /** Euler turns to UpXYZ/ForwardXYZ. Does not move world entities. */
 public static native float[] facingRhs(float[] turns)throws IOException;
 /** UpXYZ/ForwardXYZ to yaw/pitch/roll turns; rejects degenerate bases. */
 public static native float[] facingAngles(float[] rhs)throws IOException;
 /** Fourth/seventh arguments after token extraction; does not execute Create. */
 public static native int createFlags(String fourth,String seventh)throws IOException;
 /** First matching known verb prefix; does not choose or execute engine handlers. */
 public static native String firstVerbPrefix(String dispatch)throws IOException;
 /** Original ASCII integer conversion; empty/missing token converts to0. */
 public static native int integerToken(String token)throws IOException;
 /** GFCharStringToFloat with a53-bit significand and extended exponent range. */
 public static native float floatToken53(String token)throws IOException;
 /** Exact ASCII case-insensitive clock mode word, without trimming. */
 public static native boolean clockToken(String token)throws IOException;
 /** Potential first matching prefix in each of four normal-return groups.
  * Handler guards/effects and coroutine exits are not executed by this query. */
 public static native String[] verbGroups(String dispatch)throws IOException;
 public final String name;
 public final String[][] commands;
 private NativeCutscene(String name,String[][] commands){this.name=name;this.commands=commands;}
 public static NativeCutscene load(int namesFd,int scriptsFd,String name)throws IOException{
  NativeDefinitionRecord record=NativeDefinitionBank.named(namesFd,scriptsFd,name,"CCutsceneDef");
  return new NativeCutscene(record.name,parse(record.payload));
 }
 public static native String[][] parse(byte[] payload)throws IOException;
}
