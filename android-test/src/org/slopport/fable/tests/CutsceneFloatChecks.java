package org.slopport.fable.tests;
import android.app.Instrumentation;
import android.os.*;
import java.io.*;
import java.security.MessageDigest;
import java.util.HashMap;
import org.json.*;
import org.slopport.fable.*;

public final class CutsceneFloatChecks extends Instrumentation {
 @Override public void onCreate(Bundle args){super.onCreate(args);start();}
 private byte[] read(InputStream input)throws Exception{try(InputStream in=input;ByteArrayOutputStream out=new ByteArrayOutputStream()){byte[] b=new byte[4096];int n;while((n=in.read(b))!=-1)out.write(b,0,n);return out.toByteArray();}}
 private String hash(byte[] bytes)throws Exception{StringBuilder out=new StringBuilder();for(byte b:MessageDigest.getInstance("SHA-256").digest(bytes))out.append(String.format(java.util.Locale.ROOT,"%02x",b&255));return out.toString();}
 @Override public void onStart(){Bundle result=new Bundle();try{
  JSONObject expected=new JSONObject(new String(read(getContext().getAssets().open("cutscene-float-expected.json")),"UTF-8"));JSONArray cases=expected.getJSONArray("cases");int own=0,shipped=0;
  File base=new File(getTargetContext().getExternalFilesDir(null),"Fable/data/CompiledDefs");if(!hash(read(new FileInputStream(new File(base,"script.bin")))).equals(expected.getString("script_bin_sha256")))throw new AssertionError("Script identity differs");
  HashMap<String,NativeCutscene> cache=new HashMap<>();String[] fields={"Macro","SkipCond","SetupCond","Lights","LightScene","Sound","Answer0","Answer1"};
  try(ParcelFileDescriptor names=ParcelFileDescriptor.open(new File(base,"names.bin"),ParcelFileDescriptor.MODE_READ_ONLY);ParcelFileDescriptor scripts=ParcelFileDescriptor.open(new File(base,"script.bin"),ParcelFileDescriptor.MODE_READ_ONLY);NativeCutsceneLexer lexer=new NativeCutsceneLexer()){
   NativeCutscene nil=NativeCutscene.load(names.getFd(),scripts.getFd(),"NULLDEF_CCutsceneDef");if(nil.commands.length!=8)throw new AssertionError("Default scene shape differs");for(String[] array:nil.commands)if(array.length!=0)throw new AssertionError("Default scene has commands");
   for(int i=0;i<cases.length();i++){
    JSONObject c=cases.getJSONObject(i);int reference=(int)c.getJSONObject("results").getJSONObject("53").getLong("float32_bits");
    if(c.has("own")){String token=c.isNull("own")?null:c.getString("own");if(Float.floatToRawIntBits(NativeCutscene.floatToken53(token))!=reference)throw new AssertionError("Own original float differs: "+i);own++;}
    if(c.has("shipped")){
     JSONObject source=c.getJSONObject("shipped").getJSONArray("examples").getJSONObject(0);String name=source.getString("scene");NativeCutscene scene=cache.get(name);if(scene==null){scene=NativeCutscene.load(names.getFd(),scripts.getFd(),name);cache.put(name,scene);}
     int field=-1;for(int f=0;f<8;f++)if(fields[f].equals(source.getString("field")))field=f;if(field<0)throw new AssertionError("Unknown field");String token=lexer.parse(scene.commands[field][source.getInt("index")])[2];
     if(c.has("token_sha256")&&!hash(token.getBytes("US-ASCII")).equals(c.getString("token_sha256")))throw new AssertionError("Shipped token identity differs");
     if(c.has("own")&&!token.equals(c.getString("own")))throw new AssertionError("Shared token differs");
     if(!c.getBoolean("precision_invariant_float32")||Float.floatToRawIntBits(NativeCutscene.floatToken53(token))!=reference)throw new AssertionError("Shipped original float differs: "+i);shipped++;
    }
   }
  }
  int invalid=0;for(String bad:new String[]{"Bad\nLine","\u0105",new String(new char[32769]).replace('\0','A')}){boolean failed=false;try{NativeCutscene.floatToken53(bad);}catch(IOException expectedFailure){failed=true;}if(!failed)throw new AssertionError("Invalid float accepted");invalid++;}
  int pipelines=0;String[] lines={"GamePause","GamePause 0","GamePause 0.5","GamePause 0.1","GamePause -1","GamePause0.5","GamePause .5"};int[] counts={0,1,9,3,1,0,9};
  for(int i=0;i<lines.length;i++){
   final int[] calls={0,0};try(NativeCutsceneLexer lexer=new NativeCutsceneLexer();CutscenePump pump=new CutscenePump(new CutscenePump.Host(){public void scriptFrame(){calls[0]++;}public void sound(int timecode){calls[1]++;}public boolean skipped(){return false;}})){
    String[] parsed=lexer.parse(lines[i]);if(!NativeCutscene.firstVerbPrefix(parsed[1]).equals("GamePause"))throw new AssertionError("Own route prefix differs");pump.beginPauseToken53(parsed[2]);while(pump.pending())pump.advance();if(calls[0]!=counts[i]||calls[1]!=counts[i])throw new AssertionError("Duration pipeline differs: "+i);pipelines++;
   }
  }
  result.putString("report",new JSONObject().put("status","pass").put("reference_tokens",cases.length()).put("own_tokens",own).put("shipped_tokens",shipped).put("invalid_cases",invalid).put("duration_pipelines",pipelines).put("null_definition_loaded",true).put("process_64_bit",android.os.Process.is64Bit()).toString());finish(-1,result);
 }catch(Throwable failure){result.putString("failure",failure.toString());finish(0,result);}}
}
