package org.slopport.fable.tests;
import java.util.*;
import org.json.*;
import org.slopport.fable.*;

/** Runs inside the isolated loaded-world probe and restores all mutations. */
final class LoadedThingChecks {
 private static void check(boolean yes,String message){if(!yes)throw new AssertionError(message);}
 static int run(NativeScene scene)throws Exception{
  JSONObject initial=WorldState.capture(scene,"own-lookup-probe");int checks=0;
  try{
   NativeWorldThing theresa=scene.findLoadedThing("NOVI_Theresa"),marker=scene.findLoadedThing("MK_OIF_THERESA"),target=scene.findLoadedThing("MK_OVI_ID_GIRL"),door=scene.findLoadedThing("NOVI_BlockingGate");
   check(theresa!=null&&theresa.kind.equals("creature")&&theresa.definition.equals("CREATURE_YOUNG_SISTER"),"Theresa lookup metadata");checks++;
   check(marker!=null&&target!=null&&marker.kind.equals("marker")&&target.uid.equals("18446741874686312499")&&target.definition.equals("MARKER_BASIC")&&Arrays.equals(target.markerRhs(),new float[]{0,0,.999994f,.173644f,.984785f,0}),"Scene marker UID/raw basis differs from source placement");checks++;
   check(door!=null&&door.kind.equals("door")&&door.uid.equals("18446741874686324985"),"Door proxy was ambiguous or missing");checks++;
   check(scene.findLoadedThing("own_missing_lookup")==null&&scene.findLoadedThing("")==null&&scene.findLoadedThing("novi_Theresa")==null&&scene.findLoadedThing("HERO")==null,"Missing/exact/HERO lookup");checks++;
   float[] p=theresa.position(),rhs=marker.markerRhs();p[0]+=100;rhs[0]+=100;
   check(!Arrays.equals(p,theresa.position())&&!Arrays.equals(rhs,marker.markerRhs()),"Metadata arrays were shared");checks++;
   String uid=theresa.uid;String[] population=scene.loadedCreatureUids(true);Set<String> unique=new HashSet<>(Arrays.asList(population));
   check(population.length>0&&unique.size()==population.length&&unique.contains(uid)&&!unique.contains(door.uid),"Creature population includes door or duplicates");checks++;
   scene.setActorHiddenByUid(uid,true);scene.setActorDrawableByUid(uid,false);
   check(scene.findLoadedThing("NOVI_Theresa").uid.equals(uid)&&Arrays.asList(scene.loadedCreatureUids(false)).contains(uid),"Visibility changed lookup/population");checks++;
   scene.setActorLimboByUid(uid,true);
   check(scene.findLoadedThing("NOVI_Theresa").uid.equals(uid)&&Arrays.asList(scene.loadedCreatureUids(true)).contains(uid)&&!Arrays.asList(scene.loadedCreatureUids(false)).contains(uid),"Limbo lookup/filter mismatch");checks++;
   scene.setActorLimboByUid(uid,false);
   scene.setWorldSections(new String[0]);
   check(scene.findLoadedThing("NOVI_Theresa")==null&&scene.findLoadedThing("MK_OIF_THERESA")==null&&scene.findLoadedThing("NOVI_BlockingGate")==null&&scene.loadedCreatureUids(true).length==0,"Inactive section still resolved");checks++;
   WorldState.restore(scene,initial,"own-lookup-probe");
   check(scene.findLoadedThing("NOVI_Theresa").uid.equals(uid),"Lookup stale after restore");checks++;
   int created=scene.spawnLoadedCreature("CREATURE_YOUNG_SISTER","MK_OIF_THERESA","own_lookup_runtime","NULL");String runtimeUid=scene.actorUid(created);
   NativeWorldThing runtime=scene.findLoadedThing("own_lookup_runtime");
   check(runtime!=null&&runtime.uid.equals(runtimeUid)&&Arrays.equals(runtime.position(),scene.actorPositionByUid(runtimeUid)),"Runtime lookup wrong identity/position");checks++;
   // Creation rejects duplicate actor scripts, but a marker with the same name
   // is a different entity. The unified resolver must reject this ambiguity.
   scene.spawnLoadedCreature("CREATURE_YOUNG_SISTER","MK_OIF_THERESA","MK_OIF_THERESA","NULL");
   boolean ambiguous=false;try{scene.findLoadedThing("MK_OIF_THERESA");}catch(IllegalStateException expected){ambiguous=expected.getMessage().contains("Ambiguous loaded thing name");}
   check(ambiguous,"Cross-kind ambiguity accepted");checks++;
   WorldState.restore(scene,initial,"own-lookup-probe");
   check(scene.findLoadedThing("own_lookup_runtime")==null&&scene.actorIndexByUid(runtime.uid)<0&&scene.findLoadedThing("MK_OIF_THERESA").uid.equals(marker.uid),"Removed UID retargeted after restore");checks++;
   for(String invalid:new String[]{null,"own\nname",new String(new char[257]).replace('\0','a')}){boolean rejected=false;try{scene.findLoadedThing(invalid);}catch(IllegalStateException expected){rejected=true;}check(rejected,"Invalid lookup name accepted");checks++;}
   return checks;
  }finally{WorldState.restore(scene,initial,"own-lookup-probe");}
 }
}
