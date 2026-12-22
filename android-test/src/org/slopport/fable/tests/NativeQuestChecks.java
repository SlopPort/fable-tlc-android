package org.slopport.fable.tests;
import org.slopport.fable.NativeQuestRules;
import java.io.*;
import java.security.MessageDigest;
import java.util.*;
import org.json.JSONObject;

final class NativeQuestChecks {
 private int checks;
 private void require(boolean ok,String name){if(!ok)throw new AssertionError(name);checks++;}
 JSONObject run(InputStream observations)throws Exception {
  ByteArrayOutputStream buffer=new ByteArrayOutputStream();
  try(InputStream source=observations){byte[] chunk=new byte[4096];int n;while((n=source.read(chunk))!=-1)buffer.write(chunk,0,n);}
  byte[] bytes=buffer.toByteArray();Set<String> seen=new HashSet<>();int matches=0;
  for(String line:new String(bytes,"UTF-8").split("\n")) {
   String[] fields=line.trim().split("\t");require(fields.length==5,"Windows rule observation shape");
   int flag=Integer.parseInt(fields[0]),reached=Integer.parseInt(fields[1]);
   require(seen.add(flag+":"+reached),"Unique original Windows input");
   int[] result=NativeQuestRules.fatherIntroBoundary(flag,reached!=0);
   require(result.length==3&&result[0]==Integer.parseInt(fields[2])&&result[1]==Integer.parseInt(fields[3])&&result[2]==Integer.parseInt(fields[4]),"Original Windows/ARM rule comparison "+flag+" "+reached);
   matches++;
  }
  require(matches==512,"All original Windows scenarios compared");
  for(int invalid:new int[]{-1,256}) {
   boolean rejected=false;try{NativeQuestRules.fatherIntroBoundary(invalid,true);}catch(IOException expected){rejected=true;}
   require(rejected,"Invalid flag rejected "+invalid);
  }
  // A short replay of the same boundary: stop before store, resume through store,
  // then enter again. This does not infer surrounding engine cancellation rules.
  int state=0;int[] before=NativeQuestRules.fatherIntroBoundary(state,false);state=before[1];
  require(before[0]==1&&state==0,"Boundary not reached leaves original byte unchanged");
  int[] committed=NativeQuestRules.fatherIntroBoundary(state,true);state=committed[1];
  require(committed[0]==1&&state==1,"Original store boundary reached");
  int[] repeated=NativeQuestRules.fatherIntroBoundary(state,true);
  require(repeated[0]==0&&repeated[1]==1,"Subsequent initial conversation skipped");
  StringBuilder digest=new StringBuilder();for(byte b:MessageDigest.getInstance("SHA-256").digest(bytes))digest.append(String.format(java.util.Locale.ROOT,"%02x",b&255));
  return new JSONObject().put("status","pass").put("checks",checks).put("windows_matches",matches).put("observations_sha256",digest.toString()).put("scope","Original Windows gate/store boundaries versus native ARM; no dialogue or full engine execution");
 }
}
