package org.slopport.fable;
import java.io.IOException;
import org.json.*;
/** Own save format for runtime appearance instances, keyed by stable saved IDs. */
public final class NativeRuntimeActors {
 final String[] fields;
 final float[] models;
 final boolean[] hidden;
 private static final String[] KEYS={"uid","source_uid","definition","script","section"};
 private NativeRuntimeActors(String[] fields,float[] models,boolean[] hidden){this.fields=fields;this.models=models;this.hidden=hidden;}
 public JSONObject toJson()throws JSONException{
  JSONArray records=new JSONArray();
  for(int i=0;i<hidden.length;i++){
   JSONObject actor=new JSONObject();for(int k=0;k<5;k++)actor.put(KEYS[k],fields[1+i*5+k]);
   records.put(FloatModelState.put(actor,models,i*16).put("hidden",hidden[i]));
  }
  return new JSONObject().put("sequence",fields[0]).put("records",records);
 }
 static NativeRuntimeActors fromJson(JSONObject json)throws Exception{
  JSONArray records=json.getJSONArray("records");int count=records.length();if(count>4096)throw new IOException("Runtime actor count limit");
  String[] fields=new String[1+count*5];float[] models=new float[count*16];boolean[] hidden=new boolean[count];
  Object sequence=json.get("sequence");if(!(sequence instanceof String))throw new IOException("Runtime sequence must be text");fields[0]=(String)sequence;
  for(int i=0;i<count;i++){
   JSONObject actor=records.getJSONObject(i);
   for(int k=0;k<5;k++){Object value=actor.get(KEYS[k]);if(!(value instanceof String))throw new IOException("Runtime actor identity must be text");fields[1+i*5+k]=(String)value;}
   FloatModelState.read(actor,models,i*16,false);
   Object value=actor.get("hidden");if(!(value instanceof Boolean))throw new IOException("Runtime hidden flag must be Boolean");hidden[i]=(Boolean)value;
  }
  return new NativeRuntimeActors(fields,models,hidden);
 }
}
