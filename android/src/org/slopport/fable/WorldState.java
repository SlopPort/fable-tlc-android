package org.slopport.fable;
import java.io.IOException;
import org.json.*;
/** Versioned world state keyed by stable TNG UID. */
public final class WorldState {
 public static JSONObject capture(NativeScene scene,String level)throws JSONException{synchronized(scene){
  JSONObject result=new JSONObject().put("version",8).put("level",level)
   .put("broken_barrels",new JSONArray(scene.brokenBarrels()))
   .put("open_doors",new JSONArray(scene.openDoors())).put("hour",scene.worldHour())
   .put("runtime_actors",scene.runtimeActors().toJson()).put("creature_state",scene.creatureState().toJson());
  String theme=scene.worldLightingTheme();if(theme!=null)result.put("lighting_theme",theme);
  String[] sections=scene.worldSections();
  if(sections!=null)result.put("world_sections",new JSONArray(sections));
  return result;
 }}
 private static String[] readUids(JSONArray values)throws Exception{
  if(values.length()>4096)throw new IOException("World state count limit");
  String[] result=new String[values.length()];
  for(int i=0;i<result.length;i++){
   Object value=values.get(i);
   if(!(value instanceof String))throw new IOException("World UID must be a string");
   result[i]=(String)value;
  }
  return result;
 }
 public static void restore(NativeScene scene,JSONObject world,String level)throws Exception{
  int version=world.getInt("version");
  if(version<1||version>8||!(level.equals(world.getString("level"))||level.startsWith(world.getString("level")+";")))throw new IOException("World save version/map mismatch");
  float hour=Float.NaN;String theme=null;
  if(version>=5){
   Object value=world.get("hour");
   if(!(value instanceof Number))throw new IOException("World hour must be numeric");
   hour=((Number)value).floatValue();if(!Float.isFinite(hour))throw new IOException("World hour must be finite");
   if(world.has("lighting_theme")){
    Object name=world.get("lighting_theme");if(!(name instanceof String))throw new IOException("Lighting theme must be a string");
    theme=(String)name;
   }
  }
  String[] barrels=readUids(world.getJSONArray("broken_barrels"));
  if(version==1){scene.restoreBrokenBarrels(barrels);return;}
  String[] sections=null;
  if(version>=4&&world.has("world_sections"))sections=readUids(world.getJSONArray("world_sections"));
  else if(version==3&&world.has("creature_sections"))sections=readUids(world.getJSONArray("creature_sections"));
  NativeRuntimeActors actors=version>=6?NativeRuntimeActors.fromJson(world.getJSONObject("runtime_actors")):null;
  scene.restoreWorld(barrels,readUids(world.getJSONArray("open_doors")),sections,hour,theme,actors,version>=7?NativeCreatureState.fromJson(world.getJSONArray("creature_state"),version>=8):null);
 }
 private WorldState(){}
}
