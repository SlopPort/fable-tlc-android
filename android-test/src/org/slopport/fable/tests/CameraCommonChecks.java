package org.slopport.fable.tests;
import android.content.Context;
import java.io.*;
import java.util.*;
final class CameraCommonChecks {
 private static native int[] evaluate(int[] view,float[] values,int controls)throws IOException;
 static int run(Context context)throws Exception{
  System.load(new File(context.getApplicationInfo().nativeLibraryDir,"libslopport_checks.so").getAbsolutePath());
  ArrayList<int[]> results=new ArrayList<>();
  try(BufferedReader reader=new BufferedReader(new InputStreamReader(context.getAssets().open("camera-common-inputs.tsv"),"UTF-8"))){String line;while((line=reader.readLine())!=null){String[] columns=line.trim().split("\\s+");int[] view=new int[14];float[] values=new float[39];for(int i=0;i<14;i++)view[i]=word(columns[i+1]);for(int i=0;i<39;i++)values[i]=Float.intBitsToFloat(word(columns[i+15]));results.add(evaluate(view,values,Integer.parseInt(columns[0])));}}
  int observations=0;
  try(BufferedReader reader=new BufferedReader(new InputStreamReader(context.getAssets().open("camera-common-reference.tsv"),"UTF-8"))){String line;while((line=reader.readLine())!=null){String[] columns=line.trim().split("\\s+");int index=Integer.parseInt(columns[0]);int[] actual=results.get(index);for(int i=0;i<52;i++){int bits=word(columns[i+2]);boolean numeric=(i>=3&&i<9)||(i>=20&&i<23)||(i>=28&&i<50);float value=Float.intBitsToFloat(actual[i]),expected=Float.intBitsToFloat(bits);boolean equal=actual[i]==bits||(numeric&&((Float.isNaN(value)&&Float.isNaN(expected))||(Float.isFinite(value)&&Float.isFinite(expected)&&Math.abs(value-expected)<=1e-12f)));if(!equal)throw new AssertionError("Common camera "+index+"/"+columns[1]+"/"+i+": "+value+" vs "+expected);}observations++;}}
  if(observations!=2048||results.size()!=1024)throw new AssertionError("Common camera coverage");return observations;
 }
 private static int word(String value){return (int)Long.parseLong(value);}
}
