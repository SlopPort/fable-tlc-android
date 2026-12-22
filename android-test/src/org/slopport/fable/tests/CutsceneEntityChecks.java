package org.slopport.fable.tests;
import android.app.Instrumentation;
import android.os.Bundle;
import java.io.*;
import org.json.*;
import org.slopport.fable.CutsceneEntityState;

public final class CutsceneEntityChecks extends Instrumentation {
 private static void check(boolean yes,String message){if(!yes)throw new AssertionError(message);}
 private static final class Fixture implements CutsceneEntityState.Host,CutsceneEntityState.Entity,CutsceneEntityState.Physics {
  boolean present,physics;int flags;float[] position;float yaw;int[] calls=new int[3];
  public void refreshMetadata(){calls[1]++;}public CutsceneEntityState.Entity entity(){calls[0]++;return present?this:null;}
  public int flags(){return flags;}public CutsceneEntityState.Physics physics(){return physics?this:null;}
  public float[] position(){return position;}public float yaw(){calls[2]++;return yaw;}
 }
 @Override public void onCreate(Bundle args){super.onCreate(args);start();}
 @Override public void onStart(){Bundle result=new Bundle();try{
  ByteArrayOutputStream data=new ByteArrayOutputStream();try(InputStream in=getContext().getAssets().open("cutscene-entity-expected.json")){byte[] b=new byte[8192];int n;while((n=in.read(b))!=-1)data.write(b,0,n);}
  JSONObject reference=new JSONObject(new String(data.toByteArray(),"UTF-8"));JSONArray cases=reference.getJSONArray("cases");int observations=0;
  for(int i=0;i<cases.length();i++){
   JSONObject c=cases.getJSONObject(i);Fixture f=new Fixture();f.flags=c.getInt("flags");f.present=c.getBoolean("present");f.physics=c.getBoolean("physics");CutsceneEntityState state=new CutsceneEntityState(f);JSONArray steps=c.getJSONArray("steps");
   for(int step=0;step<6;step++){
    f.position=new float[]{(float)i+(float)step*.125f,-(float)step,(float)step*.25f};f.yaw=(float)step*.125f;
    if(step==3)f.flags|=1;if(step==4)f.present=false;if(step==5){f.present=true;f.flags&=~1;f.physics=true;}
    f.calls=new int[3];if(step!=1)state.refresh();boolean available=state.available();JSONObject expected=steps.getJSONObject(step);
    check(available==(expected.getInt("available")!=0),"Availability "+i+"/"+step);JSONArray calls=expected.getJSONArray("calls"),pose=expected.getJSONArray("pose");float[] actual=state.pose();
    for(int k=0;k<3;k++)check(f.calls[k]==calls.getInt(k),"Callback counts "+i+"/"+step+"/"+k);
    for(int k=0;k<4;k++)check(Float.floatToRawIntBits(actual[k])==(int)pose.getLong(k),"Cached pose bits "+i+"/"+step+"/"+k);observations++;
    actual[0]+=100;check(Float.floatToRawIntBits(state.pose()[0])==(int)pose.getLong(0),"Pose array was shared");
   }
  }
  JSONArray enumeration=reference.getJSONArray("enumeration");for(int i=0;i<enumeration.length();i++)check(CutsceneEntityState.creatureInGlobalList(i/64,0x80000000|(i%64))==(enumeration.getInt(i)!=0),"Global-list predicate "+i);
  int registryCases=CutsceneRegistryChecks.run(getContext());
  final CutsceneEntityState[] nested=new CutsceneEntityState[1];nested[0]=new CutsceneEntityState(new CutsceneEntityState.Host(){public void refreshMetadata(){nested[0].refresh();}public CutsceneEntityState.Entity entity(){return null;}});boolean rejected=false;try{nested[0].refresh();}catch(IllegalStateException expected){rejected=true;}check(rejected,"Reentrant refresh accepted");
  JSONObject report=new JSONObject().put("status","pass").put("registry_cases",registryCases).put("registry_lifecycle",true).put("pose_observations",observations).put("enumeration_observations",enumeration.length()).put("detached_pose",true).put("reentrant_rejected",true).put("process_64_bit",android.os.Process.is64Bit());result.putString("report",report.toString());finish(-1,result);
 }catch(Throwable failure){result.putString("failure",failure.toString());finish(1,result);}}
}
