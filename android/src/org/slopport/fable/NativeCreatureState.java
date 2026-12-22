package org.slopport.fable;
import java.io.IOException;
import org.json.*;

/** Detached loaded-creature snapshot keyed by stable UID; own world-save format. */
public final class NativeCreatureState {
 final String[] uids;final float[] models,physics;final boolean[] drawable,limbo,hidden,physicsKnown;
 private NativeCreatureState(String[] uids,float[] models,boolean[] drawable,boolean[] limbo,boolean[] hidden,float[] physics,boolean[] physicsKnown){this.uids=uids;this.models=models;this.drawable=drawable;this.limbo=limbo;this.hidden=hidden;this.physics=physics;this.physicsKnown=physicsKnown;}
 public JSONArray toJson()throws JSONException{
  JSONArray rows=new JSONArray();for(int i=0;i<uids.length;i++){
   JSONObject row=FloatModelState.put(new JSONObject().put("uid",uids[i]),models,i*16).put("drawable",drawable[i]).put("limbo",limbo[i]).put("hidden",hidden[i]);
   Object bits=JSONObject.NULL;if(physicsKnown[i]){JSONArray values=new JSONArray();for(int k=0;k<7;k++)values.put(Float.floatToRawIntBits(physics[i*7+k]));bits=values;}rows.put(row.put("physics_bits",bits));
  }return rows;
 }
 static NativeCreatureState fromJson(JSONArray rows,boolean requirePhysics)throws Exception{
  int count=rows.length();if(count>4096)throw new IOException("Creature state count limit");
  String[] uids=new String[count];float[] models=new float[count*16],physics=new float[count*7];boolean[] drawable=new boolean[count],limbo=new boolean[count],hidden=new boolean[count],physicsKnown=new boolean[count];
  for(int i=0;i<count;i++){
   JSONObject row=rows.getJSONObject(i);Object uid=row.get("uid");if(!(uid instanceof String))throw new IOException("Creature UID must be text");uids[i]=(String)uid;
   FloatModelState.read(row,models,i*16,true);
   if(requirePhysics){Object value=row.get("physics_bits");if(value!=JSONObject.NULL){
    if(!(value instanceof JSONArray)||((JSONArray)value).length()!=7)throw new IOException("Creature physics bit shape");JSONArray bits=(JSONArray)value;
    for(int k=0;k<7;k++){Object bit=bits.get(k);if(!(bit instanceof Number))throw new IOException("Creature physics bits must be integers");Number number=(Number)bit;long raw=number.longValue();if(!Double.isFinite(number.doubleValue())||raw<Integer.MIN_VALUE||raw>Integer.MAX_VALUE||number.doubleValue()!=(double)raw)throw new IOException("Creature physics bit range");float f=Float.intBitsToFloat((int)raw);if(!Float.isFinite(f))throw new IOException("Nonfinite creature physics");physics[i*7+k]=f;}physicsKnown[i]=true;
   }}
   String[] names={"drawable","limbo","hidden"};boolean[][] flags={drawable,limbo,hidden};for(int k=0;k<3;k++){Object v=row.get(names[k]);if(!(v instanceof Boolean))throw new IOException("Creature flag must be Boolean");flags[k][i]=(Boolean)v;}
  }return new NativeCreatureState(uids,models,drawable,limbo,hidden,physics,physicsKnown);
 }
}
