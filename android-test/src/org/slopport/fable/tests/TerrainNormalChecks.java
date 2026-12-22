package org.slopport.fable.tests;
import android.content.Context;
import java.io.*;
import java.util.*;
import org.json.*;
import org.slopport.fable.NativeScene;
final class TerrainNormalChecks {
 private static native int[] evaluate(float[] values)throws IOException;
 private static int word(String s){return (int)Long.parseLong(s);}
 private static long ordered(int bits){return bits<0?0x80000000L-(bits&0x7fffffffL):0x80000000L+bits;}
 private static void equal(int actual,int expected,String label){float a=Float.intBitsToFloat(actual),b=Float.intBitsToFloat(expected);if(actual!=expected&&!(Float.isFinite(a)&&Float.isFinite(b)&&Math.abs(ordered(actual)-ordered(expected))<=1))throw new AssertionError("Terrain normal "+label+": "+a+" vs "+b);}
 static int[] run(Context context,NativeScene scene)throws Exception{
  ArrayList<int[]> results=new ArrayList<>();
  try(BufferedReader r=new BufferedReader(new InputStreamReader(context.getAssets().open("terrain-normal-inputs.tsv"),"UTF-8"))){String l;while((l=r.readLine())!=null){String[] columns=l.trim().split("\\s+");float[] values=new float[27];for(int i=0;i<27;++i)values[i]=Float.intBitsToFloat(word(columns[i]));results.add(evaluate(values));}}
  int observations=0;
  try(BufferedReader r=new BufferedReader(new InputStreamReader(context.getAssets().open("terrain-normal-reference.tsv"),"UTF-8"))){String l;while((l=r.readLine())!=null){String[] columns=l.trim().split("\\s+");int index=Integer.parseInt(columns[0]);int[] actual=results.get(index);for(int k=0;k<3;++k)equal(actual[k],word(columns[k+2]),index+"/"+columns[1]+"/"+k);observations++;}}
  ByteArrayOutputStream bytes=new ByteArrayOutputStream();try(InputStream in=context.getAssets().open("terrain-normal-retail.json")){byte[] b=new byte[8192];int n;while((n=in.read(b))>0)bytes.write(b,0,n);}JSONArray probes=new JSONObject(bytes.toString("UTF-8")).getJSONArray("probes");HashSet<String> maps=new HashSet<>();
  for(int i=0;i<probes.length();++i){JSONObject probe=probes.getJSONObject(i);maps.add(probe.getString("map"));float x=(float)probe.getDouble("x"),y=(float)probe.getDouble("y");int before=Float.floatToRawIntBits(scene.groundHeight(x,y));float[] actual=scene.groundNormal(x,y);if(actual.length!=3)throw new AssertionError("Normal shape");JSONArray expected=probe.getJSONArray("normal_bits");for(int k=0;k<3;++k)equal(Float.floatToRawIntBits(actual[k]),(int)expected.getLong(k),"retail/"+i+"/"+k);if(Float.floatToRawIntBits(scene.groundHeight(x,y))!=before)throw new AssertionError("Normal query changed height");}
  for(float[] p:new float[][]{{-1e8f,-1e8f},{1e8f,1e8f},{Float.NaN,0},{0,Float.POSITIVE_INFINITY}}){float[] result=scene.groundNormal(p[0],p[1]);if(result.length!=3)throw new AssertionError("Missing normal shape");for(float value:result)if(!Float.isNaN(value))throw new AssertionError("Missing loaded cell acquired a fabricated normal");}
  if(observations!=8192||results.size()!=4096||probes.length()!=384||maps.size()!=3)throw new AssertionError("Terrain normal coverage");return new int[]{observations,probes.length(),4};
 }
}
