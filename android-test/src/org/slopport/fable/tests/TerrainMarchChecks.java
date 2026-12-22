package org.slopport.fable.tests;
import android.content.Context;
import java.io.*;
import java.util.*;
final class TerrainMarchChecks {
 private static native int[] evaluate(float[] values,int kind,int seed)throws IOException;
 private static int word(String s){return (int)Long.parseLong(s);}
 private static long ordered(int bits){return bits<0?0x80000000L-(bits&0x7fffffffL):0x80000000L+bits;}
 static int run(Context context)throws Exception{
  ArrayList<int[]> results=new ArrayList<>();boolean noProbe=false,limit=false;int normalCounts=0;
  try(BufferedReader r=new BufferedReader(new InputStreamReader(context.getAssets().open("terrain-march-inputs.tsv"),"UTF-8"))){String l;while((l=r.readLine())!=null){String[] columns=l.trim().split("\\s+");float[] values=new float[13];for(int i=0;i<13;++i)values[i]=Float.intBitsToFloat(word(columns[i+2]));int[] result=evaluate(values,Integer.parseInt(columns[0]),Integer.parseInt(columns[1]));if(result.length!=622||result[7]!=1||result[8]<0||result[8]>100||result[9]<0||result[9]>4||result[6]!=(result[9]>0?1:0))throw new AssertionError("Terrain march protocol");if(result[6]==0)for(int i=0;i<6;++i)if(result[i]!=Float.floatToRawIntBits(values[i+6]))throw new AssertionError("Unsuccessful march changed outputs");noProbe|=result[8]==0;limit|=result[8]==100;normalCounts|=1<<result[9];results.add(result);}}
  int observations=0;
  try(BufferedReader r=new BufferedReader(new InputStreamReader(context.getAssets().open("terrain-march-reference.tsv"),"UTF-8"))){String l;while((l=r.readLine())!=null){String[] columns=l.trim().split("\\s+");int index=Integer.parseInt(columns[0]);int[] actual=results.get(index);for(int i=0;i<622;++i){int expected=word(columns[i+2]);float a=Float.intBitsToFloat(actual[i]),b=Float.intBitsToFloat(expected);boolean numeric=i<6||i>=10;if(actual[i]!=expected&&!(numeric&&Float.isFinite(a)&&Float.isFinite(b)&&Math.abs(ordered(actual[i])-ordered(expected))<=1))throw new AssertionError("Terrain march "+index+"/"+columns[1]+"/"+i+": "+actual[i]+" vs "+expected);}observations++;}}
  if(observations!=2048||results.size()!=1024||!noProbe||!limit||(normalCounts&17)!=17)throw new AssertionError("Terrain march coverage");return observations;
 }
}
