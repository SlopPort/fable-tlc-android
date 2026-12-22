package org.slopport.fable.tests;
import android.app.Instrumentation;
import android.os.Bundle;
import java.io.*;
import org.json.*;
import org.slopport.fable.CutsceneActors;

public final class CutsceneActorChecks extends Instrumentation {
 @Override public void onCreate(Bundle args){super.onCreate(args);start();}
 @Override public void onStart(){Bundle result=new Bundle();try{
  ByteArrayOutputStream bytes=new ByteArrayOutputStream();try(InputStream in=getContext().getAssets().open("cutscene-actor-expected.json")){byte[] b=new byte[4096];int n;while((n=in.read(b))!=-1)bytes.write(b,0,n);}
  JSONArray cases=new JSONObject(new String(bytes.toByteArray(),"UTF-8")).getJSONArray("cases");
  for(int i=0;i<cases.length();i++){
   final JSONObject c=cases.getJSONObject(i);final int[] calls=new int[4];
   CutsceneActors<Integer> actors=new CutsceneActors<>(new CutsceneActors.Host<Integer>(){
    public Integer hero(){calls[0]++;return 100;}
    public Integer world(String name){calls[1]++;return 300;}
   });
   final boolean present=c.getBoolean("resource_present");
   actors.bind(c.getString("bound_name"),new CutsceneActors.Resource<Integer>(){
    public boolean available(){calls[2]++;return present;}
    public Integer actor(){calls[3]++;return 200;}
   });
   actors.registerActor("NOVI_Theresa");actors.registerActor("NOVI_Theresa");actors.registerActor("");
   String query=c.isNull("query")?null:c.getString("query");int resolved=actors.resolve(query);
   if(resolved!=c.getInt("result_identity")||calls[0]!=c.getInt("hero_calls")||calls[1]!=c.getInt("world_calls")||calls[3]!=c.getInt("resource_calls"))throw new AssertionError("Original resolver route differs: "+i);
   boolean matches=(query==null?"":query).equals(c.getString("bound_name"))&&!"HERO".equals(query);
   if(calls[2]!=(matches?(present?2:1):0)||actors.registeredNames().length!=1)throw new AssertionError("Resource checks/registration differ");
  }
  final int[] checked={0};CutsceneActors<Integer> changing=new CutsceneActors<>(new CutsceneActors.Host<Integer>(){public Integer hero(){return 100;}public Integer world(String name){return 300;}});
  changing.bind("Theresa",new CutsceneActors.Resource<Integer>(){public boolean available(){return ++checked[0]==1;}public Integer actor(){throw new AssertionError("Unavailable resource used");}});
  if(changing.resolve("Theresa")!=300||checked[0]!=2)throw new AssertionError("Second resource check omitted");
  result.putString("report",new JSONObject().put("status","pass").put("original_actor_cases",cases.length()).put("registration_separate",true).put("second_resource_check",true).put("process_64_bit",android.os.Process.is64Bit()).toString());finish(-1,result);
 }catch(Throwable failure){result.putString("failure",failure.toString());finish(0,result);}}
}
