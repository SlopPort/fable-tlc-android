package org.slopport.fable.tests;
import android.app.*;
import android.content.Intent;
import android.view.*;
import android.widget.Button;
import android.os.SystemClock;
import java.lang.reflect.Field;
import org.json.JSONObject;
import org.json.JSONArray;
import org.slopport.fable.NativeSimulation;

final class SimulationScreenChecks {
 private int checks;
 private void require(boolean ok,String name){if(!ok)throw new AssertionError(name);checks++;}
 private Object field(Object object,String name)throws Exception{Field f=object.getClass().getDeclaredField(name);f.setAccessible(true);return f.get(object);}
 private long frames(Activity screen)throws Exception{return ((Long)field(screen,"completedFrames")).longValue();}
 private void awaitFrames(Activity screen,long target)throws Exception{
  long deadline=SystemClock.uptimeMillis()+8000;
  while(frames(screen)<target&&SystemClock.uptimeMillis()<deadline)Thread.sleep(20);
  require(frames(screen)>=target,"Live Choreographer frames completed");
 }
 private Button find(View root,String text){
  if(root instanceof Button&&((Button)root).getText().toString().equals(text))return (Button)root;
  if(root instanceof ViewGroup){ViewGroup group=(ViewGroup)root;for(int i=0;i<group.getChildCount();i++){Button b=find(group.getChildAt(i),text);if(b!=null)return b;}}
  return null;
 }
 JSONObject run(Instrumentation test)throws Exception {
  Activity screen=test.startActivitySync(new Intent().setClassName(test.getTargetContext(),"org.slopport.fable.SimulationActivity").addFlags(Intent.FLAG_ACTIVITY_NEW_TASK));
  Activity cover=null;
  JSONObject report=new JSONObject();
  JSONArray profiles=new JSONArray();
  NativeSimulation session=(NativeSimulation)field(screen,"simulation");
  try {
   awaitFrames(screen,8);require(((Long)field(field(screen,"motion"),"completedDraws"))>0,"Motion view actually drawn");
   for(int fps:new int[]{30,60}){
    Button button=find(screen.getWindow().getDecorView(),fps+" FPS");require(button!=null,"FPS button exists");
    test.runOnMainSync(()->button.performClick());awaitFrames(screen,frames(screen)+8);
    require(((Integer)field(screen,"fps"))==fps,"FPS selection applied");
    double[] snapshot=(double[])field(screen,"lastState");require(snapshot[0]>0&&snapshot[1]>0,"Live native motion advanced");
    JSONObject profile=(JSONObject)screen.getClass().getMethod("metricsSnapshot").invoke(screen);
    require(profile.getInt("selected_fps")==fps&&profile.getJSONObject("intervals").getInt("samples")>=7,"Separate metric window for selected FPS");profiles.put(profile);
   }
   cover=test.startActivitySync(new Intent().setClassName(test.getTargetContext(),"org.slopport.fable.MainActivity").addFlags(Intent.FLAG_ACTIVITY_NEW_TASK));
   test.waitForIdleSync();long paused=frames(screen);require(!(Boolean)field(screen,"running"),"Simulation Activity paused");
   Thread.sleep(200);require(frames(screen)==paused,"No simulation frame callbacks while paused");
   final Activity top=cover;test.runOnMainSync(()->top.finish());cover=null;test.waitForIdleSync();awaitFrames(screen,paused+8);
   require((Boolean)field(screen,"running"),"Simulation resumes");
   JSONObject metrics=(JSONObject)screen.getClass().getMethod("metricsSnapshot").invoke(screen);
   require(metrics.getJSONObject("intervals").getInt("samples")>0&&metrics.getLong("work_thread_cpu_ns")>0&&metrics.getLong("pss_kb")>0,"Simulation metrics sampled");
   return report.put("status","pass").put("frames",frames(screen)).put("pause_stopped_callbacks",true).put("canvas_drawn",true).put("metrics",metrics).put("profiles",profiles);
  }finally{
   if(cover!=null){final Activity top=cover;test.runOnMainSync(()->top.finish());}
   test.runOnMainSync(()->screen.finish());test.waitForIdleSync();
   // finish schedules destruction; an idle main queue alone does not guarantee it.
   long deadline=SystemClock.uptimeMillis()+5000;boolean[] destroyed={false};
   while(!destroyed[0]&&SystemClock.uptimeMillis()<deadline){test.runOnMainSync(()->destroyed[0]=screen.isDestroyed());if(!destroyed[0])Thread.sleep(20);}
   require(destroyed[0],"Activity destruction completed");
   boolean closed=false;try{session.frame(0);}catch(IllegalStateException expected){closed=true;}require(closed,"Activity destruction releases native session");
   report.put("checks",checks);
  }
 }
}
