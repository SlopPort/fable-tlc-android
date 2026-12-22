package org.slopport.fable.tests;
import android.app.Instrumentation;
import android.os.*;
import java.io.*;
import org.json.*;
import org.slopport.fable.*;

public final class CutsceneVerbChecks extends Instrumentation {
 @Override public void onCreate(Bundle args){super.onCreate(args);start();}
 @Override public void onStart(){Bundle result=new Bundle();try{
  ByteArrayOutputStream bytes=new ByteArrayOutputStream();try(InputStream in=getContext().getAssets().open("cutscene-verbs-expected.json")){byte[] b=new byte[4096];int n;while((n=in.read(b))!=-1)bytes.write(b,0,n);}
  JSONObject expected=new JSONObject(new String(bytes.toByteArray(),"UTF-8"));JSONArray cases=expected.getJSONArray("cases");int own=0,original=0,rejected=0;
  File base=new File(getTargetContext().getExternalFilesDir(null),"Fable/data/CompiledDefs");
  try(ParcelFileDescriptor names=ParcelFileDescriptor.open(new File(base,"names.bin"),ParcelFileDescriptor.MODE_READ_ONLY);ParcelFileDescriptor scripts=ParcelFileDescriptor.open(new File(base,"script.bin"),ParcelFileDescriptor.MODE_READ_ONLY);NativeCutsceneLexer lexer=new NativeCutsceneLexer()){
   NativeCutscene scene=NativeCutscene.load(names.getFd(),scripts.getFd(),"CS_OAKVALE_INTRO_THERESA");
   for(int i=0;i<cases.length();i++){JSONObject c=cases.getJSONObject(i);String dispatch;
    if(c.has("own")){dispatch=c.getString("own");own++;}else{if(!scene.name.equals(c.getString("scene")))throw new AssertionError("Unexpected scene");dispatch=lexer.parse(scene.commands[c.getInt("field")][c.getInt("index")])[1];original++;}
    if(!NativeCutscene.firstVerbPrefix(dispatch).equals(c.getString("prefix")))throw new AssertionError("Original prefix result differs: "+i);
   }
  }
  for(String bad:new String[]{null,"Bad\nLine","Bad \u0105",new String(new char[32769]).replace('\0','A')}){boolean failed=false;try{NativeCutscene.firstVerbPrefix(bad);}catch(IOException expectedFailure){failed=true;}if(!failed)throw new AssertionError("Invalid dispatch accepted");rejected++;}
  result.putString("report",new JSONObject().put("status","pass").put("known_prefixes",expected.getJSONArray("blocks").length()).put("own_queries",own).put("original_queries",original).put("invalid_cases",rejected).put("process_64_bit",android.os.Process.is64Bit()).toString());finish(-1,result);
 }catch(Throwable failure){result.putString("failure",failure.toString());finish(0,result);}}
}
