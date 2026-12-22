package org.slopport.fable.tests;
import org.slopport.fable.NativeQuestRules;
import java.io.*;
import java.nio.*;
import java.security.MessageDigest;
import org.json.*;

final class NativeReplayChecks {
 private int checks;
 private void require(boolean ok,String name){if(!ok)throw new AssertionError(name);checks++;}
 private interface Action{void run()throws Exception;}
 private void reject(Action action,String name)throws Exception{boolean rejected=false;try{action.run();}catch(IOException expected){rejected=true;}require(rejected,name);}
 private String digest(int[] values)throws Exception {
  ByteBuffer bytes=ByteBuffer.allocate(values.length*4).order(ByteOrder.LITTLE_ENDIAN);for(int value:values)bytes.putInt(value);
  StringBuilder text=new StringBuilder();for(byte b:MessageDigest.getInstance("SHA-256").digest(bytes.array()))text.append(String.format(java.util.Locale.ROOT,"%02x",b&255));return text.toString();
 }
 JSONObject run(InputStream corpusStream)throws Exception {
  ByteArrayOutputStream buffer=new ByteArrayOutputStream();try(InputStream source=corpusStream){byte[] chunk=new byte[4096];int n;while((n=source.read(chunk))!=-1)buffer.write(chunk,0,n);}
  JSONObject corpus=new JSONObject(new String(buffer.toByteArray(),"UTF-8"));require(corpus.getInt("schema")==1,"Replay corpus schema");
  JSONArray scenarios=corpus.getJSONArray("scenarios"),traces=new JSONArray();require(scenarios.length()>0,"Replay scenarios exist");
  String[] fields={"step","before","reached_commit_boundary","needs_intro","after","needs_intro_after"};int steps=0,runs=0;
  for(int i=0;i<scenarios.length();i++) {
   JSONObject item=scenarios.getJSONObject(i),scenario=item.getJSONObject("scenario");String id=scenario.getString("id");
   require(scenario.getString("rule").equals("father_intro_boundary"),"Supported replay rule");
   int initial=scenario.getJSONObject("initial_state").getInt("intro_flag");JSONArray events=scenario.getJSONArray("events"),expected=item.getJSONArray("trace");
   int[] inputs=new int[events.length()];for(int e=0;e<inputs.length;e++)inputs[e]=events.getJSONObject(e).getBoolean("reached_commit_boundary")?1:0;
   require(expected.length()==inputs.length,"Replay expected step count");
   JSONArray rows=new JSONArray(),hashes=new JSONArray();int finalState=initial;
   int repetitions=item.getInt("windows_repetitions");require(repetitions>=1&&repetitions<=10,"Replay repetitions bounded");
   for(int repeat=0;repeat<repetitions;repeat++) {
    int[] actual=NativeQuestRules.replayFatherIntro(initial,inputs);require(actual.length==inputs.length*6,"Replay native trace shape");
    for(int step=0;step<inputs.length;step++) {
     JSONArray reference=expected.getJSONArray(step),row=new JSONArray();require(reference.length()==6,"Replay reference shape");
     for(int field=0;field<6;field++) {
      int value=actual[step*6+field];
      if(value!=reference.getInt(field))throw new AssertionError("Replay "+id+" step "+step+" field "+fields[field]+": expected "+reference.getInt(field)+", actual "+value);
      checks++;if(repeat==0)row.put(value);
     }
     if(repeat==0)rows.put(row);
    }
    String sha=digest(actual);require(sha.equals(item.getString("trace_sha256")),"Replay Windows/ARM digest "+id);
    hashes.put(sha);runs++;
    if(actual.length>0)finalState=actual[actual.length-2];
   }
   require(finalState==item.getJSONObject("final_state").getInt("intro_flag"),"Replay final state "+id);
   traces.put(new JSONObject().put("id",id).put("scenario_sha256",item.getString("scenario_sha256")).put("trace",rows).put("repeat_sha256",hashes).put("final_state",new JSONObject().put("intro_flag",finalState)));
   steps+=inputs.length;
  }
  reject(()->NativeQuestRules.replayFatherIntro(-1,new int[]{0}),"Negative replay initial flag");
  reject(()->NativeQuestRules.replayFatherIntro(256,new int[]{0}),"Oversized replay initial flag");
  reject(()->NativeQuestRules.replayFatherIntro(0,null),"Missing replay inputs");
  reject(()->NativeQuestRules.replayFatherIntro(0,new int[]{2}),"Unknown replay event");
  reject(()->NativeQuestRules.replayFatherIntro(0,new int[]{-1}),"Negative replay event");
  reject(()->NativeQuestRules.replayFatherIntro(0,new int[4097]),"Too many replay inputs");
  require(NativeQuestRules.replayFatherIntro(0,new int[4096]).length==4096*6,"4096-event limit accepted");
  return new JSONObject().put("status","pass").put("checks",checks).put("scenario_count",scenarios.length()).put("steps_per_replay",steps).put("runs",runs).put("traces",traces).put("scope","Boundary-event replay with native state carried between steps; not player input or dialogue replay");
 }
}
