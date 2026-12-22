package org.slopport.fable.tests;
import android.app.Instrumentation;
import android.os.Bundle;
import java.io.*;
import org.json.*;
import org.slopport.fable.NativeCutscenePause;

public final class CutscenePauseChecks extends Instrumentation {
 @Override public void onCreate(Bundle args){super.onCreate(args);start();}
 @Override public void onStart(){Bundle result=new Bundle();try{
  ByteArrayOutputStream bytes=new ByteArrayOutputStream();try(InputStream in=getContext().getAssets().open("cutscene-pause-expected.json")){byte[] buffer=new byte[4096];int n;while((n=in.read(buffer))!=-1)bytes.write(buffer,0,n);}
  JSONArray cases=new JSONObject(new String(bytes.toByteArray(),"UTF-8")).getJSONArray("cases");
  for(int index=0;index<cases.length();index++){
   JSONObject c=cases.getJSONObject(index);float seconds=Float.intBitsToFloat((int)c.getLong("duration_bits"));
   int frames=0,sounds=0,checks=0,timecode=c.getInt("initial_timecode"),stop=c.getInt("skip_after");
   try(NativeCutscenePause pause=new NativeCutscenePause(seconds)){
    while(!pause.finished()){
     boolean skipped=false;if(pause.needsSkipCheck()){checks++;skipped=stop>=0&&checks>stop;}
     if(pause.advance(skipped)){if(c.getBoolean("script_frames_enabled"))frames++;sounds++;if(timecode!=-1)timecode++;}
     if(sounds>1000||checks>1000)throw new AssertionError("Pause did not terminate");
    }
    if(pause.advance(false)||!pause.finished())throw new AssertionError("Finished pause advanced");
   }
   JSONArray e=c.getJSONArray("expected");if(frames!=e.getInt(0)||sounds!=e.getInt(1)||checks!=e.getInt(2)||timecode!=e.getInt(3))throw new AssertionError("Original pause trace differs: "+index);
  }
  int invalid=0;for(float bad:new float[]{Float.NaN,Float.POSITIVE_INFINITY,Float.MAX_VALUE}){
   boolean failed=false;try(NativeCutscenePause pause=new NativeCutscenePause(bad)){}catch(IOException expected){failed=true;}
   if(!failed)throw new AssertionError("Invalid duration accepted");invalid++;
  }
  NativeCutscenePause closed=new NativeCutscenePause(0);closed.close();closed.close();boolean rejected=false;try{closed.advance(false);}catch(IllegalStateException expected){rejected=true;}
  if(!rejected)throw new AssertionError("Closed pause remained usable");
  result.putString("report",new JSONObject().put("status","pass").put("original_traces",cases.length()).put("invalid_durations",invalid).put("closed_state_rejected",true).toString());finish(-1,result);
 }catch(Throwable failure){result.putString("failure",failure.toString());finish(0,result);}}
}
