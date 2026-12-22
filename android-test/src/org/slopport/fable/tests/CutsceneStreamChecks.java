package org.slopport.fable.tests;
import android.app.Instrumentation;
import android.os.*;
import java.io.*;
import java.util.*;
import org.json.*;
import org.slopport.fable.*;

public final class CutsceneStreamChecks extends Instrumentation {
 private static final class Host implements CutscenePump.ClockHost {
  final ArrayList<String> events=new ArrayList<>();double now;
  public void scriptFrame(){events.add("F");}
  public void sound(int tc){events.add("S:"+tc);}
  public boolean skipped(){events.add("K");return false;}
  public double time(){events.add("T");return now;}
  public boolean terminated(){events.add("C");return false;}
 }
 private static void check(boolean yes,String message){if(!yes)throw new AssertionError(message);}
 private static void drain(CutsceneCommandStream s)throws Exception{for(int i=0;i<200;i++){CutsceneCommandStream.State state=s.advance();check(state!=CutsceneCommandStream.State.BLOCKED,"Unexpected block");if(state==CutsceneCommandStream.State.DONE)return;}throw new AssertionError("Unbounded stream");}
 @Override public void onCreate(Bundle args){super.onCreate(args);start();}
 @Override public void onStart(){Bundle result=new Bundle();try{
  Host host=new Host();String[] input={"StartTimeCode","ScriptFrame FALSE","DoScriptFrame 2","ScriptFrame TRUE","GamePause 0","DoScriptFrame 0"};
  try(CutsceneCommandStream s=new CutsceneCommandStream(input,host,null)){
   input[0]="DoScriptFrame 99";drain(s);
   check(host.events.equals(Arrays.asList("S:0","S:1","F","S:2")),"Sequential pump order differs");
   check(s.lineIndex()==6&&s.timecode()==3&&s.scriptFramesEnabled(),"Final stream state differs");check(s.advance()==CutsceneCommandStream.State.DONE,"Done not stable");
  }
  host=new Host();try(CutsceneCommandStream s=new CutsceneCommandStream(new String[]{"DoScriptFrame 2","GamePause","StartTimeCode"},host,null)){drain(s);check(host.events.equals(Arrays.asList("F","S:-1","F","S:-1"))&&s.timecode()==0,"Default timecode or missing duration differs");}
  final ArrayList<String> calls=new ArrayList<>();final boolean[] allow={false};
  host=new Host();try(CutsceneCommandStream s=new CutsceneCommandStream(new String[]{"RemoveExtras TRUE,own","StartTimeCode"},host,(line,group,verb,fields)->{
   calls.add(line+":"+group+":"+verb+":"+fields[2]);fields[2]="modified";return group==0||allow[0];
  })){
   check(s.advance()==CutsceneCommandStream.State.READY,"First handler blocked");s.advance();s.advance();
   check(s.advance()==CutsceneCommandStream.State.BLOCKED&&s.lineIndex()==0&&s.groupIndex()==3,"Later group did not block");
   check(s.timecode()==-1,"Later command ran across block");allow[0]=true;drain(s);
   check(calls.equals(Arrays.asList("0:0:RemoveExtras:TRUE","0:3:Remove:TRUE","0:3:Remove:TRUE")),"Earlier group replayed or token array mutated");
  }
  host=new Host();try(CutsceneCommandStream s=new CutsceneCommandStream(new String[]{"OwnUnknown"},host,null)){check(s.advance()==CutsceneCommandStream.State.BLOCKED&&s.advance()==CutsceneCommandStream.State.BLOCKED&&s.lineIndex()==0,"Unknown line skipped");}
  final Host clock=new Host();try(CutsceneCommandStream s=new CutsceneCommandStream(new String[]{"GamePause 1.5,clock","StartTimeCode"},clock,null)){
   check(s.advance()==CutsceneCommandStream.State.READY,"Unexpected group 0");s.advance();s.advance();check(s.advance()==CutsceneCommandStream.State.WAITING,"Clock not started");
   check(s.advance()==CutsceneCommandStream.State.WAITING&&s.lineIndex()==1,"Clock did not retain wait");clock.now=1.5;check(s.advance()==CutsceneCommandStream.State.READY,"Clock endpoint differs");drain(s);
   check(clock.events.equals(Arrays.asList("T","T","K","F","S:-1","C","T"))&&s.timecode()==0,"Clock callback order differs");
  }
  final CutsceneCommandStream[] failed={null};failed[0]=new CutsceneCommandStream(new String[]{"OwnUnknown"},new Host(),(line,group,verb,fields)->{failed[0].close();return true;});
  boolean caught=false;try{failed[0].advance();}catch(IllegalStateException expected){caught=true;}check(caught,"Reentrant close accepted");caught=false;try{failed[0].advance();}catch(IllegalStateException expected){caught=true;}check(caught,"Failed callback left resumable stream");failed[0].close();
  try(CutsceneCommandStream s=new CutsceneCommandStream(new String[]{},new Host(),null)){check(s.advance()==CutsceneCommandStream.State.DONE,"Empty stream not done");}
  File base=new File(getTargetContext().getExternalFilesDir(null),"Fable/data/CompiledDefs");
  try(ParcelFileDescriptor names=ParcelFileDescriptor.open(new File(base,"names.bin"),ParcelFileDescriptor.MODE_READ_ONLY);ParcelFileDescriptor scripts=ParcelFileDescriptor.open(new File(base,"script.bin"),ParcelFileDescriptor.MODE_READ_ONLY)){
   NativeCutscene scene=NativeCutscene.load(names.getFd(),scripts.getFd(),"CS_OAKVALE_INTRO_THERESA");Host real=new Host();
   try(CutsceneCommandStream s=new CutsceneCommandStream(scene.commands[NativeCutscene.MACRO],real,null)){check(s.advance()==CutsceneCommandStream.State.BLOCKED&&s.lineIndex()==0&&s.groupIndex()==0&&real.events.isEmpty(),"Actual scene silently bypassed RegisterActor");}
  }
  ByteArrayOutputStream bytes=new ByteArrayOutputStream();try(InputStream in=getContext().getAssets().open("cutscene-pump-expected.json")){byte[] b=new byte[4096];int n;while((n=in.read(b))!=-1)bytes.write(b,0,n);}
  JSONArray scenarios=new JSONObject(new String(bytes.toByteArray(),"UTF-8")).getJSONArray("scenarios");int actions=0;
  for(int n=0;n<scenarios.length();n++){
   JSONArray reference=scenarios.getJSONObject(n).getJSONArray("actions");String[] commands=new String[reference.length()];
   for(int a=0;a<commands.length;a++){
    JSONObject c=reference.getJSONObject(a);String kind=c.getString("kind");String token=c.isNull("token")?"":"'"+c.optString("token","")+"'";
    commands[a]=kind.equals("start")?"StartTimeCode":kind.equals("script")?"ScriptFrame "+token:kind.equals("frames")?"DoScriptFrame "+token:"GamePause "+c.getDouble("seconds");
   }
   final ArrayList<String> events=new ArrayList<>();final int[] callsByKind=new int[3];final int[] skipAfter={-1};
   CutscenePump.Host referenceHost=new CutscenePump.Host(){public void scriptFrame(){events.add("F");callsByKind[0]++;}public void sound(int tc){events.add("S:"+tc);callsByKind[1]++;}public boolean skipped(){callsByKind[2]++;return skipAfter[0]>=0&&callsByKind[2]>skipAfter[0];}};
   try(CutsceneCommandStream s=new CutsceneCommandStream(commands,referenceHost,null)){
    for(int a=0;a<commands.length;a++){
     JSONObject c=reference.getJSONObject(a);events.clear();Arrays.fill(callsByKind,0);skipAfter[0]=c.optInt("skip_after",-1);int advances=0;CutsceneCommandStream.State state;
     do{state=s.advance();check(state!=CutsceneCommandStream.State.BLOCKED,"Reference command blocked");check(++advances<200,"Reference stream unbounded");}while(s.lineIndex()<=a||state==CutsceneCommandStream.State.WAITING);
     check(s.timecode()==c.getInt("timecode")&&s.scriptFramesEnabled()==c.getBoolean("enabled"),"Original state differs after stream command");
     check(callsByKind[0]==c.getInt("script_pumps")&&callsByKind[1]==c.getInt("sound_pumps")&&callsByKind[2]==c.getInt("skip_checks"),"Original callback counts differ");
     JSONArray expected=c.getJSONArray("events");check(events.size()==expected.length(),"Original event length differs");for(int e=0;e<events.size();e++)check(events.get(e).equals(expected.getString(e)),"Original event order differs");actions++;
    }
   }
  }
  result.putString("report",new JSONObject().put("status","pass").put("scenarios",8).put("reference_sequences",scenarios.length()).put("reference_actions",actions).put("shipped_block_verified",true).put("process_64_bit",android.os.Process.is64Bit()).toString());finish(-1,result);
 }catch(Throwable failure){result.putString("failure",failure.toString());finish(0,result);}}
}
