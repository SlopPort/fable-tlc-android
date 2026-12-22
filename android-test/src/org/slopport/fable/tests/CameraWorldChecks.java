package org.slopport.fable.tests;
import android.content.Context;
import java.io.*;
import java.util.*;
final class CameraWorldChecks {
 private static native int[] evaluate(float[] values,int mask,int mode,int hits,int alternate)throws IOException;
 private static int word(String s){return (int)Long.parseLong(s);}
 static int run(Context context)throws Exception{
  // Common checks load the shared, test-only JNI library first.
  ArrayList<int[]> results=new ArrayList<>();
  try(BufferedReader r=new BufferedReader(new InputStreamReader(context.getAssets().open("camera-world-inputs.tsv"),"UTF-8"))){String l;while((l=r.readLine())!=null){String[] columns=l.trim().split("\\s+");float[] values=new float[41];for(int i=0;i<41;++i)values[i]=Float.intBitsToFloat(word(columns[i+4]));int[] result=evaluate(values,Integer.parseInt(columns[0]),Integer.parseInt(columns[1]),Integer.parseInt(columns[2]),Integer.parseInt(columns[3]));if(result.length!=10)throw new AssertionError("World query result shape");results.add(result);}}
  int observations=0;
  try(BufferedReader r=new BufferedReader(new InputStreamReader(context.getAssets().open("camera-world-reference.tsv"),"UTF-8"))){String l;while((l=r.readLine())!=null){String[] columns=l.trim().split("\\s+");int index=Integer.parseInt(columns[0]);int[] actual=results.get(index);for(int i=0;i<10;++i)if(actual[i]!=word(columns[i+2]))throw new AssertionError("Camera world query "+index+"/"+columns[1]+"/"+i+": "+actual[i]+" vs "+word(columns[i+2]));observations++;}}
  if(observations!=16384||results.size()!=8192)throw new AssertionError("Camera world query coverage");return observations;
 }
}
