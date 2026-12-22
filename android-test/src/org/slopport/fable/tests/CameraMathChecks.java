package org.slopport.fable.tests;
import android.content.Context;
import java.io.*;
import java.util.*;
import org.slopport.fable.NativeCutscene;
final class CameraMathChecks {
 static int run(Context context)throws Exception{
  ArrayList<float[]> results=new ArrayList<>();ArrayList<Integer> flags=new ArrayList<>();
  try(BufferedReader reader=new BufferedReader(new InputStreamReader(context.getAssets().open("camera-math-inputs.tsv"),"UTF-8"))){
   String line;while((line=reader.readLine())!=null){String[] columns=line.trim().split("\\s+");float[] input=new float[15];for(int i=0;i<15;i++)input[i]=Float.intBitsToFloat((int)Long.parseLong(columns[i+2]));int flag=Integer.parseInt(columns[0]);results.add(NativeCutscene.cameraVectors(input,flag,Integer.parseInt(columns[1])));flags.add(flag);}
  }
  int observations=0;
  try(BufferedReader reader=new BufferedReader(new InputStreamReader(context.getAssets().open("camera-math-reference.tsv"),"UTF-8"))){
   String line;while((line=reader.readLine())!=null){String[] columns=line.trim().split("\\s+");int index=Integer.parseInt(columns[0]),kind=Integer.parseInt(columns[2]);float[] actual=results.get(index);boolean exact=kind==0?(flags.get(index)&128)==0:(flags.get(index)&64)==0;
    for(int i=0;i<3;i++){int bits=(int)Long.parseLong(columns[i+3]);float expected=Float.intBitsToFloat(bits),value=actual[kind*3+i];if(!Float.isFinite(value)||!Float.isFinite(expected)||(exact?Float.floatToRawIntBits(value)!=bits:Math.abs(value-expected)>0.00002f))throw new AssertionError("Camera vector mismatch "+index+"/"+columns[1]+"/"+kind+"/"+i+": "+value+" vs "+expected);}
    observations++;
   }
  }
  if(observations!=4096||results.size()!=1024)throw new AssertionError("Camera corpus coverage");
  return observations;
 }
}
