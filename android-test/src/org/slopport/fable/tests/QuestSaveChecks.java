package org.slopport.fable.tests;
import android.app.Instrumentation;
import android.os.Bundle;
import java.lang.reflect.*;
import org.json.JSONObject;

/** Exercises post-load quest events with immediately completed dialogue callbacks. */
public final class QuestSaveChecks extends Instrumentation {
 @Override public void onCreate(Bundle args){super.onCreate(args);start();}
 @Override public void onStart(){Bundle result=new Bundle();try{
  Class<?> questType=Class.forName("org.slopport.fable.BirthdayQuest"),hostType=Class.forName("org.slopport.fable.BirthdayQuest$Host");
  java.util.concurrent.atomic.AtomicBoolean atOutro=new java.util.concurrent.atomic.AtomicBoolean(false);
  Object host=Proxy.newProxyInstance(hostType.getClassLoader(),new Class<?>[]{hostType},(proxy,method,args)->{
   if(method.getName().equals("say")){if(args[1]!=null)((Runnable)args[1]).run();return null;}
   if(method.getName().equals("ask")){((Runnable)args[1]).run();return null;}
   if(method.getName().equals("text"))return args[0];
   if(method.getName().equals("actor"))return -1;
   if(method.getName().equals("atOutro"))return atOutro.get();
   if(method.getName().equals("hero"))return new float[]{0,0};
   return null;
  });
  Constructor<?> ctor=questType.getDeclaredConstructor(hostType);ctor.setAccessible(true);
  Method hit=questType.getDeclaredMethod("onHit",int.class,String.class),encode=questType.getDeclaredMethod("toJson"),decode=questType.getDeclaredMethod("fromJson",JSONObject.class),state=questType.getDeclaredMethod("state");
  for(Method method:new Method[]{hit,encode,decode,state})method.setAccessible(true);
  Object first=ctor.newInstance(host);String before=(String)state.invoke(first);
  hit.invoke(first,0,"NOVI_Bully");
  if(before.equals(state.invoke(first)))throw new AssertionError("Partial hit does not trigger autosave state change");
  hit.invoke(first,0,"NOVI_Bully");hit.invoke(first,0,"NOVI_Victim");
  JSONObject saved=(JSONObject)encode.invoke(first);
  Object restored=ctor.newInstance(host);decode.invoke(restored,new JSONObject(saved.toString()));
  hit.invoke(restored,0,"NOVI_Victim");hit.invoke(restored,0,"NOVI_Bully");
  JSONObject after=(JSONObject)encode.invoke(restored);
  if(after.getInt("bad")!=1||after.getInt("victimHits")!=2)throw new AssertionError("Victim penalty repeated after load");
  if(after.getInt("bullyHits")!=3||!after.getBoolean("bullyScared"))throw new AssertionError("Partial bully combat progress lost");
  JSONObject legacy=new JSONObject(saved.toString());legacy.remove("bullyHits");legacy.remove("victimHits");legacy.remove("barrelsBroken");legacy.put("bullyScared",true);
  Object old=ctor.newInstance(host);decode.invoke(old,legacy);JSONObject migrated=(JSONObject)encode.invoke(old);
  if(migrated.getInt("bullyHits")!=3||migrated.getInt("victimHits")!=0||migrated.getInt("barrelsBroken")!=0)throw new AssertionError("Legacy counter defaults differ");
  Method talk=questType.getDeclaredMethod("onTalk",int.class,String.class);talk.setAccessible(true);
  JSONObject giftStart=new JSONObject().put("sweets",1);
  Object gift=ctor.newInstance(host);decode.invoke(gift,giftStart);
  talk.invoke(gift,0,"NOVI_Theresa");JSONObject delivered=(JSONObject)encode.invoke(gift);
  if(delivered.getInt("sweets")!=2||delivered.getBoolean("complete")||delivered.getInt("version")!=3||!delivered.getString("objective").endsWith("OBJECTIVE_05"))throw new AssertionError("Gift delivery prematurely completes quest");
  Object giftRestored=ctor.newInstance(host);decode.invoke(giftRestored,new JSONObject(delivered.toString()));
  talk.invoke(giftRestored,0,"NOVI_Theresa");JSONObject resumed=(JSONObject)encode.invoke(giftRestored);
  if(resumed.getBoolean("complete")||resumed.getInt("sweets")!=2)throw new AssertionError("Delivered gift state lost or completed after load");
  JSONObject oldGift=new JSONObject(delivered.toString());oldGift.remove("version");oldGift.put("complete",true);
  Object oldGiftRestored=ctor.newInstance(host);decode.invoke(oldGiftRestored,oldGift);JSONObject oldGiftState=(JSONObject)encode.invoke(oldGiftRestored);
  if(oldGiftState.getBoolean("complete")||oldGiftState.getInt("sweets")!=2)throw new AssertionError("Legacy premature completion was retained");
  Method tick=questType.getDeclaredMethod("tick",long.class);tick.setAccessible(true);
  tick.invoke(giftRestored,1L);
  if(((JSONObject)encode.invoke(giftRestored)).getBoolean("outroRequested"))throw new AssertionError("Outro requested outside marker");
  atOutro.set(true);String giftBefore=(String)state.invoke(giftRestored);tick.invoke(giftRestored,2L);
  JSONObject pending=(JSONObject)encode.invoke(giftRestored);
  if(!pending.getBoolean("outroRequested")||pending.getBoolean("complete")||giftBefore.equals(state.invoke(giftRestored)))throw new AssertionError("Outro request does not preserve incomplete quest or trigger save");
  Object waiting=ctor.newInstance(host);decode.invoke(waiting,pending);tick.invoke(waiting,3L);
  if(!((JSONObject)encode.invoke(waiting)).getBoolean("outroRequested"))throw new AssertionError("Pending outro lost after load");
  Object noGift=ctor.newInstance(host);tick.invoke(noGift,4L);
  if(((JSONObject)encode.invoke(noGift)).getBoolean("outroRequested"))throw new AssertionError("Outro requested without gift");
  result.putString("report",new JSONObject().put("status","pass").put("partial_combat_resumed",true).put("victim_penalty_once",true).put("counter_triggers_autosave",true).put("legacy_defaults",true).put("gift_is_not_quest_completion",true).put("gift_progress_restored",true).put("legacy_gift_completion_corrected",true).put("outro_request_saved",true).toString());finish(-1,result);
 }catch(Throwable error){result.putString("failure",error.toString());finish(0,result);}}
}
