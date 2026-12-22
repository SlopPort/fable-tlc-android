package org.slopport.fable.tests;
import android.content.Context;
import java.io.*;
import java.util.*;
final class TerrainSurfaceChecks {
 private static native int[] evaluate(float[] values,int mode,int failure,double base,double extra)throws IOException;
 private static int word(String s){return (int)Long.parseLong(s);}
 static int run(Context context)throws Exception{
  ArrayList<int[]> results=new ArrayList<>();int immediate=0,clear=0;
  try(BufferedReader r=new BufferedReader(new InputStreamReader(context.getAssets().open("terrain-surface-inputs.tsv"),"UTF-8"))){String l;while((l=r.readLine())!=null){String[] c=l.trim().split("\\s+");float[] v=new float[12];for(int i=0;i<12;++i)v[i]=Float.intBitsToFloat(word(c[i+4]));int[] result=evaluate(v,word(c[0]),Integer.parseInt(c[1]),Double.longBitsToDouble(Long.parseUnsignedLong(c[2])),Double.longBitsToDouble(Long.parseUnsignedLong(c[3])));if(result.length!=15)throw new AssertionError("Surface shape");if(result[7]==1)immediate++;if(result[6]==0){clear++;for(int i=0;i<6;++i)if(result[i]!=Float.floatToRawIntBits(v[i+6]))throw new AssertionError("Surface clear changed outputs");}results.add(result);}}
  int observations=0;
  try(BufferedReader r=new BufferedReader(new InputStreamReader(context.getAssets().open("terrain-surface-reference.tsv"),"UTF-8"))){String l;while((l=r.readLine())!=null){String[] c=l.trim().split("\\s+");int index=Integer.parseInt(c[0]);int[] actual=results.get(index);for(int i=0;i<15;++i)if(actual[i]!=word(c[i+2]))throw new AssertionError("Surface "+index+"/"+c[1]+"/"+i+": "+actual[i]+" vs "+word(c[i+2]));observations++;}}
  if(observations!=8192||results.size()!=4096||immediate==0||clear==0)throw new AssertionError("Surface coverage");return observations;
 }
}
