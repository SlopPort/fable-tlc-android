package org.slopport.fable.tests;
import android.app.Instrumentation;
import android.os.*;
import java.io.*;
import java.security.MessageDigest;
import java.util.Arrays;
import org.json.*;
import org.slopport.fable.*;

/** Parser and file resolution only; never treats reading commands as scene execution. */
public final class CutsceneChecks extends Instrumentation {
 private static final String[] FIELDS={"Macro","SkipCond","SetupCond","Lights","LightScene","Sound","Answer0","Answer1"};
 @Override public void onCreate(Bundle args){super.onCreate(args);start();}
 private byte[] read(InputStream input)throws Exception{try(InputStream in=input;ByteArrayOutputStream out=new ByteArrayOutputStream()){byte[] b=new byte[4096];int n;while((n=in.read(b))!=-1)out.write(b,0,n);return out.toByteArray();}}
 private String sha(byte[] bytes)throws Exception{StringBuilder out=new StringBuilder();for(byte b:MessageDigest.getInstance("SHA-256").digest(bytes))out.append(String.format(java.util.Locale.ROOT,"%02x",b&255));return out.toString();}
 private int tag(String name)throws Exception{int crc=0;for(byte b:name.getBytes("US-ASCII")){crc^=b&255;for(int bit=0;bit<8;bit++)crc=(crc>>>1)^((crc&1)!=0?0xedb88320:0);}return crc;}
 private void number(ByteArrayOutputStream out,int value){for(int i=0;i<4;i++)out.write(value>>>(i*8));}
 private byte[] fixture(String first)throws Exception{
  ByteArrayOutputStream out=new ByteArrayOutputStream();out.write(new byte[]{1,0,1,0,0});
  for(int field=0;field<8;field++){
   String[] lines=field==0?new String[]{first,"OWN_ACTOR.Wait\t0.5"}:field==1?new String[]{"OwnSkip"}:field==2?new String[]{"OwnSetup"}:new String[]{};
   number(out,tag(FIELDS[field]));number(out,lines.length);for(String line:lines){out.write(line.getBytes("US-ASCII"));out.write(0);}
  }return out.toByteArray();
 }
 private byte[] changed(byte[] source,int at,int value){byte[] out=source.clone();out[at]=(byte)value;return out;}
 @Override public void onStart(){Bundle result=new Bundle();try{
  JSONObject expected=new JSONObject(new String(read(getContext().getAssets().open("cutscene-expected.json")),"UTF-8"));
  File base=new File(getTargetContext().getExternalFilesDir(null),"Fable/data/CompiledDefs");
  if(!sha(read(new FileInputStream(new File(base,"script.bin")))).equals(expected.getString("script_bin_sha256")))throw new AssertionError("Script file identity differs");
  int arrays=0,commands=0;
  try(ParcelFileDescriptor names=ParcelFileDescriptor.open(new File(base,"names.bin"),ParcelFileDescriptor.MODE_READ_ONLY);ParcelFileDescriptor scripts=ParcelFileDescriptor.open(new File(base,"script.bin"),ParcelFileDescriptor.MODE_READ_ONLY)){
   JSONArray records=expected.getJSONArray("records");
   for(int record=0;record<records.length();record++){
    JSONObject e=records.getJSONObject(record);String name=e.getString("name");
    NativeDefinitionRecord raw=NativeDefinitionBank.named(names.getFd(),scripts.getFd(),name,"CCutsceneDef");
    if(raw.globalIndex!=e.getInt("global_index")||!sha(raw.payload).equals(e.getString("payload_sha256")))throw new AssertionError("Cutscene payload differs: "+name);
    NativeCutscene scene=NativeCutscene.load(names.getFd(),scripts.getFd(),name);
    if(!scene.name.equals(name)||scene.commands.length!=8)throw new AssertionError("Cutscene shape differs");
    for(int field=0;field<8;field++){
     JSONObject a=e.getJSONArray("arrays").getJSONObject(field);String[] lines=scene.commands[field];
     ByteArrayOutputStream joined=new ByteArrayOutputStream();for(int i=0;i<lines.length;i++){if(i>0)joined.write(0);joined.write(lines[i].getBytes("US-ASCII"));}
     if(lines.length!=a.getInt("count")||!sha(joined.toByteArray()).equals(a.getString("sha256")))throw new AssertionError("Cutscene array differs: "+name+"/"+field);
     arrays++;commands+=lines.length;
    }
   }
  }
  byte[] own=fixture("OwnMain");String[][] parsed=NativeCutscene.parse(own);
  if(!parsed[0][0].equals("OwnMain")||!parsed[0][1].equals("OWN_ACTOR.Wait\t0.5")||!parsed[1][0].equals("OwnSkip")||!parsed[2][0].equals("OwnSetup"))throw new AssertionError("Own command text/order changed");
  byte[] overCount=own.clone();for(int i=9;i<13;i++)overCount[i]=(byte)255;
  byte[] countLimit=own.clone();countLimit[9]=1;countLimit[10]=16;countLimit[11]=countLimit[12]=0;
  String longLine=new String(new char[32769]).replace('\0','A');
  byte[][] invalid={null,new byte[0],Arrays.copyOf(own,4),changed(own,0,0),changed(own,5,own[5]^1),overCount,countLimit,changed(own,13,255),changed(own,13,1),Arrays.copyOf(own,16),Arrays.copyOf(own,own.length-1),Arrays.copyOf(own,own.length+1),new byte[65537],fixture(longLine)};
  int rejected=0;for(byte[] bad:invalid){boolean failed=false;try{NativeCutscene.parse(bad);}catch(IOException expectedFailure){failed=true;}if(!failed)throw new AssertionError("Malformed scene accepted: "+rejected);rejected++;}
  result.putString("report",new JSONObject().put("status","pass").put("records",4).put("arrays",arrays).put("commands",commands).put("invalid_cases",rejected).put("own_command_order",true).toString());finish(-1,result);
 }catch(Throwable failure){result.putString("failure",failure.toString());finish(0,result);}}
}
