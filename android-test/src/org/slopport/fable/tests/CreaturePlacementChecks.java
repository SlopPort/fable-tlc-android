package org.slopport.fable.tests;
import java.util.*;
import org.json.*;
import org.slopport.fable.*;

final class CreaturePlacementChecks {
 private static void check(boolean yes,String message){if(!yes)throw new AssertionError(message);}
 static int run(NativeScene scene)throws Exception{
  JSONObject initial=WorldState.capture(scene,"own-physics-probe");int checks=0;
  try{
   String uid=scene.findLoadedThing("NOVI_Theresa").uid;float[] pose=scene.actorPlacementByUid(uid);check(pose!=null,"Missing initial independent placement");checks++;
   float[] rhs=NativeCutscene.facingRhs(new float[]{.125f,.125f,.25f});System.arraycopy(rhs,0,pose,3,6);pose[9]=.017f;scene.setActorPlacementByUid(uid,pose);
   long revision=scene.runtimeActorRevision();scene.setActorPlacementByUid(uid,pose);check(scene.runtimeActorRevision()==revision,"Identical placement changed revision");checks++;
   float[] independent=scene.actorPlacementByUid(uid);independent[0]+=10;check(!Arrays.equals(independent,scene.actorPlacementByUid(uid)),"Placement array was shared");checks++;
   for(int i=0;i<256;i++){scene.relocateActorByUid(uid,pose[0]+i*.125f,pose[1],pose[2],(i%8)*.125f);check(Float.floatToRawIntBits(scene.actorPlacementByUid(uid)[9])==Float.floatToRawIntBits(.017f),"Repeated relocation changed independent scale");}checks++;
   scene.faceActor(scene.actorIndexByUid(uid),pose[0]+100,pose[1]+10);check(Float.floatToRawIntBits(scene.actorPlacementByUid(uid)[9])==Float.floatToRawIntBits(.017f),"Conversation facing changed independent scale");checks++;
   JSONObject snapshot=WorldState.capture(scene,"own-physics-probe");String baseline=scene.creatureState().toJson().toString();revision=scene.runtimeActorRevision();
   for(int bad=0;bad<8;bad++){
    float[] invalid=bad==0?null:bad==1?new float[9]:scene.actorPlacementByUid(uid);
    if(bad==2)invalid[0]=Float.NaN;if(bad==3)invalid[3]=Float.POSITIVE_INFINITY;if(bad==4)Arrays.fill(invalid,3,9,0);if(bad==5)invalid[9]=0;if(bad==6)invalid[9]=Float.NaN;if(bad==7)System.arraycopy(invalid,3,invalid,6,3);
    boolean rejected=false;try{scene.setActorPlacementByUid(uid,invalid);}catch(IllegalStateException expected){rejected=true;}
    check(rejected&&revision==scene.runtimeActorRevision()&&baseline.equals(scene.creatureState().toJson().toString()),"Invalid placement partially applied");checks++;
   }
   for(int bad=0;bad<9;bad++){
    JSONObject invalid=new JSONObject(snapshot.toString());JSONArray rows=invalid.getJSONArray("creature_state");JSONObject row=null;for(int i=0;i<rows.length();i++)if(rows.getJSONObject(i).getString("uid").equals(uid))row=rows.getJSONObject(i);
    JSONArray bits=row.getJSONArray("physics_bits");
    if(bad==0)row.remove("physics_bits");if(bad==1)row.put("physics_bits","invalid");if(bad==2)bits.remove(0);if(bad==3)bits.put(0,1.5);if(bad==4)bits.put(0,4294967296L);if(bad==5)bits.put(0,0x7fc00000);if(bad==6)bits.put(6,0);if(bad==7)for(int k=0;k<6;k++)bits.put(k,0);if(bad==8)bits.put(6,Float.floatToIntBits(.02f));
    invalid.put("hour",12.0).put("open_doors",new JSONArray());boolean rejected=false;try{WorldState.restore(scene,invalid,"own-physics-probe");}catch(Exception expected){rejected=true;}
    check(rejected&&revision==scene.runtimeActorRevision()&&baseline.equals(scene.creatureState().toJson().toString())&&scene.worldHour()==snapshot.getDouble("hour")&&scene.openDoors().length==snapshot.getJSONArray("open_doors").length(),"Invalid physics save partially applied");checks++;
   }
   float[] model=scene.actorModelByUid(uid);model[12]+=.25f;scene.setActorModelByUid(uid,model);check(scene.actorPlacementByUid(uid)!=null,"Translation invalidated retained basis");checks++;
   model[0]+=.001f;scene.setActorModelByUid(uid,model);check(scene.actorPlacementByUid(uid)==null,"Arbitrary basis edit retained stale physics");checks++;
   revision=scene.runtimeActorRevision();boolean rejected=false;try{scene.relocateActorByUid(uid,0,0,0,0);}catch(IllegalStateException expected){rejected=true;}check(rejected&&revision==scene.runtimeActorRevision(),"Unknown basis relocated");checks++;
   JSONObject unknown=WorldState.capture(scene,"own-physics-probe");WorldState.restore(scene,unknown,"own-physics-probe");check(scene.actorPlacementByUid(uid)==null,"Unknown basis did not round-trip");checks++;
   JSONObject legacy=new JSONObject(snapshot.toString());legacy.put("version",7);JSONArray rows=legacy.getJSONArray("creature_state");for(int i=0;i<rows.length();i++)rows.getJSONObject(i).remove("physics_bits");WorldState.restore(scene,legacy,"own-physics-probe");check(scene.actorPlacementByUid(uid)==null,"Legacy v7 invented physical basis");checks++;
   WorldState.restore(scene,snapshot,"own-physics-probe");check(baseline.equals(scene.creatureState().toJson().toString()),"V8 physical state not restored after v7");checks++;
   return checks;
  }finally{WorldState.restore(scene,initial,"own-physics-probe");}
 }
}
