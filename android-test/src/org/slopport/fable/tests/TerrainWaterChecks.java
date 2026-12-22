package org.slopport.fable.tests;
import android.content.Context;
import java.io.*;
import java.util.*;
import org.json.*;
import org.slopport.fable.NativeScene;
final class TerrainWaterChecks {
 private static native int[] evaluate(int[] values)throws IOException;
 private static int word(String s){return (int)Long.parseLong(s);}
 static int[] run(Context context,NativeScene scene)throws Exception{
  ArrayList<int[]> results=new ArrayList<>();
  try(BufferedReader r=new BufferedReader(new InputStreamReader(context.getAssets().open("terrain-water-inputs.tsv"),"UTF-8"))){String l;while((l=r.readLine())!=null){String[] c=l.trim().split("\\s+");int[] v=new int[52];for(int i=0;i<52;++i)v[i]=word(c[i]);int[] actual=evaluate(v);if(actual.length!=19)throw new AssertionError("Water shape");results.add(actual);}}
  int observations=0;
  try(BufferedReader r=new BufferedReader(new InputStreamReader(context.getAssets().open("terrain-water-reference.tsv"),"UTF-8"))){String l;while((l=r.readLine())!=null){String[] c=l.trim().split("\\s+");int index=Integer.parseInt(c[0]);int[] actual=results.get(index);for(int i=0;i<19;++i)if(actual[i]!=word(c[i+2]))throw new AssertionError("Water "+index+"/"+c[1]+"/"+i+": "+actual[i]+" vs "+word(c[i+2]));observations++;}}
  ByteArrayOutputStream bytes=new ByteArrayOutputStream();try(InputStream in=context.getAssets().open("terrain-water-retail.json")){byte[] b=new byte[8192];int n;while((n=in.read(b))>0)bytes.write(b,0,n);}JSONArray probes=new JSONObject(bytes.toString("UTF-8")).getJSONArray("probes");int nonzero=0;HashSet<String> maps=new HashSet<>();
  for(int i=0;i<probes.length();++i){JSONObject p=probes.getJSONObject(i);float x=(float)p.getDouble("x"),y=(float)p.getDouble("y");int before=Float.floatToRawIntBits(scene.groundHeight(x,y));float actual=scene.loadedTerrainWaterHeight(x,y);int expected=(int)p.getLong("height_bits");if(Float.floatToRawIntBits(actual)!=expected)throw new AssertionError("Loaded water "+i+": "+actual+" vs "+Float.intBitsToFloat(expected));if(actual!=0)nonzero++;maps.add(p.getString("map"));if(Float.floatToRawIntBits(scene.groundHeight(x,y))!=before)throw new AssertionError("Water changed base height");}
  float[][] missing={{-1e8f,-1e8f},{1e8f,1e8f},{Float.NaN,0},{0,Float.POSITIVE_INFINITY},{Float.MAX_VALUE,0}};
  for(float[] p:missing)if(!Float.isNaN(scene.loadedTerrainWaterHeight(p[0],p[1])))throw new AssertionError("Missing water fabricated a height");
  if(observations!=8192||results.size()!=4096||probes.length()!=384||nonzero!=190||maps.size()!=3)throw new AssertionError("Water coverage");return new int[]{observations,probes.length(),nonzero,missing.length};
 }
}
