package org.slopport.fable.tests;
import android.app.Instrumentation;
import android.os.Bundle;
import java.io.*;
import java.util.ArrayList;
import org.json.*;
import org.slopport.fable.*;

public final class CutscenePumpChecks extends Instrumentation {
 @Override public void onCreate(Bundle args){super.onCreate(args);start();}
 @Override public void onStart(){Bundle result=new Bundle();try{
  ByteArrayOutputStream bytes=new ByteArrayOutputStream();try(InputStream in=getContext().getAssets().open("cutscene-pump-expected.json")){byte[] b=new byte[4096];int n;while((n=in.read(b))!=-1)bytes.write(b,0,n);}
  JSONArray scenarios=new JSONObject(new String(bytes.toByteArray(),"UTF-8")).getJSONArray("scenarios");int actions=0;
  for(int s=0;s<scenarios.length();s++){
   final ArrayList<String> events=new ArrayList<>();final int[] calls=new int[3];final int[] skipAfter={-1};final CutscenePump[] current={null};
   CutscenePump.Host host=new CutscenePump.Host(){
    public void scriptFrame(){events.add("F");calls[0]++;}
    public void sound(int timecode){if(current[0].timecode()!=timecode)throw new AssertionError("Timecode changed before sound callback");events.add("S:"+timecode);calls[1]++;}
    public boolean skipped(){calls[2]++;return skipAfter[0]>=0&&calls[2]>skipAfter[0];}
   };
   try(CutscenePump pump=new CutscenePump(host)){current[0]=pump;
    if(pump.pending()||pump.timecode()!=-1||!pump.scriptFramesEnabled())throw new AssertionError("Initial controller state differs");
    JSONArray commands=scenarios.getJSONObject(s).getJSONArray("actions");
    for(int i=0;i<commands.length();i++){
     JSONObject c=commands.getJSONObject(i);String kind=c.getString("kind");events.clear();calls[0]=calls[1]=calls[2]=0;skipAfter[0]=c.optInt("skip_after",-1);
     String token=c.isNull("token")?null:c.optString("token",null);
     if(kind.equals("script"))pump.setScriptFrame(token);else if(kind.equals("start"))pump.startTimeCode();else if(kind.equals("frames"))pump.beginFrames(token);else if(kind.equals("pause"))pump.beginPause((float)c.getDouble("seconds"));else throw new AssertionError("Unknown own fixture kind");
     int requests=0;while(pump.pending()){pump.advance();if(++requests>64)throw new AssertionError("Unbounded own fixture");}
     if(pump.advance()||pump.scriptFramesEnabled()!=c.getBoolean("enabled")||pump.timecode()!=c.getInt("timecode")||calls[0]!=c.getInt("script_pumps")||calls[1]!=c.getInt("sound_pumps")||calls[2]!=c.getInt("skip_checks"))throw new AssertionError("Original sequential state differs: "+s+"/"+i);
     JSONArray expected=c.getJSONArray("events");if(events.size()!=expected.length())throw new AssertionError("Callback sequence size differs");for(int j=0;j<events.size();j++)if(!events.get(j).equals(expected.getString(j)))throw new AssertionError("Callback order differs");actions++;
    }
   }
  }
  CutscenePump.Host silent=new CutscenePump.Host(){public void scriptFrame(){}public void sound(int timecode){}public boolean skipped(){return false;}};
  int busyRejected=0;try(CutscenePump pump=new CutscenePump(silent)){
   pump.beginFrames("2");try{pump.startTimeCode();}catch(IllegalStateException expected){busyRejected++;}try{pump.setScriptFrame("false");}catch(IllegalStateException expected){busyRejected++;}try{pump.beginPause(0);}catch(IllegalStateException expected){busyRejected++;}
   if(!pump.pending()||pump.timecode()!=-1||!pump.scriptFramesEnabled())throw new AssertionError("Busy rejection changed state");while(pump.pending())pump.advance();
   boolean invalid=false;try{pump.beginPause(Float.NaN);}catch(IOException expected){invalid=true;}if(!invalid||pump.pending())throw new AssertionError("Invalid wait partially committed");
  }
  if(busyRejected!=3)throw new AssertionError("Busy controller accepted command");
  CutscenePump failed=new CutscenePump(new CutscenePump.Host(){public void scriptFrame(){}public void sound(int code){throw new IllegalArgumentException("own callback failure");}public boolean skipped(){return false;}});failed.beginFrames("2");boolean hostFailed=false;try{failed.advance();}catch(IllegalArgumentException expected){hostFailed=true;}boolean terminal=false;try{failed.advance();}catch(IllegalStateException expected){terminal=true;}failed.close();if(!hostFailed||!terminal)throw new AssertionError("Failed callback remained resumable");
  CutscenePump closed=new CutscenePump(silent);closed.beginPause(1);closed.close();closed.close();boolean refused=false;try{closed.advance();}catch(IllegalStateException expected){refused=true;}if(!refused)throw new AssertionError("Closed controller advanced");
  result.putString("report",new JSONObject().put("status","pass").put("sequences",scenarios.length()).put("command_bodies",actions).put("busy_rejections",busyRejected).put("callback_failure_terminal",true).put("closed_checked",true).put("process_64_bit",android.os.Process.is64Bit()).toString());finish(-1,result);
 }catch(Throwable failure){result.putString("failure",failure.toString());finish(0,result);}}
}
