package org.slopport.fable.tests;
import java.util.*;
import org.json.*;
import org.slopport.fable.*;
final class LoadedExtrasWorldChecks {
 private static void check(boolean yes,String message){if(!yes)throw new AssertionError(message);}
 private static boolean command(LoadedCutsceneExtras extras,String text)throws Exception{try(NativeCutsceneLexer lexer=new NativeCutsceneLexer()){return extras.execute(0,0,"RemoveExtras",lexer.parse(text));}}
 private static boolean remove(LoadedCutsceneExtras extras,String text)throws Exception{try(NativeCutsceneLexer lexer=new NativeCutsceneLexer()){return extras.execute(0,3,"Remove",lexer.parse(text));}}
 static int run(NativeScene scene,NativeCutscene outro)throws Exception{
  JSONObject initial=WorldState.capture(scene,"own-live-extras-probe");LoadedCutsceneEntities entities=new LoadedCutsceneEntities(scene);int count=0;
  try(LoadedCutsceneExtras extras=new LoadedCutsceneExtras(scene,entities)){
   LinkedHashMap<String,float[]> original=new LinkedHashMap<>();
   for(String uid:scene.loadedCreatureUids(false)){String def=scene.actorDefinitionByUid(uid);if(scene.actorScriptByUid(uid).equals("NOVI_Theresa")||def.equals("CREATURE_DEMON_DOOR_FACE_01")||def.equals("CREATURE_NW_DEMON_DOOR_FACE_01"))continue;original.put(uid,scene.actorPlacementByUid(uid));}
   check(!original.isEmpty(),"Empty real extras cohort");LoadedCutsceneCommands commands=new LoadedCutsceneCommands(scene,extras.actorState());CutsceneScreenFade fade=new CutsceneScreenFade((argb,coverage)->{},false);
   int[] pumps={0,0};CutscenePump.Host host=new CutscenePump.Host(){public void scriptFrame(){entities.refresh();pumps[0]++;}public void sound(int tc){pumps[1]++;}public boolean skipped(){return false;}};
   try(CutsceneCommandStream stream=new CutsceneCommandStream(outro.commands[NativeCutscene.MACRO],host,(line,group,verb,fields)->fade.execute(line,group,verb,fields)||commands.execute(line,group,verb,fields)||extras.execute(line,group,verb,fields))){
    for(int i=0;i<120;i++)if(stream.advance()==CutsceneCommandStream.State.BLOCKED)break;
    check(stream.lineIndex()==6&&stream.groupIndex()==3,"Actual Macro5 not completed before UseCamera block");check(pumps[0]==9&&pumps[1]==9,"Actual prefix pump counts differ");
    long revision=scene.runtimeActorRevision();check(stream.advance()==CutsceneCommandStream.State.BLOCKED&&revision==scene.runtimeActorRevision(),"Blocked retry replayed extras mutation");
   }
   check(extras.selectedCount()==original.size(),"Wrong loaded cohort size");float[] target=scene.findLoadedThing("MK_OVI_ID_GIRL").position();String theresa=scene.findLoadedThing("NOVI_Theresa").uid;check(scene.actorDrawableByUid(theresa),"Registered Theresa hidden");
   for(String uid:original.keySet()){check(!scene.actorDrawableByUid(uid)&&!scene.actorLimboByUid(uid),"Wrong real drawable/limbo effect");check(Arrays.equals(target,scene.actorPositionByUid(uid)),"Real extras not relocated to scene marker");check(Float.floatToRawIntBits(scene.actorPlacementByUid(uid)[9])==Float.floatToRawIntBits(original.get(uid)[9]),"Extras scale changed");}
   String first=original.keySet().iterator().next();extras.actorState().registerActor(scene.actorScriptByUid(first));
   int late=scene.spawnLoadedCreature("CREATURE_YOUNG_SISTER","MK_OIF_THERESA","own_late_extra","NULL");String lateUid=scene.actorUid(late);float[] latePosition=scene.actorPositionByUid(lateUid);
   entities.refresh();check(command(extras,"RemoveExtras false,return"),"Own RETURN blocked");
   for(String uid:original.keySet()){check(scene.actorDrawableByUid(uid),"Cached cohort did not return visible");float[] p=original.get(uid);check(Arrays.equals(scene.actorPositionByUid(uid),Arrays.copyOf(p,3)),"RETURN did not restore original position");}check(scene.actorDrawableByUid(lateUid)&&Arrays.equals(latePosition,scene.actorPositionByUid(lateUid)),"Late actor entered cached cohort");
   check(command(extras,"RemoveExtras true,limbo"),"Own limbo hide blocked");for(String uid:original.keySet())check(scene.actorLimboByUid(uid)&&scene.actorDrawableByUid(uid),"Real limbo confused with drawable");
   check(command(extras,"RemoveExtras false,limbo"),"Own limbo show blocked");for(String uid:original.keySet())check(!scene.actorLimboByUid(uid),"Real limbo not cleared");
   String before=scene.creatureState().toJson().toString();long revision=scene.runtimeActorRevision();
   check(scene.loadedScriptNameAbsent("TRUE")&&scene.loadedScriptNameAbsent("own_missing_remove")&&!scene.loadedScriptNameAbsent("CAM_OIF_SHOT1")&&!scene.loadedScriptNameAbsent("NOVI_Theresa"),"Full source-name coverage differs");
   check(remove(extras,"Remove own_missing_remove")&&remove(extras,"Remove"),"Missing/empty Remove blocked");
   check(!remove(extras,"Remove CAM_OIF_SHOT1"),"Unrepresented camera mistaken for absent target");
   check(!remove(extras,"Remove NOVI_Theresa,true")&&!remove(extras,"Remove own_missing_remove,dead"),"Live/dead removal falsely accepted");
   try(LoadedCutsceneEntities.Lease owner=entities.creature(theresa)){
    extras.actorState().bind("TRUE",new CutsceneActors.Resource<LoadedCutsceneEntities.Ref>(){public boolean available(){return true;}public LoadedCutsceneEntities.Ref actor(){return owner.ref;}});
    check(!remove(extras,"Remove TRUE,MK_OVI_ID_GIRL"),"Live resource alias TRUE was ignored");
    extras.actorState().bind("TRUE",new CutsceneActors.Resource<LoadedCutsceneEntities.Ref>(){public boolean available(){return false;}public LoadedCutsceneEntities.Ref actor(){throw new AssertionError("Unavailable alias read");}});
    check(remove(extras,"Remove TRUE,MK_OVI_ID_GIRL"),"Unavailable alias did not fall back to missing world name");
   }
   check(!command(extras,"RemoveExtras true,HERO")&&!command(extras,"RemoveExtras true,null,MK_OVI_ID_GIRL,5"),"Unrepresented hero/area silently accepted");check(before.equals(scene.creatureState().toJson().toString())&&revision==scene.runtimeActorRevision(),"Blocked variant changed world");
   count=original.size();
  }finally{entities.refresh();check(entities.size()==0,"Invocation leaked wrapper leases");WorldState.restore(scene,initial,"own-live-extras-probe");}
  return count;
 }
}
