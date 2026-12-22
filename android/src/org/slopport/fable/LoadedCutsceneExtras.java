package org.slopport.fable;
import java.io.*;
import java.util.*;

/** RemoveExtras adapter for loaded NPCs and oriented marker/NPC targets.
 * Area/hero/unsupported physics are blocked before mutating this representation.
 * Original controller/nav propagation is not supplied by these placement APIs. */
public final class LoadedCutsceneExtras implements CutsceneCommandStream.Handler,AutoCloseable {
 private final NativeScene scene;private final LoadedCutsceneEntities entities;
 private final CutsceneActors<LoadedCutsceneEntities.Ref> actors;
 private final CutsceneExtras<LoadedCutsceneEntities.Ref,float[]> extras;
 private final CutsceneRemove<LoadedCutsceneEntities.Ref> remove;
 private final Map<String,LoadedCutsceneEntities.Lease> retained=new HashMap<>();
 private ArrayList<LoadedCutsceneEntities.Lease> temporary;private boolean closed,unsupported;
 public LoadedCutsceneExtras(NativeScene scene,LoadedCutsceneEntities entities){this.scene=scene;this.entities=entities;
  actors=new CutsceneActors<>(new CutsceneActors.Host<LoadedCutsceneEntities.Ref>(){
   public LoadedCutsceneEntities.Ref hero(){unsupported=true;return null;}
   public LoadedCutsceneEntities.Ref world(String name){try{return hold(entities.world(name));}catch(UnsupportedOperationException blocked){unsupported=true;return null;}catch(IOException e){throw new UncheckedIOException(e);}}
  });
  extras=new CutsceneExtras<>(new CutsceneExtras.Host<LoadedCutsceneEntities.Ref,float[]>(){
   public List<LoadedCutsceneEntities.Ref> creaturesExcludingHero(){ArrayList<LoadedCutsceneEntities.Ref> result=new ArrayList<>();for(String uid:scene.loadedCreatureUids(false))result.add(hold(entities.creature(uid)));return result;}
   public List<LoadedCutsceneEntities.Ref> creaturesInArea(LoadedCutsceneEntities.Ref center,float radius){throw new UnsupportedOperationException("Original area query not connected");}
   public String definition(LoadedCutsceneEntities.Ref actor){return actor.definition();}public String name(LoadedCutsceneEntities.Ref actor){return actor.name();}
   public boolean alive(LoadedCutsceneEntities.Ref actor){return actor!=null&&actor.exists();}
   public float[] pose(LoadedCutsceneEntities.Ref actor){return actor.cachedPose();}
   public void drawable(LoadedCutsceneEntities.Ref actor,boolean value){scene.setActorDrawableByUid(actor.uid,value);}
   public void limbo(LoadedCutsceneEntities.Ref actor,boolean value,boolean notify){scene.setActorLimboByUid(actor.uid,value);}
   public void teleport(LoadedCutsceneEntities.Ref actor,float[] pose){scene.relocateActorByUid(actor.uid,pose[0],pose[1],pose[2],pose[3]);}
   public boolean canApply(List<LoadedCutsceneEntities.Ref> population,LoadedCutsceneEntities.Ref target,boolean first){
    if(unsupported)return false;
    for(LoadedCutsceneEntities.Ref actor:population)if(actor.exists()&&(!first||!excluded(actor.uid))&&!actor.hasPhysics())return false;
    return target==null||!target.exists()||target.hasPhysics();
   }
  },actors);
  remove=new CutsceneRemove<>(new CutsceneRemove.Host<LoadedCutsceneEntities.Ref>(){
   public boolean alive(LoadedCutsceneEntities.Ref actor){return actor!=null&&actor.exists();}
   public boolean remove(LoadedCutsceneEntities.Ref actor,boolean option,boolean forced){return false;}
   public boolean removeDead(String name){return false;}
  },actors);
 }
 /** Register/bind state shared with LoadedCutsceneCommands. World resolution is
  * valid during this adapter's command scope; resource owners retain their leases. */
 public CutsceneActors<LoadedCutsceneEntities.Ref> actorState(){return actors;}
 private LoadedCutsceneEntities.Ref hold(LoadedCutsceneEntities.Lease lease){if(lease==null)return null;if(temporary==null){lease.close();throw new IllegalStateException("No extras resolution scope");}temporary.add(lease);return lease.ref;}
 private boolean excluded(String uid){String def=scene.actorDefinitionByUid(uid),name=scene.actorScriptByUid(uid);return def.equals("CREATURE_DEMON_DOOR_FACE_01")||def.equals("CREATURE_NW_DEMON_DOOR_FACE_01")||Arrays.asList(actors.registeredNames()).contains(name);}
 @Override public boolean execute(int line,int group,String verb,String[] fields)throws IOException{
  if(!(group==0&&verb.equals("RemoveExtras"))&&!(group==3&&verb.equals("Remove")))return false;
  synchronized(scene){if(closed||temporary!=null)throw new IllegalStateException("Unavailable loaded extras");temporary=new ArrayList<>();unsupported=false;
   try{
    if(group==3){boolean accepted=remove.execute(line,group,verb,fields);return !unsupported&&accepted;}
    if(!fields[4].isEmpty()&&!fields[5].isEmpty())return false;
    return extras.execute(line,group,verb,fields);
   }catch(UncheckedIOException failure){throw failure.getCause();}
   finally{
    HashSet<String> selected=new HashSet<>();for(LoadedCutsceneEntities.Ref actor:extras.selectedActors())selected.add(actor.uid);
    for(LoadedCutsceneEntities.Lease lease:temporary){if(selected.contains(lease.ref.uid)&&!retained.containsKey(lease.ref.uid))retained.put(lease.ref.uid,lease);else lease.close();}temporary=null;
   }
  }
 }
 public int selectedCount(){synchronized(scene){return extras.selectedCount();}}
 @Override public void close(){synchronized(scene){if(temporary!=null)throw new IllegalStateException("Extras command running");if(!closed){for(LoadedCutsceneEntities.Lease lease:retained.values())lease.close();retained.clear();closed=true;}}}
}
