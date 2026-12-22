package org.slopport.fable.tests;
import android.app.Instrumentation;
import android.os.Bundle;
import java.io.*;
import org.json.*;
import org.slopport.fable.*;

public final class CutsceneFrameChecks extends Instrumentation {
 @Override public void onCreate(Bundle args){super.onCreate(args);start();}
 private String token(JSONObject value)throws Exception{return value.isNull("token")?null:value.getString("token");}
 @Override public void onStart(){Bundle result=new Bundle();try{
  ByteArrayOutputStream bytes=new ByteArrayOutputStream();try(InputStream in=getContext().getAssets().open("cutscene-frames-expected.json")){byte[] b=new byte[4096];int n;while((n=in.read(b))!=-1)bytes.write(b,0,n);}
  JSONObject expected=new JSONObject(new String(bytes.toByteArray(),"UTF-8"));JSONArray integers=expected.getJSONArray("integers"),frames=expected.getJSONArray("frames");
  for(int i=0;i<integers.length();i++){JSONObject c=integers.getJSONObject(i);if(NativeCutscene.integerToken(token(c))!=c.getInt("value"))throw new AssertionError("Original integer differs: "+i);try(NativeCutsceneFrames state=new NativeCutsceneFrames(token(c))){String value=token(c);int count=value==null||value.isEmpty()?1:Math.max(0,c.getInt("value"));if(state.remaining()!=count)throw new AssertionError("Initial command count differs: "+i);}}
  for(int i=0;i<frames.length();i++){
   JSONObject c=frames.getJSONObject(i);int sound=0,script=0,timecode=c.getInt("initial_timecode");
   try(NativeCutsceneFrames state=new NativeCutsceneFrames(token(c))){
    int count=state.remaining();while(!state.finished()){if(!state.advance())throw new AssertionError("Premature frame end");if(c.getBoolean("enabled"))script++;sound++;if(timecode!=-1)timecode++;if(state.remaining()!=count-sound)throw new AssertionError("Remaining frame count differs");if(sound>64)throw new AssertionError("Unbounded fixture");}
    if(state.advance()||state.advance()||state.remaining()!=0)throw new AssertionError("Finished state advanced");
   }
   if(sound!=c.getInt("sound_pumps")||script!=c.getInt("script_pumps")||timecode!=c.getInt("final_timecode"))throw new AssertionError("Original frame trace differs: "+i);
  }
  try(NativeCutsceneFrames large=new NativeCutsceneFrames("2147483647")){if(large.remaining()!=Integer.MAX_VALUE||!large.advance()||large.remaining()!=Integer.MAX_VALUE-1)throw new AssertionError("Large count did not remain resumable");}
  int invalid=0;for(String bad:new String[]{"Bad\nLine","\u0105",new String(new char[32769]).replace('\0','A')}){boolean integerFailed=false,frameFailed=false;try{NativeCutscene.integerToken(bad);}catch(IOException expectedFailure){integerFailed=true;}try(NativeCutsceneFrames ignored=new NativeCutsceneFrames(bad)){}catch(IOException expectedFailure){frameFailed=true;}if(!integerFailed||!frameFailed)throw new AssertionError("Invalid count accepted");invalid++;}
  NativeCutsceneFrames closed=new NativeCutsceneFrames("1");closed.close();closed.close();int refused=0;try{closed.advance();}catch(IllegalStateException expectedFailure){refused++;}try{closed.remaining();}catch(IllegalStateException expectedFailure){refused++;}try{closed.finished();}catch(IllegalStateException expectedFailure){refused++;}if(refused!=3)throw new AssertionError("Closed frames accepted operation");
  result.putString("report",new JSONObject().put("status","pass").put("integer_cases",integers.length()).put("count_initializations",integers.length()).put("frame_traces",frames.length()).put("invalid_cases",invalid).put("large_count_resumable",true).put("closed_checked",true).put("process_64_bit",android.os.Process.is64Bit()).toString());finish(-1,result);
 }catch(Throwable failure){result.putString("failure",failure.toString());finish(0,result);}}
}
