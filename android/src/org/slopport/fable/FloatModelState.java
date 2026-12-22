package org.slopport.fable;
import java.io.IOException;
import org.json.*;

/** Preserve every finite binary32 bit pattern despite JSON negative-zero parsing. */
final class FloatModelState {
 static JSONObject put(JSONObject row,float[] models,int offset)throws JSONException{
  JSONArray values=new JSONArray(),bits=new JSONArray();for(int k=0;k<16;k++){float v=models[offset+k];values.put((double)v);bits.put(Float.floatToRawIntBits(v));}
  return row.put("model",values).put("model_bits",bits);
 }
 static void read(JSONObject row,float[] models,int offset,boolean requireBits)throws Exception{
  JSONArray values=row.getJSONArray("model");if(values.length()!=16)throw new IOException("Creature transform shape");
  JSONArray bits=row.has("model_bits")?row.getJSONArray("model_bits"):null;
  if((requireBits&&bits==null)||(bits!=null&&bits.length()!=16))throw new IOException("Creature transform bit shape");
  for(int k=0;k<16;k++){
   Object value=values.get(k);if(!(value instanceof Number))throw new IOException("Creature transform must be numeric");
   float numeric=((Number)value).floatValue();if(!Float.isFinite(numeric))throw new IOException("Creature transform must be finite");
   float decoded=numeric;
   if(bits!=null){Object bit=bits.get(k);if(!(bit instanceof Number))throw new IOException("Creature transform bits must be integers");
    Number n=(Number)bit;long raw=n.longValue();if(!Double.isFinite(n.doubleValue())||raw<Integer.MIN_VALUE||raw>Integer.MAX_VALUE||n.doubleValue()!=(double)raw)throw new IOException("Creature transform bit range");
    decoded=Float.intBitsToFloat((int)raw);if(!Float.isFinite(decoded)||(Float.floatToRawIntBits(numeric)!=Float.floatToRawIntBits(decoded)&&!(numeric==0&&decoded==0)))throw new IOException("Conflicting creature transform values/bits");
   }
   models[offset+k]=decoded;
  }
 }
 private FloatModelState(){}
}
