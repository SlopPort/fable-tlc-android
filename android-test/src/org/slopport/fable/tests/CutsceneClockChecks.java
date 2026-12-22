package org.slopport.fable.tests;
import android.app.Instrumentation;
import android.os.*;
import java.io.*;
import java.util.ArrayList;
import java.lang.reflect.Field;
import org.json.*;
import org.slopport.fable.*;

public final class CutsceneClockChecks extends Instrumentation {
 @Override public void onCreate(Bundle args){super.onCreate(args);start();}
 @Override public void onStart(){Bundle result=new Bundle();try{
  ByteArrayOutputStream bytes=new ByteArrayOutputStream();try(InputStream in=getContext().getAssets().open("cutscene-clock-expected.json")){byte[] b=new byte[4096];int n;while((n=in.read(b))!=-1)bytes.write(b,0,n);}
  JSONObject expected=new JSONObject(new String(bytes.toByteArray(),"UTF-8"));JSONArray modes=expected.getJSONArray("mode_words"),cases=expected.getJSONArray("cases");
  for(int i=0;i<modes.length();i++){JSONObject c=modes.getJSONObject(i);if(NativeCutscene.clockToken(c.isNull("token")?null:c.getString("token"))!=c.getBoolean("clock"))throw new AssertionError("Original clock word differs");}
  Field timecodeField=CutscenePump.class.getDeclaredField("timecode");timecodeField.setAccessible(true);
  for(int i=0;i<cases.length();i++){
   final JSONObject c=cases.getJSONObject(i);final JSONArray times=c.getJSONArray("time_bits");final ArrayList<String> events=new ArrayList<>();final int[] calls=new int[4];final CutscenePump[] current={null};
   float seconds=Float.intBitsToFloat((int)c.getLong("seconds_bits"));
   try(NativeCutsceneClockPause wait=new NativeCutsceneClockPause(seconds,Double.longBitsToDouble(times.getLong(0)))){if(wait.finished()||Double.doubleToRawLongBits(wait.deadline())!=c.getLong("deadline_bits"))throw new AssertionError("Original deadline differs: "+i);}
   CutscenePump.ClockHost host=new CutscenePump.ClockHost(){
    public double time(){if(calls[3]>=times.length())throw new AssertionError("Clock fixture exhausted");events.add("T"+calls[3]);try{return Double.longBitsToDouble(times.getLong(calls[3]++));}catch(JSONException error){throw new AssertionError(error);}}
    public void scriptFrame(){events.add("F");calls[0]++;}
    public void sound(int timecode){if(current[0].timecode()!=timecode)throw new AssertionError("Clock timecode updated before sound");events.add("S:"+timecode);calls[1]++;}
    public boolean skipped(){calls[2]++;try{int stop=c.getInt("skip_after");boolean skip=stop>=0&&calls[2]>stop;events.add(skip?"K1":"K0");return skip;}catch(JSONException error){throw new AssertionError(error);}}
    public boolean terminated(){try{int ending=c.getInt("end_after");return ending>=0&&calls[1]>=ending;}catch(JSONException error){throw new AssertionError(error);}}
   };
   try(CutscenePump pump=new CutscenePump(host)){current[0]=pump;pump.setScriptFrame(c.getBoolean("enabled")?"true":"false");timecodeField.setInt(pump,c.getInt("initial_timecode"));pump.beginClockPause(seconds);int steps=0;while(pump.pending()){pump.advance();if(++steps>16)throw new AssertionError("Unbounded clock fixture");}
    if(pump.advance()||pump.timecode()!=c.getInt("final_timecode")||calls[0]!=c.getInt("script_pumps")||calls[1]!=c.getInt("sound_pumps")||calls[2]!=c.getInt("skip_checks")||calls[3]!=c.getInt("time_reads"))throw new AssertionError("Original clock state differs: "+i);
    JSONArray trace=c.getJSONArray("events");if(events.size()!=trace.length())throw new AssertionError("Clock trace size differs");for(int j=0;j<events.size();j++)if(!events.get(j).equals(trace.getString(j)))throw new AssertionError("Clock callback order differs: "+i);
   }
  }
  int rejected=0;for(double[] values:new double[][]{{Float.NaN,0},{Float.POSITIVE_INFINITY,0},{1,Double.NaN},{1,Double.POSITIVE_INFINITY}}){boolean failed=false;try(NativeCutsceneClockPause ignored=new NativeCutsceneClockPause((float)values[0],values[1])){}catch(IOException expectedFailure){failed=true;}if(!failed)throw new AssertionError("Nonfinite clock input accepted");rejected++;}
  try(NativeCutsceneClockPause wait=new NativeCutsceneClockPause(1,0)){boolean failed=false;try{wait.ready(Double.NaN);}catch(IOException expectedFailure){failed=true;}if(!failed||wait.finished()||!wait.ready(0))throw new AssertionError("Bad reading changed native wait");wait.cancel();if(!wait.finished()||wait.ready(0))throw new AssertionError("Canceled clock wait resumed");rejected++;}
  NativeCutsceneClockPause closed=new NativeCutsceneClockPause(1,0);closed.close();closed.close();boolean refused=false;try{closed.ready(0);}catch(IllegalStateException expectedFailure){refused=true;}if(!refused)throw new AssertionError("Closed clock wait used");
  CutscenePump.Host basic=new CutscenePump.Host(){public void scriptFrame(){}public void sound(int timecode){}public boolean skipped(){return false;}};
  try(CutscenePump pump=new CutscenePump(basic)){pump.beginPauseToken53("","CLOCK");if(pump.pending())throw new AssertionError("Empty duration read clock");boolean failed=false;try{pump.beginClockPause(1);}catch(IllegalStateException expectedFailure){failed=true;}if(!failed||pump.pending())throw new AssertionError("Missing clock host changed state");}
  final int[] badReads={0};CutscenePump broken=new CutscenePump(new CutscenePump.ClockHost(){public double time(){return badReads[0]++==0?0:Double.NaN;}public boolean terminated(){return false;}public void scriptFrame(){}public void sound(int timecode){}public boolean skipped(){return false;}});broken.beginClockPause(1);boolean bad=false,terminal=false;try{broken.advance();}catch(IOException expectedFailure){bad=true;}try{broken.advance();}catch(IllegalStateException expectedFailure){terminal=true;}broken.close();if(!bad||!terminal)throw new AssertionError("Bad host reading remained resumable");
  // The single shipped clock-mode line, through the actual native reader/lexer.
  File base=new File(getTargetContext().getExternalFilesDir(null),"Fable/data/CompiledDefs");final int[] actual={0,0,0};
  try(ParcelFileDescriptor names=ParcelFileDescriptor.open(new File(base,"names.bin"),ParcelFileDescriptor.MODE_READ_ONLY);ParcelFileDescriptor scripts=ParcelFileDescriptor.open(new File(base,"script.bin"),ParcelFileDescriptor.MODE_READ_ONLY);NativeCutsceneLexer lexer=new NativeCutsceneLexer();CutscenePump pump=new CutscenePump(new CutscenePump.ClockHost(){public double time(){double[] time={100,100,101.5};return time[actual[2]++];}public boolean terminated(){return false;}public void scriptFrame(){actual[0]++;}public void sound(int timecode){actual[1]++;}public boolean skipped(){return false;}})){
   NativeCutscene scene=NativeCutscene.load(names.getFd(),scripts.getFd(),"CS_OAKVALEINTRO_HESDEADJIM");String[] line=lexer.parse(scene.commands[NativeCutscene.MACRO][17]);if(!NativeCutscene.firstVerbPrefix(line[1]).equals("GamePause")||!NativeCutscene.clockToken(line[3]))throw new AssertionError("Shipped clock route differs");pump.beginPauseToken53(line[2],line[3]);while(pump.pending())pump.advance();if(actual[0]!=1||actual[1]!=1||actual[2]!=3)throw new AssertionError("Shipped clock duration pipeline differs");
  }
  result.putString("report",new JSONObject().put("status","pass").put("clock_cases",cases.length()).put("mode_words",modes.length()).put("invalid_cases",rejected).put("bad_clock_terminal",true).put("closed_checked",true).put("shipped_pipeline",true).put("process_64_bit",android.os.Process.is64Bit()).toString());finish(-1,result);
 }catch(Throwable failure){result.putString("failure",failure.toString());finish(0,result);}}
}
