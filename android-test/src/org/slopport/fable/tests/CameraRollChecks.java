package org.slopport.fable.tests;
import android.content.Context;
import java.io.*;
import java.util.*;
import org.slopport.fable.NativeCameraView;
final class CameraRollChecks {
 static int run(Context context)throws Exception{
  ArrayList<int[]> results=new ArrayList<>();ArrayList<Integer> modes=new ArrayList<>();
  try(BufferedReader reader=new BufferedReader(new InputStreamReader(context.getAssets().open("camera-roll-inputs.tsv"),"UTF-8"))){String line;while((line=reader.readLine())!=null){String[] columns=line.trim().split("\\s+");int mode=Integer.parseInt(columns[0]);int[] source=new int[14];for(int i=0;i<14;i++)source[i]=word(columns[i+1]);int[] view=source.clone();float[] target=new float[3];for(int i=0;i<3;i++)target[i]=Float.intBitsToFloat(word(columns[i+15]));
   if((mode&1)!=0){int[] input=view,before=input.clone();view=NativeCameraView.pointAtRoll(input,target,Float.intBitsToFloat(word(columns[20])));if(!Arrays.equals(input,before)||view==input)throw new AssertionError("View pointAt shared input");}if((mode&2)!=0){int[] input=view,before=input.clone();view=NativeCameraView.setFov(input,word(columns[18]),word(columns[19]));if(!Arrays.equals(input,before)||view==input)throw new AssertionError("View FOV shared input");}
   results.add(view);modes.add(mode);
  }}
  int observations=0;
  try(BufferedReader reader=new BufferedReader(new InputStreamReader(context.getAssets().open("camera-roll-reference.tsv"),"UTF-8"))){String line;while((line=reader.readLine())!=null){String[] columns=line.trim().split("\\s+");int index=Integer.parseInt(columns[0]);int[] actual=results.get(index);for(int i=0;i<14;i++){int bits=word(columns[i+2]);boolean computed=(modes.get(index)&1)!=0&&i>=3&&i<9;float value=Float.intBitsToFloat(actual[i]),expected=Float.intBitsToFloat(bits);boolean equal=actual[i]==bits||(computed&&((Float.isNaN(value)&&Float.isNaN(expected))||(Float.isFinite(value)&&Float.isFinite(expected)&&Math.abs(value-expected)<=1e-12f)));if(!equal)throw new AssertionError("View value "+index+"/"+columns[1]+"/"+i);}observations++;}}
  if(observations!=4096||results.size()!=2048)throw new AssertionError("View coverage");return observations;
 }
 private static int word(String value){return (int)Long.parseLong(value);}

}
