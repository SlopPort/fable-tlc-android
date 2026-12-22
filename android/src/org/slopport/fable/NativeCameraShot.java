package org.slopport.fable;
import java.util.Arrays;
/** Detached wrapper-initialization value snapshot, not an installed renderer. */
public final class NativeCameraShot {
 private final int[] words;
 public final boolean aimed,initialized;
 public final float measurement;
 public final int entityReads,measurementReads;
 NativeCameraShot(int[] words){this.words=words.clone();aimed=words[42]!=0;initialized=words[43]!=0;measurement=Float.intBitsToFloat(words[44]);entityReads=words[45];measurementReads=words[46];}
 public int[] currentView(){return Arrays.copyOfRange(words,0,14);}
 public int[] historyView(){return Arrays.copyOfRange(words,14,28);}
 public int[] savedView(){return Arrays.copyOfRange(words,28,42);}
 /** Own detached47-word output layout, not an original object or checkpoint. */
 public int[] words(){return words.clone();}
}
