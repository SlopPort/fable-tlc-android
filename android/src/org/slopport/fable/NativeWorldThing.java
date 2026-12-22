package org.slopport.fable;
import java.io.IOException;
import org.json.*;

/** Detached metadata, not a retained native index or a resource/controller handle. */
public final class NativeWorldThing {
 public final String uid,script,definition,section,kind;
 private final float[] position,markerRhs;
 private NativeWorldThing(JSONObject row)throws JSONException{
  uid=row.getString("uid");script=row.getString("script");definition=row.getString("definition");section=row.getString("section");kind=row.getString("kind");position=read(row.getJSONArray("position"));markerRhs=row.isNull("marker_rhs")?null:read(row.getJSONArray("marker_rhs"));
 }
 private static float[] read(JSONArray a)throws JSONException{float[] result=new float[a.length()];for(int i=0;i<result.length;i++)result[i]=(float)a.getDouble(i);return result;}
 static NativeWorldThing parse(String json)throws IOException{try{return new NativeWorldThing(new JSONObject(json));}catch(JSONException bad){throw new IOException("Invalid loaded thing metadata",bad);}}
 public float[] position(){return position.clone();}
 /** Original placement orientation for an oriented marker; absent for creatures/objects. */
 public float[] markerRhs(){return markerRhs==null?null:markerRhs.clone();}
}
