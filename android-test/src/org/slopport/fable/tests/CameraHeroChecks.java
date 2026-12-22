package org.slopport.fable.tests;
import android.content.Context;
import java.io.*;
import java.util.*;
import org.slopport.fable.NativeCameraHero;
final class CameraHeroChecks {
 static int run(Context context)throws Exception{
  ArrayList<float[]> outputs=new ArrayList<>();
  try(BufferedReader reader=new BufferedReader(new InputStreamReader(context.getAssets().open("camera-hero-inputs.tsv"),"UTF-8"))){String line;while((line=reader.readLine())!=null){String[] columns=line.trim().split("\\s+");float[] sample=new float[12];for(int i=0;i<12;i++)sample[i]=Float.intBitsToFloat(word(columns[i+1]));float[] before=sample.clone();outputs.add(NativeCameraHero.geometry(sample,Integer.parseInt(columns[0])!=0));if(!Arrays.equals(sample,before))throw new AssertionError("Hero input mutated");}}
  int observations=0;
  try(BufferedReader reader=new BufferedReader(new InputStreamReader(context.getAssets().open("camera-hero-reference.tsv"),"UTF-8"))){String line;while((line=reader.readLine())!=null){String[] columns=line.trim().split("\\s+");int index=Integer.parseInt(columns[0]);float[] actual=outputs.get(index);for(int i=0;i<4;i++){int bits=word(columns[i+2]),value=Float.floatToRawIntBits(actual[i]);if(i<2?value!=bits:!Float.isFinite(actual[i])||Math.abs(ordered(value)-ordered(bits))>1)throw new AssertionError("Hero geometry "+index+"/"+columns[1]+"/"+i);}observations++;}}
  if(outputs.size()!=2048||observations!=4096)throw new AssertionError("Hero geometry coverage");return observations;
 }
 private static int word(String value){return (int)Long.parseLong(value);}
 private static long ordered(int bits){return bits<0?0x80000000L-(bits&0x7fffffffL):0x80000000L+bits;}
}
