package org.slopport.fable.tests;
import android.app.Instrumentation;
import android.os.Bundle;
import java.io.*;
import java.lang.reflect.*;
import java.nio.file.Files;
import java.util.Arrays;
import org.json.JSONObject;

/** Separate instrumentation invocations exercise the on-disk recovery protocol. */
public final class SaveRestartChecks extends Instrumentation {
 private String phase;
 @Override public void onCreate(Bundle args){super.onCreate(args);phase=args.getString("phase");start();}
 @Override public void onStart(){Bundle result=new Bundle();try{
  File dir=new File(getTargetContext().getCacheDir(),"save-process-recovery-check");
  Class<?> type=Class.forName("org.slopport.fable.SaveSlot");Constructor<?> constructor=type.getDeclaredConstructor(File.class,String.class);constructor.setAccessible(true);
  Object slot=constructor.newInstance(dir,"probe");Method save=type.getDeclaredMethod("save",JSONObject.class),load=type.getDeclaredMethod("load",String[].class);save.setAccessible(true);load.setAccessible(true);
  File primary=new File(dir,"probe.json"),backup=new File(dir,"probe.json.bak");
  if("seed".equals(phase)||"interrupted-seed".equals(phase)){
   if(dir.exists())throw new IOException("Prior process test directory exists");
   save.invoke(slot,new JSONObject().put("marker","first").put("uid","18446744073709551615"));
   save.invoke(slot,new JSONObject().put("marker","second"));
   if("interrupted-seed".equals(phase)){
    // Reproduce backup + valid uncommitted temp, with the primary absent.
    if(!primary.renameTo(new File(dir,"probe.json.tmp")))throw new IOException("Cannot prepare interrupted commit state");
   }else try(FileOutputStream out=new FileOutputStream(primary)){out.write("corrupt".getBytes("UTF-8"));}
  }else if("recover-save".equals(phase)||"recover-again".equals(phase)||"interrupted-recover".equals(phase)){
   JSONObject body=(JSONObject)load.invoke(slot,(Object)new String[1]);
   if(body==null||!"first".equals(body.getString("marker"))||!"18446744073709551615".equals(body.getString("uid")))throw new AssertionError("Recovered payload differs");
   if("recover-save".equals(phase)){
    byte[] before=Files.readAllBytes(backup.toPath());save.invoke(slot,new JSONObject().put("marker","third"));
    if(!Arrays.equals(before,Files.readAllBytes(backup.toPath())))throw new AssertionError("Valid backup replaced");
    try(FileOutputStream out=new FileOutputStream(primary)){out.write("corrupt again".getBytes("UTF-8"));}
   }else{
    for(File file:new File[]{primary,backup,new File(dir,"probe.json.tmp")})if(file.exists()&&!file.delete())throw new IOException("Fixture cleanup failed");
    if(!dir.delete())throw new IOException("Fixture directory cleanup failed");
   }
  }else throw new IllegalArgumentException("Unknown process-test phase");
  result.putString("report",new JSONObject().put("status","pass").put("phase",phase).put("pid",android.os.Process.myPid()).toString());finish(-1,result);
 }catch(Throwable error){result.putString("failure",error.toString());finish(0,result);}}
}
