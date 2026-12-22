package org.slopport.fable;
import java.io.IOException;

/** Recovered rule boundaries, not a complete quest interpreter or game loop. */
public final class NativeQuestRules {
 static {System.loadLibrary("slopport");}
 /** Result: needs initial conversation, resulting byte flag, needs it afterwards. */
 public static native int[] fatherIntroBoundary(int flag,boolean reachedCommitBoundary)throws IOException;
 /** One native replay; six integers per step: index, before, input, route, after, next route. */
 public static native int[] replayFatherIntro(int initialFlag,int[] boundaryInputs)throws IOException;
 private NativeQuestRules(){}
}
