package org.slopport.fable.tests;
import android.app.Instrumentation;
import android.os.Bundle;
import java.io.*;
import org.json.*;
import org.slopport.fable.*;
public final class CutsceneRemoveChecks extends Instrumentation {
 private static void check(boolean yes,String message){if(!yes)throw new AssertionError(message);}
 @Override public void onCreate(Bundle args){super.onCreate(args);start();}
 @Override public void onStart(){Bundle result=new Bundle();try{
  ByteArrayOutputStream data=new ByteArrayOutputStream();try(InputStream in=getContext().getAssets().open("cutscene-remove-expected.json")){byte[] b=new byte[4096];int n;while((n=in.read(b))!=-1)data.write(b,0,n);}JSONArray cases=new JSONObject(new String(data.toByteArray(),"UTF-8")).getJSONArray("cases");
  for(int i=0;i<cases.length();i++){
   JSONObject c=cases.getJSONObject(i);int state=c.getInt("availability");int[] observed=new int[6];Integer target=state==0?null:state;
   CutsceneActors<Integer> actors=new CutsceneActors<>(new CutsceneActors.Host<Integer>(){public Integer hero(){observed[0]++;return target;}public Integer world(String name){observed[0]++;check(name.equals(c.optString("name")),"Wrong Remove target");return target;}});
   CutsceneRemove<Integer> remove=new CutsceneRemove<>(new CutsceneRemove.Host<Integer>(){
    public boolean alive(Integer actor){observed[1]++;return actor!=null&&actor==2;}
    public boolean remove(Integer actor,boolean option,boolean forced){observed[2]++;observed[4]=option?1:0;observed[5]=forced?1:0;return true;}
    public boolean removeDead(String name){observed[3]++;check(name.equals(c.optString("name")),"Wrong dead selector");return true;}
   },actors);
   String[] fields=new String[14];java.util.Arrays.fill(fields,"");fields[2]=c.getString("name");fields[3]=c.getString("mode");check(remove.execute(0,3,"Remove",fields),"Authored boundary not accepted");
   String[] keys={"resolve_calls","alive_calls","remove_calls","dead_calls","option","forced"};for(int k=0;k<keys.length;k++)check(observed[k]==c.getInt(keys[k]),"Original Remove routing "+i+"/"+keys[k]);
  }
  result.putString("report",new JSONObject().put("status","pass").put("observations",cases.length()).put("process_64_bit",android.os.Process.is64Bit()).toString());finish(-1,result);
 }catch(Throwable failure){result.putString("failure",failure.toString());finish(1,result);}}
}
