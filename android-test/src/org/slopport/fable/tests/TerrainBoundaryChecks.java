package org.slopport.fable.tests;
import android.content.Context;
import java.io.*;
import java.util.*;
import org.json.*;
import org.slopport.fable.NativeScene;
final class TerrainBoundaryChecks {
 private static native int[] evaluate(float[] values,int selector)throws IOException;
 private static int word(String s){return (int)Long.parseLong(s);}
 private static long ordered(int bits){return bits<0?0x80000000L-(bits&0x7fffffffL):0x80000000L+bits;}
 private static void equal(int a,int b,String label){float x=Float.intBitsToFloat(a),y=Float.intBitsToFloat(b);if(a!=b&&!(Float.isFinite(x)&&Float.isFinite(y)&&Math.abs(ordered(a)-ordered(b))<=1))throw new AssertionError("Terrain boundary "+label+": "+x+" vs "+y);}
 static int[] run(Context context,NativeScene scene)throws Exception{
  ArrayList<int[]> results=new ArrayList<>();
  try(BufferedReader r=new BufferedReader(new InputStreamReader(context.getAssets().open("terrain-boundary-inputs.tsv"),"UTF-8"))){String l;while((l=r.readLine())!=null){String[] c=l.trim().split("\\s+");float[] values=new float[12];for(int i=0;i<12;++i)values[i]=Float.intBitsToFloat(word(c[i+2]));int[] result=evaluate(values,word(c[1]));if(result[6]==0)for(int i=0;i<6;++i)if(result[i]!=Float.floatToRawIntBits(values[i+6]))throw new AssertionError("Boundary false changed outputs");results.add(result);}}
  int observations=0;
  try(BufferedReader r=new BufferedReader(new InputStreamReader(context.getAssets().open("terrain-boundary-reference.tsv"),"UTF-8"))){String l;while((l=r.readLine())!=null){String[] c=l.trim().split("\\s+");int index=Integer.parseInt(c[0]);int[] actual=results.get(index);for(int i=0;i<11;++i){int expected=word(c[i+2]);if(i<6)equal(actual[i],expected,index+"/"+c[1]+"/"+i);else if(actual[i]!=expected)throw new AssertionError("Boundary protocol "+index+"/"+i);}observations++;}}
  ByteArrayOutputStream bytes=new ByteArrayOutputStream();try(InputStream in=context.getAssets().open("terrain-boundary-retail.json")){byte[] b=new byte[8192];int n;while((n=in.read(b))>0)bytes.write(b,0,n);}JSONArray rays=new JSONObject(bytes.toString("UTF-8")).getJSONArray("rays");HashSet<String> maps=new HashSet<>();int[] hits=new int[2];
  for(int i=0;i<rays.length();++i){JSONObject ray=rays.getJSONObject(i);maps.add(ray.getString("map"));float[] start=point(ray.getJSONArray("start")),end=point(ray.getJSONArray("end"));int before=Float.floatToRawIntBits(scene.groundHeight(start[0],start[1]));int selector=ray.getInt("selector");float[] result=scene.loadedTerrainBoundary(start,end,selector!=0);if(result.length!=7||result[0]!=(ray.getBoolean("hit")?1:0))throw new AssertionError("Loaded boundary status "+i+": "+result[0]);if(result[0]==1){hits[selector]++;JSONArray expected=ray.getJSONArray("point_normal_bits");for(int k=0;k<6;++k)equal(Float.floatToRawIntBits(result[k+1]),(int)expected.getLong(k),"retail/"+i+"/"+k);}else for(int k=1;k<7;++k)if(!Float.isNaN(result[k]))throw new AssertionError("Clear boundary acquired output");if(Float.floatToRawIntBits(scene.groundHeight(start[0],start[1]))!=before)throw new AssertionError("Boundary changed height");}
  for(float[] p:new float[][]{{-1e8f,-1e8f,0},{1e8f,1e8f,0},{Float.NaN,0,0},{0,Float.POSITIVE_INFINITY,0}}){float[] result=scene.loadedTerrainBoundary(p,new float[]{p[0]+32,p[1]+32,1},false);if(result.length!=7||result[0]!=-1)throw new AssertionError("Unavailable boundary acquired a result");for(int k=1;k<7;++k)if(!Float.isNaN(result[k]))throw new AssertionError("Unavailable boundary acquired output");}
  try{scene.loadedTerrainBoundary(new float[2],new float[3],false);throw new AssertionError("Invalid boundary shape accepted");}catch(IllegalArgumentException expected){}
  if(observations!=2048||results.size()!=1024||rays.length()!=384||maps.size()!=3||hits[0]==0||hits[1]==0)throw new AssertionError("Boundary coverage");return new int[]{observations,rays.length(),hits[0]+hits[1],5};
 }
 private static float[] point(JSONArray a)throws Exception{return new float[]{(float)a.getDouble(0),(float)a.getDouble(1),(float)a.getDouble(2)};}
}
