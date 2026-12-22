package org.slopport.fable.tests;
import android.app.Instrumentation;
import android.os.*;
import java.io.*;
import org.json.*;
import org.slopport.fable.NativeCutscene;

public final class CutsceneFacingChecks extends Instrumentation {
 private static void check(boolean yes,String message){if(!yes)throw new AssertionError(message);}
 private static float[] values(JSONArray bits)throws Exception{float[] out=new float[bits.length()];for(int i=0;i<out.length;i++)out[i]=Float.intBitsToFloat((int)bits.getLong(i));return out;}
 private static void compare(float[] actual,JSONArray expected,boolean angles,String where)throws Exception{
  check(actual.length==expected.length(),"Shape "+where);
  for(int i=0;i<actual.length;i++){
   int bits=(int)expected.getLong(i);float original=Float.intBitsToFloat(bits);
   check(!Float.isNaN(actual[i])&&!Float.isInfinite(actual[i]),"Nonfinite "+where);
   check(angles?Float.floatToRawIntBits(actual[i])==bits:Math.abs((double)actual[i]-original)<=1e-12,"Facing mismatch "+where+" axis "+i+" actual "+actual[i]+" expected "+original);
  }
 }
 @Override public void onCreate(Bundle args){super.onCreate(args);start();}
 @Override public void onStart(){Bundle result=new Bundle();try{
  ByteArrayOutputStream data=new ByteArrayOutputStream();try(InputStream in=getContext().getAssets().open("cutscene-facing-expected.json")){byte[] b=new byte[8192];int n;while((n=in.read(b))!=-1)data.write(b,0,n);}
  JSONArray cases=new JSONObject(new String(data.toByteArray(),"UTF-8")).getJSONArray("cases");int observations=0,constructors=0;
  for(int c=0;c<cases.length();c++){
   JSONObject item=cases.getJSONObject(c);JSONArray refs=item.getJSONArray("references");float[] constructed=item.getString("kind").equals("C")?NativeCutscene.facingRhs(values(item.getJSONArray("values"))):null;
   for(int r=0;r<refs.length();r++){
    JSONObject ref=refs.getJSONObject(r);String where=c+"/"+ref.getInt("precision");
    if(constructed!=null){compare(constructed,ref.getJSONArray("rhs"),false,where);constructors++;}
    compare(NativeCutscene.facingAngles(values(ref.getJSONArray("rhs"))),ref.getJSONArray("angles"),true,where);observations++;
   }
  }
  int rejected=0;
  for(float[] input:new float[][]{null,new float[2],{Float.NaN,0,0},{0,Float.POSITIVE_INFINITY,0}}){try{NativeCutscene.facingRhs(input);throw new AssertionError("Accepted invalid turns");}catch(IOException expected){rejected++;}}
  for(float[] input:new float[][]{null,new float[5],new float[6],{0,0,1,0,0,1},{0,0,Float.NaN,1,0,0},{0,0,1,Float.POSITIVE_INFINITY,0,0}}){try{NativeCutscene.facingAngles(input);throw new AssertionError("Accepted invalid basis");}catch(IOException expected){rejected++;}}
  JSONObject report=new JSONObject();report.put("status","pass");report.put("cases",cases.length());report.put("angle_observations",observations);report.put("constructor_observations",constructors);report.put("invalid_rejected",rejected);report.put("process_64_bit",android.os.Process.is64Bit());result.putString("report",report.toString());finish(-1,result);
 }catch(Throwable failure){result.putString("error",failure.toString());finish(1,result);}}
}
