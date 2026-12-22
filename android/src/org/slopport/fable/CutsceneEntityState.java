package org.slopport.fable;

/** Script-object pose cache. Physics movement alone does not refresh this cache.
 * Host handles must remain stable within one call, as in the bounded reference.
 * The entity flag tested here is removal, not health, drawable or limbo.
 */
public final class CutsceneEntityState {
 public interface Physics {float[] position();float yaw();}
 public interface Entity {int flags();Physics physics();}
 public interface Host {void refreshMetadata();Entity entity();}
 private final Host host;private final float[] pose=new float[4];private boolean refreshing,binding;
 public CutsceneEntityState(Host host){if(host==null)throw new IllegalArgumentException("Missing entity host");this.host=host;}
 public synchronized boolean available(){return host.entity()!=null&&(host.entity().flags()&1)==0;}
 public synchronized float[] pose(){return pose.clone();}
 /** Cached registry lookup repairs metadata/references without refreshing pose. */
 public synchronized void refreshMetadataOnly(){if(refreshing)throw new IllegalStateException("Reentrant entity refresh");refreshing=true;try{host.refreshMetadata();}finally{refreshing=false;}}
 /** Pose part of initial/replacement entity binding. The metadata callback may
  * invoke this after repairing a stale reference. Binding does not test removal
  * and is distinct from a normal availability-gated frame refresh. */
 public synchronized void bindPose(){
  if(binding)throw new IllegalStateException("Reentrant entity binding");binding=true;
  try{if(host.entity()==null)throw new IllegalStateException("Missing bound entity");if(host.entity().physics()!=null)copyPhysicsPose();}finally{binding=false;}
 }
 private void copyPhysicsPose(){
  float[] position=host.entity().physics().position();
  if(position==null||position.length!=3)throw new IllegalStateException("Invalid physics position");
  for(int i=0;i<3;i++){if(!Float.isFinite(position[i]))throw new IllegalStateException("Nonfinite physics position");pose[i]=position[i];}
  float yaw=host.entity().physics().yaw();if(!Float.isFinite(yaw))throw new IllegalStateException("Nonfinite physics yaw");pose[3]=yaw;
 }
 public synchronized void refresh(){
  if(refreshing)throw new IllegalStateException("Reentrant entity refresh");refreshing=true;
  try{
   host.refreshMetadata();
   if(available()&&host.entity().physics()!=null){
    copyPhysicsPose();
   }
  }finally{refreshing=false;}
 }
 /** Original global creature-enumeration predicate, independent of health.
  * Full world list traversal and creation of resource wrappers belong to host. */
 public static boolean creatureInGlobalList(int flags,int type){return (flags&12)==12&&(flags&33)==0&&(type&31)==31;}
}
