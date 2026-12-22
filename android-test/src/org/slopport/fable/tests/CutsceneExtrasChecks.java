package org.slopport.fable.tests;
import android.app.Instrumentation;
import android.os.*;
import java.io.*;
import java.util.*;
import org.json.*;
import org.slopport.fable.*;

public final class CutsceneExtrasChecks extends Instrumentation {
 private static final String[] DEFS={"CREATURE_YOUNG_SISTER","CREATURE_OWN","CREATURE_DEMON_DOOR_FACE_01","CREATURE_NW_DEMON_DOOR_FACE_01","creature_demon_door_face_01","CREATURE_OWN","CREATURE_OWN","CREATURE_NEW","CREATURE_OWN"};
 private static final String[] NAMES={"Theresa","OwnOther","Demon1","Demon2","LowerDef","","Dead","New","theresa"};
 private static class Actor {int id;String def,name;boolean alive=true,drawable=true,limbo;float[] pose;Actor(int i){id=i+1;def=DEFS[i];name=NAMES[i];alive=i!=6;pose=new float[]{i*3+1,i*3+2,i*3+3,i*.25f};}}
 private static String bits(float value){return Integer.toUnsignedString(Float.floatToRawIntBits(value));}
 private static void check(boolean yes,String message){if(!yes)throw new AssertionError(message);}
 private static class Host implements CutsceneExtras.Host<Actor,float[]> {
  final Actor[] actors=new Actor[9];final Actor target=new Actor(0);final ArrayList<String> events=new ArrayList<>();int command;
  Host(){for(int i=0;i<9;i++)actors[i]=new Actor(i);target.id=100;target.pose=new float[]{90,91,92,1.25f};}
  List<Actor> population(){ArrayList<Actor> out=new ArrayList<>();for(int i=0;i<9;i++)if(i!=7||command>0)out.add(actors[i]);return out;}
  public List<Actor> creaturesExcludingHero(){events.add("A");return population();}
  public List<Actor> creaturesInArea(Actor center,float radius){events.add("Q:"+bits(radius));return population();}
  public String definition(Actor actor){return actor.def;}public String name(Actor actor){return actor.name;}public boolean alive(Actor actor){return actor!=null&&actor.alive;}
  public float[] pose(Actor actor){return actor.pose.clone();}
  public void drawable(Actor actor,boolean value){actor.drawable=value;events.add("D:"+actor.id+":"+(value?1:0));}
  public void limbo(Actor actor,boolean value,boolean notify){actor.limbo=value;events.add("L:"+actor.id+":"+(value?1:0)+":"+(notify?1:0));}
  public void teleport(Actor actor,float[] pose){actor.pose=pose.clone();events.add("T:"+actor.id+":"+bits(pose[0])+":"+bits(pose[1])+":"+bits(pose[2])+":"+bits(pose[3]));}
  CutsceneActors<Actor> bindings(){return new CutsceneActors<>(new CutsceneActors.Host<Actor>(){public Actor hero(){events.add("R:HERO");return null;}public Actor world(String name){events.add("R:"+name);return name.equals("target")||name.equals("false")||name.equals("MK_OVI_ID_GIRL")?target:null;}});}
 }
 @Override public void onCreate(Bundle args){super.onCreate(args);start();}
 @Override public void onStart(){Bundle result=new Bundle();try{
  ByteArrayOutputStream bytes=new ByteArrayOutputStream();try(InputStream in=getContext().getAssets().open("cutscene-extras-expected.json")){byte[] b=new byte[4096];int n;while((n=in.read(b))!=-1)bytes.write(b,0,n);}
  JSONArray cases=new JSONObject(new String(bytes.toByteArray(),"UTF-8")).getJSONArray("cases");int actions=0;
  for(int s=0;s<cases.length();s++){
   JSONObject c=cases.getJSONObject(s);Host host=new Host();CutsceneActors<Actor> actors=host.bindings();actors.registerActor("Theresa");CutsceneExtras<Actor,float[]> extras=new CutsceneExtras<>(host,actors);
   try(NativeCutsceneLexer lexer=new NativeCutsceneLexer()){
    for(int a=0;a<6;a++){
     host.command=a;if(a>0)actors.registerActor("OwnOther");if(a==3)host.actors[1].alive=false;host.events.clear();
     String first=a==0?c.optString("first",""):a==1||a==3||a==5?"false":"true";
     if(c.isNull("first")&&a==0)first="";
     String second=a==0?c.getString("second"):a==1?"return":a==2?"target":a==3?"":"limbo";
     String line="RemoveExtras '"+first+"','"+second+"'"+(c.getBoolean("area")?",target,2.5":"");
     check(extras.execute(a,0,"RemoveExtras",lexer.parse(line)),"Extras handler refused command");
     JSONObject expected=c.getJSONArray("steps").getJSONObject(a);check(extras.selectedCount()==expected.getInt("selected"),"Original cohort size differs");JSONArray events=expected.getJSONArray("events");check(host.events.size()==events.length(),"Original callback count differs: "+s+"/"+a);
     for(int e=0;e<events.length();e++)check(host.events.get(e).equals(events.getString(e)),"Original callback order/payload differs: "+s+"/"+a+"/"+e);
     JSONArray states=expected.getJSONArray("actors");for(int i=0;i<9;i++){Actor actor=host.actors[i];JSONArray state=states.getJSONArray(i);check(actor.id==state.getInt(0)&&actor.alive==(state.getInt(1)!=0)&&actor.drawable==(state.getInt(2)!=0)&&actor.limbo==(state.getInt(3)!=0),"Original actor flags differ");for(int k=0;k<4;k++)check(Float.floatToRawIntBits(actor.pose[k])==(int)state.getLong(4+k),"Original pose payload differs");}actions++;
    }
   }
  }
  Host failedHost=new Host(){@Override public void drawable(Actor actor,boolean value){throw new IllegalStateException("Own host failure");}};CutsceneExtras<Actor,float[]> failed=new CutsceneExtras<>(failedHost,failedHost.bindings());
  try(NativeCutsceneLexer lexer=new NativeCutsceneLexer()){
   String[] fields=lexer.parse("RemoveExtras TRUE");boolean first=false,second=false;try{failed.execute(0,0,"RemoveExtras",fields);}catch(IllegalStateException expected){first=true;}try{failed.execute(0,0,"RemoveExtras",fields);}catch(IllegalStateException expected){second=true;}check(first&&second,"Failed extras state remained available");
  }
  File base=new File(getTargetContext().getExternalFilesDir(null),"Fable/data/CompiledDefs");
  try(ParcelFileDescriptor names=ParcelFileDescriptor.open(new File(base,"names.bin"),ParcelFileDescriptor.MODE_READ_ONLY);ParcelFileDescriptor scripts=ParcelFileDescriptor.open(new File(base,"script.bin"),ParcelFileDescriptor.MODE_READ_ONLY);NativeCutsceneLexer lexer=new NativeCutsceneLexer()){
   NativeCutscene scene=NativeCutscene.load(names.getFd(),scripts.getFd(),"CS_OAKVALE_INTRO_THERESA");Host host=new Host();host.actors[0].name="NOVI_Theresa";CutsceneActors<Actor> actors=host.bindings();actors.registerActor(lexer.parse(scene.commands[NativeCutscene.MACRO][0])[2]);CutsceneExtras<Actor,float[]> extras=new CutsceneExtras<>(host,actors);
   CutscenePump.Host pump=new CutscenePump.Host(){public void scriptFrame(){throw new AssertionError("Unexpected pump");}public void sound(int tc){throw new AssertionError("Unexpected sound");}public boolean skipped(){return false;}};
   try(CutsceneCommandStream stream=new CutsceneCommandStream(new String[]{scene.commands[NativeCutscene.MACRO][5]},pump,extras)){
    check(stream.advance()==CutsceneCommandStream.State.READY,"Extras group blocked");stream.advance();stream.advance();check(stream.advance()==CutsceneCommandStream.State.BLOCKED&&stream.groupIndex()==3&&stream.lineIndex()==0,"Later Remove group silently accepted");
    int calls=host.events.size();check(stream.advance()==CutsceneCommandStream.State.BLOCKED&&host.events.size()==calls,"Blocked later group replayed extras effects");
    check(extras.selectedCount()==4&&host.actors[0].drawable&&!host.actors[1].drawable&&Arrays.equals(host.actors[1].pose,host.target.pose),"Shipped extras arguments differ on authored host");
   }
  }
  result.putString("report",new JSONObject().put("status","pass").put("sequences",cases.length()).put("command_observations",actions).put("host_failure_terminal",true).put("shipped_fixture_pipeline",true).put("later_remove_blocked",true).put("process_64_bit",android.os.Process.is64Bit()).toString());finish(-1,result);
 }catch(Throwable failure){result.putString("failure",failure.toString());finish(0,result);}}
}
