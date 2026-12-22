package org.slopport.fable.tests;
import android.content.Context;
import java.io.*;
import java.util.*;
final class CameraCharacterChecks {
 private static native int[] evaluate(float[] values,int controls)throws IOException;
 private static int word(String s){return (int)Long.parseLong(s);}
 private static long ordered(int bits){return bits<0?0x80000000L-(bits&0x7fffffffL):0x80000000L+bits;}
 static int run(Context context)throws Exception{
  // Shared test JNI is loaded by CameraCommonChecks immediately before this.
  ArrayList<int[]> results=new ArrayList<>();
  try(BufferedReader r=new BufferedReader(new InputStreamReader(context.getAssets().open("camera-character-inputs.tsv"),"UTF-8"))){String l;while((l=r.readLine())!=null){String[] columns=l.trim().split("\\s+");float[] values=new float[13];int controls=Integer.parseInt(columns[0]);for(int i=0;i<13;++i)values[i]=Float.intBitsToFloat(word(columns[i+1]));int[] result=evaluate(values,controls);if(controls!=7)for(int i=0;i<6;++i)if(result[i]!=Float.floatToRawIntBits(values[i]))throw new AssertionError("Inactive character correction changed input");results.add(result);}}
  int observations=0;
  try(BufferedReader r=new BufferedReader(new InputStreamReader(context.getAssets().open("camera-character-reference.tsv"),"UTF-8"))){String l;while((l=r.readLine())!=null){String[] columns=l.trim().split("\\s+");int index=Integer.parseInt(columns[0]);int[] actual=results.get(index);for(int i=0;i<6;++i){int expected=word(columns[i+2]);float a=Float.intBitsToFloat(actual[i]),b=Float.intBitsToFloat(expected);if(actual[i]!=expected&&!(Float.isNaN(a)&&Float.isNaN(b))&&!(Float.isFinite(a)&&Float.isFinite(b)&&Math.abs(ordered(actual[i])-ordered(expected))<=1))throw new AssertionError("Character correction "+index+"/"+columns[1]+"/"+i+": "+a+" vs "+b);}observations++;}}
  if(observations!=4096||results.size()!=2048)throw new AssertionError("Character correction coverage");return observations;
 }
}
