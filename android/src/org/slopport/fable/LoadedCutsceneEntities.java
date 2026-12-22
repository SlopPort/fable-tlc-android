package org.slopport.fable;
import java.io.*;
import java.util.*;

/** Registry for this loaded world session. UID availability is the lifetime of
 * the loaded representation, not a decoded original entity manager or health. */
public final class LoadedCutsceneEntities {
 private final NativeScene scene;
 private final Map<String,NativeWorldThing> descriptions=new HashMap<>();
 private final Map<String,Ref> refs=new HashMap<>();
 private final CutsceneEntityRegistry<String> registry;
 public final class Ref {
  public final String uid;private final NativeWorldThing marker;private final CutsceneEntityState state;private boolean present;
  private Ref(String uid,NativeWorldThing marker){this.uid=uid;this.marker=marker;
   state=new CutsceneEntityState(new CutsceneEntityState.Host(){
    public void refreshMetadata(){boolean now=exists();if(now&&!present)state.bindPose();present=now;}
    public CutsceneEntityState.Entity entity(){return exists()?entity:null;}
   });present=exists();if(present)state.bindPose();
  }
  private NativeWorldThing marker(){try{NativeWorldThing current=scene.findLoadedThing(marker.script);return current!=null&&uid.equals(current.uid)?current:null;}catch(IOException e){throw new UncheckedIOException(e);}}
  public boolean exists(){return marker==null?scene.actorIndexByUid(uid)>=0:marker()!=null;}
  public boolean creature(){return marker==null;}
  public String definition(){return creature()?scene.actorDefinitionByUid(uid):marker.definition;}
  public String name(){return creature()?scene.actorScriptByUid(uid):marker.script;}
  public boolean hasPhysics(){return creature()?scene.actorPlacementByUid(uid)!=null:marker()!=null&&marker().markerRhs()!=null;}
  private float[] physicalPosition(){return creature()?scene.actorPositionByUid(uid):marker().position();}
  private float physicalYaw(){float[] rhs;if(creature()){float[] p=scene.actorPlacementByUid(uid);rhs=Arrays.copyOfRange(p,3,9);}else rhs=marker().markerRhs();try{return NativeCutscene.facingAngles(rhs)[0];}catch(IOException e){throw new UncheckedIOException(e);}}
  private final CutsceneEntityState.Physics physics=new CutsceneEntityState.Physics(){public float[] position(){return physicalPosition();}public float yaw(){return physicalYaw();}};
  private final CutsceneEntityState.Entity entity=new CutsceneEntityState.Entity(){public int flags(){return 0;}public CutsceneEntityState.Physics physics(){return hasPhysics()?physics:null;}};
  public float[] cachedPose(){return state.pose();}
 }
 public final class Lease implements AutoCloseable {
  public final Ref ref;private final CutsceneEntityRegistry<String>.Lease owner;
  private Lease(Ref ref,CutsceneEntityRegistry<String>.Lease owner){this.ref=ref;this.owner=owner;}
  public void close(){owner.close();}
 }
 public LoadedCutsceneEntities(NativeScene scene){if(scene==null)throw new IllegalArgumentException("Missing loaded scene");this.scene=scene;
  registry=new CutsceneEntityRegistry<>(new CutsceneEntityRegistry.Factory<String>(){
   public CutsceneEntityState create(String uid){Ref ref=new Ref(uid,descriptions.get(uid));refs.put(uid,ref);return ref.state;}
   public void discard(String uid,CutsceneEntityState state){Ref ref=refs.get(uid);if(ref!=null&&ref.state==state)refs.remove(uid);descriptions.remove(uid);}
  });
 }
 public Lease creature(String uid){synchronized(scene){if(scene.actorIndexByUid(uid)<0)throw new IllegalStateException("Missing creature UID");descriptions.put(uid,null);return acquire(uid);}}
 public Lease world(String name)throws IOException{synchronized(scene){NativeWorldThing thing=scene.findLoadedThing(name);if(thing==null){if(!scene.loadedScriptNameAbsent(name))throw new UnsupportedOperationException("Source entity not represented or coverage incomplete");return null;}if(!thing.kind.equals("creature")&&!thing.kind.equals("marker"))throw new UnsupportedOperationException("Target physics not represented");descriptions.put(thing.uid,thing.kind.equals("marker")?thing:null);return acquire(thing.uid);}}
 private Lease acquire(String uid){CutsceneEntityRegistry<String>.Lease lease=registry.acquire(uid);return new Lease(refs.get(uid),lease);}
 public void refresh(){synchronized(scene){registry.refresh();}}
 public int size(){synchronized(scene){return registry.size();}}
}
