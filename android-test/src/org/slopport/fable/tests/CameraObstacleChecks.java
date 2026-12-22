package org.slopport.fable.tests;
import android.content.Context;
import java.io.*;
import java.util.*;
final class CameraObstacleChecks {
 private static native int[] evaluate(float[] values,int controls,int pattern)throws IOException;
 private static int word(String s){return (int)Long.parseLong(s);}
 private static long ordered(int bits){return bits<0?0x80000000L-(bits&0x7fffffffL):0x80000000L+bits;}
 static int run(Context context)throws Exception{
  // Shared test JNI is loaded by CameraCommonChecks immediately before this.
  ArrayList<int[]> results=new ArrayList<>();int counts=0;
  try(BufferedReader r=new BufferedReader(new InputStreamReader(context.getAssets().open("camera-obstacle-inputs.tsv"),"UTF-8"))){String l;while((l=r.readLine())!=null){String[] columns=l.trim().split("\\s+");float[] values=new float[19];for(int i=0;i<19;++i)values[i]=Float.intBitsToFloat(word(columns[i+2]));int[] result=evaluate(values,Integer.parseInt(columns[0]),Integer.parseInt(columns[1]));if(result.length!=106||result[5]<0||result[5]>10)throw new AssertionError("Unbounded camera query");counts|=1<<result[5];results.add(result);}}
  int observations=0;
  try(BufferedReader r=new BufferedReader(new InputStreamReader(context.getAssets().open("camera-obstacle-reference.tsv"),"UTF-8"))){String l;while((l=r.readLine())!=null){String[] columns=l.trim().split("\\s+");int index=Integer.parseInt(columns[0]);int[] actual=results.get(index);for(int i=0;i<106;++i){int expected=word(columns[i+2]);float a=Float.intBitsToFloat(actual[i]),b=Float.intBitsToFloat(expected);boolean numeric=i<3||(i>=6&&(i-6)%10<6);if(actual[i]!=expected&&!(numeric&&((Float.isNaN(a)&&Float.isNaN(b))||(Float.isFinite(a)&&Float.isFinite(b)&&Math.abs(ordered(actual[i])-ordered(expected))<=1))))throw new AssertionError("Camera obstacle "+index+"/"+columns[1]+"/"+i+": "+actual[i]+" vs "+expected);}observations++;}}
  if(observations!=4096||results.size()!=2048||counts!=2047)throw new AssertionError("Camera obstacle coverage");return observations;
 }
}
