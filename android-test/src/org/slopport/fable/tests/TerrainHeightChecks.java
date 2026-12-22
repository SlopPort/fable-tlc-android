package org.slopport.fable.tests;
import android.content.Context;
import java.io.*;
import java.util.*;
import org.json.*;
import org.slopport.fable.NativeScene;
final class TerrainHeightChecks {
 private static native int evaluate(float[] values)throws IOException;
 private static int word(String s){return (int)Long.parseLong(s);}
 private static long ordered(int bits){return bits<0?0x80000000L-(bits&0x7fffffffL):0x80000000L+bits;}
 private static void equal(int actual,int expected,String label){float a=Float.intBitsToFloat(actual),b=Float.intBitsToFloat(expected);if(actual!=expected&&!(Float.isFinite(a)&&Float.isFinite(b)&&Math.abs(ordered(actual)-ordered(expected))<=1))throw new AssertionError("Terrain height "+label+": "+a+" vs "+b);}
 static int[] run(Context context,NativeScene scene)throws Exception{
  ArrayList<Integer> results=new ArrayList<>();
  try(BufferedReader r=new BufferedReader(new InputStreamReader(context.getAssets().open("terrain-height-inputs.tsv"),"UTF-8"))){String l;while((l=r.readLine())!=null){String[] columns=l.trim().split("\\s+");float[] values=new float[27];for(int i=0;i<27;++i)values[i]=Float.intBitsToFloat(word(columns[i]));results.add(evaluate(values));}}
  int observations=0;
  try(BufferedReader r=new BufferedReader(new InputStreamReader(context.getAssets().open("terrain-height-reference.tsv"),"UTF-8"))){String l;while((l=r.readLine())!=null){String[] columns=l.trim().split("\\s+");int index=Integer.parseInt(columns[0]);equal(results.get(index),word(columns[2]),index+"/"+columns[1]);observations++;}}
  ByteArrayOutputStream bytes=new ByteArrayOutputStream();try(InputStream in=context.getAssets().open("terrain-height-retail.json")){byte[] b=new byte[8192];int n;while((n=in.read(b))>0)bytes.write(b,0,n);}JSONArray probes=new JSONObject(bytes.toString("UTF-8")).getJSONArray("probes");HashSet<String> maps=new HashSet<>();
  for(int i=0;i<probes.length();++i){JSONObject probe=probes.getJSONObject(i);maps.add(probe.getString("map"));float actual=scene.groundHeight((float)probe.getDouble("x"),(float)probe.getDouble("y"));equal(Float.floatToRawIntBits(actual),(int)probe.getLong("height_bits"),"retail/"+i);}
  if(observations!=8192||results.size()!=4096||probes.length()!=384||maps.size()!=3)throw new AssertionError("Terrain height coverage");return new int[]{observations,probes.length()};
 }
}
