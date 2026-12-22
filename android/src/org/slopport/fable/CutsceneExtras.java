package org.slopport.fable;
import java.io.IOException;
import java.util.ArrayList;
import java.util.List;

/** RemoveExtras protocol. The host owns real entity liveness, drawable/limbo
 * operations and teleportation; visibility is not entity-resource availability.
 * One instance belongs to one interpreter invocation, not to an individual line.
 * Host names/definitions are nonnull; alive(null) is false. P is a detached snapshot.
 */
public final class CutsceneExtras<T,P> implements CutsceneCommandStream.Handler {
 public interface Host<T,P> {
  List<T> creaturesExcludingHero();List<T> creaturesInArea(T center,float radius);
  String definition(T actor);String name(T actor);boolean alive(T actor);
  P pose(T actor);void drawable(T actor,boolean value);void limbo(T actor,boolean value,boolean notify);
  void teleport(T actor,P pose);
  /** Adapter capability gate before the first mutation; pure on stable hosts. */
  default boolean canApply(List<T> population,T target,boolean first){return true;}
 }
 private final Host<T,P> host;private final CutsceneActors<T> actors;
 private final ArrayList<T> selected=new ArrayList<>();private final ArrayList<P> originals=new ArrayList<>();
 private boolean initialized,executing,failed;
 public CutsceneExtras(Host<T,P> host,CutsceneActors<T> actors){if(host==null||actors==null)throw new IllegalArgumentException("Missing extras host or actor state");this.host=host;this.actors=actors;}
 public synchronized int selectedCount(){return selected.size();}
 /** Detached cohort for the adapter that owns entity-resource leases. */
 public synchronized List<T> selectedActors(){return new ArrayList<>(selected);}
 @Override public synchronized boolean execute(int line,int group,String verb,String[] fields)throws IOException{
  if(group!=0||!verb.equals("RemoveExtras"))return false;
  if(executing||failed)throw new IllegalStateException("Unavailable RemoveExtras state");executing=true;
  try{
   String mode=fields[3];boolean limbo=mode.equalsIgnoreCase("limbo"),restore=mode.equalsIgnoreCase("return");
   T target=null;if(!mode.isEmpty()&&!mode.equalsIgnoreCase("null")&&!limbo&&!restore)target=actors.resolve(mode);
   boolean show=(NativeCutscene.tokenFlags(fields[2])&NativeCutscene.MATCH_FALSE)!=0;
   boolean first=!initialized;
   if(first){
    List<T> population;
    if(fields[4].isEmpty()||fields[5].isEmpty())population=host.creaturesExcludingHero();
    else population=host.creaturesInArea(actors.resolve(fields[4]),NativeCutscene.floatToken53(fields[5]));
    if(!host.canApply(population,target,true))return false;
    String[] registered=actors.registeredNames();
    for(T actor:new ArrayList<>(population)){
     String def=host.definition(actor);if(def.equals("CREATURE_DEMON_DOOR_FACE_01")||def.equals("CREATURE_NW_DEMON_DOOR_FACE_01"))continue;
     String name=host.name(actor);boolean excluded=false;for(String keep:registered)if(keep.equals(name)){excluded=true;break;}
     if(excluded||!host.alive(actor))continue;
     // Keep the first snapshot: subsequent relocations append in the original,
     // but RETURN still indexes the initial selected-count prefix.
     selected.add(actor);originals.add(host.pose(actor));
     apply(actor,show,limbo);
     if(!show&&host.alive(target))host.teleport(actor,host.pose(target));
    }
    initialized=true;
   }else{
    if(!host.canApply(selected,target,false))return false;
    for(int i=0;i<selected.size();i++){
     T actor=selected.get(i);if(!host.alive(actor))continue;apply(actor,show,limbo);
     if(show){if(restore)host.teleport(actor,originals.get(i));}
     else if(host.alive(target)){host.pose(actor);host.teleport(actor,host.pose(target));}
    }
   }
   return true;
  }catch(IOException|RuntimeException|Error failure){failed=true;throw failure;}finally{executing=false;}
 }
 private void apply(T actor,boolean show,boolean limbo){if(limbo)host.limbo(actor,!show,true);else host.drawable(actor,show);}
}
