package org.slopport.fable.tests;
import android.content.Context;
import java.io.*;
import java.util.*;
import org.json.*;
import org.slopport.fable.NativeScene;
final class TerrainFlagsChecks {
 private static native int[] evaluate(int[] values)throws IOException;
 static int[] run(Context context,NativeScene scene)throws Exception{
  ArrayList<int[]> results=new ArrayList<>();
  try(BufferedReader r=new BufferedReader(new InputStreamReader(context.getAssets().open("terrain-flags-inputs.tsv"),"UTF-8"))){String l;while((l=r.readLine())!=null){String[] columns=l.trim().split("\\s+");int[] values=new int[22];for(int i=0;i<22;++i)values[i]=Integer.parseInt(columns[i]);results.add(evaluate(values));}}
  int observations=0;
  try(BufferedReader r=new BufferedReader(new InputStreamReader(context.getAssets().open("terrain-flags-reference.tsv"),"UTF-8"))){String l;while((l=r.readLine())!=null){String[] c=l.trim().split("\\s+");int index=Integer.parseInt(c[0]);int[] actual=results.get(index);if(actual.length!=2||actual[0]!=Integer.parseInt(c[2])||actual[1]!=(int)Long.parseLong(c[4]))throw new AssertionError("Terrain cell conversion "+index+"/"+c[1]);observations++;}}
  ByteArrayOutputStream bytes=new ByteArrayOutputStream();try(InputStream in=context.getAssets().open("terrain-flags-retail.json")){byte[] b=new byte[8192];int n;while((n=in.read(b))>0)bytes.write(b,0,n);}JSONArray probes=new JSONObject(bytes.toString("UTF-8")).getJSONArray("probes");HashSet<String> maps=new HashSet<>();
  for(int i=0;i<probes.length();++i){JSONObject p=probes.getJSONObject(i);maps.add(p.getString("map"));float x=(float)p.getDouble("x"),y=(float)p.getDouble("y");int height=Float.floatToRawIntBits(scene.groundHeight(x,y));if(scene.groundCellFlags(x,y)!=p.getInt("flags"))throw new AssertionError("Loaded terrain cell flags "+i);if(Float.floatToRawIntBits(scene.groundHeight(x,y))!=height)throw new AssertionError("Cell query changed height");}
  for(float[] p:new float[][]{{-1e8f,-1e8f},{1e8f,1e8f},{Float.NaN,0},{0,Float.POSITIVE_INFINITY}})if(scene.groundCellFlags(p[0],p[1])!=-1)throw new AssertionError("Missing loaded cell acquired flags");
  if(observations!=8192||results.size()!=4096||probes.length()!=384||maps.size()!=3)throw new AssertionError("Terrain cell flags coverage");return new int[]{observations,probes.length(),4};
 }
}
