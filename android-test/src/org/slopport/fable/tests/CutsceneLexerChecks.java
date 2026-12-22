package org.slopport.fable.tests;
import android.app.Instrumentation;
import android.os.*;
import java.io.*;
import java.security.MessageDigest;
import org.json.*;
import org.slopport.fable.*;

public final class CutsceneLexerChecks extends Instrumentation {
 @Override public void onCreate(Bundle args){super.onCreate(args);start();}
 private String hash(String[] values)throws Exception{ByteArrayOutputStream out=new ByteArrayOutputStream();for(int i=0;i<values.length;i++){if(i>0)out.write(0);out.write(values[i].getBytes("US-ASCII"));}StringBuilder h=new StringBuilder();for(byte b:MessageDigest.getInstance("SHA-256").digest(out.toByteArray()))h.append(String.format(java.util.Locale.ROOT,"%02x",b&255));return h.toString();}
 @Override public void onStart(){Bundle result=new Bundle();try{
  ByteArrayOutputStream bytes=new ByteArrayOutputStream();try(InputStream in=getContext().getAssets().open("cutscene-lexer-expected.json")){byte[] b=new byte[4096];int n;while((n=in.read(b))!=-1)bytes.write(b,0,n);}
  JSONArray cases=new JSONObject(new String(bytes.toByteArray(),"UTF-8")).getJSONArray("cases");int own=0,original=0,rejected=0;
  File base=new File(getTargetContext().getExternalFilesDir(null),"Fable/data/CompiledDefs");
  try(ParcelFileDescriptor names=ParcelFileDescriptor.open(new File(base,"names.bin"),ParcelFileDescriptor.MODE_READ_ONLY);ParcelFileDescriptor scripts=ParcelFileDescriptor.open(new File(base,"script.bin"),ParcelFileDescriptor.MODE_READ_ONLY);NativeCutsceneLexer ownLexer=new NativeCutsceneLexer();NativeCutsceneLexer lexer=new NativeCutsceneLexer()){
   NativeCutscene scene=NativeCutscene.load(names.getFd(),scripts.getFd(),"CS_OAKVALE_INTRO_THERESA");
   for(int i=0;i<cases.length();i++){JSONObject c=cases.getJSONObject(i);String line;
    if(c.has("own")){line=c.getString("own");own++;}else{if(!c.getString("scene").equals(scene.name))throw new AssertionError("Unexpected scene");line=scene.commands[c.getInt("field")][c.getInt("index")];original++;}
    String[] parsed=(c.has("own")?ownLexer:lexer).parse(line);if(parsed.length!=14||!hash(parsed).equals(c.getString("sha256")))throw new AssertionError("Original lexical result differs: "+i);
    if(c.has("expected")){JSONArray expected=c.getJSONArray("expected");for(int j=0;j<14;j++)if(!parsed[j].equals(expected.getString(j)))throw new AssertionError("Own lexical field differs");}
   }
   String[] baseline=lexer.parse("State 0,1,2,3,4,5,6,7,8,9,SAVE_A,SAVE_B");
   String[] invalid={null,"Bad\nLine","Bad \u0105",new String(new char[32769]).replace('\0','A')};
   for(String bad:invalid){boolean failed=false;try{lexer.parse(bad);}catch(IOException expected){failed=true;}if(!failed)throw new AssertionError("Invalid line accepted");String[] after=lexer.parse("Next x");if(!baseline[12].equals(after[12])||!baseline[13].equals(after[13]))throw new AssertionError("Rejected line changed retained fields");rejected++;}
  }
  try(NativeCutsceneLexer bounded=new NativeCutsceneLexer()){
   String large="Append ,,,,,,,,,,"+new String(new char[32740]).replace('\0','A');bounded.parse(large);String[] before=bounded.parse(large);boolean failed=false;try{bounded.parse(large);}catch(IOException expected){failed=true;}if(!failed||!bounded.parse("Next x")[12].equals(before[12]))throw new AssertionError("Accumulated argument limit/atomicity differs");rejected++;
  }
  NativeCutsceneLexer closed=new NativeCutsceneLexer();closed.close();closed.close();boolean refused=false;try{closed.parse("Next x");}catch(IllegalStateException expected){refused=true;}if(!refused)throw new AssertionError("Closed lexer accepted input");
  result.putString("report",new JSONObject().put("status","pass").put("own_lines",own).put("original_lines",original).put("invalid_cases",rejected).put("retained_arguments",true).put("closed_checked",true).put("process_64_bit",android.os.Process.is64Bit()).toString());finish(-1,result);
 }catch(Throwable failure){result.putString("failure",failure.toString());finish(0,result);}}
}
