package org.slopport.fable.tests;
import android.content.Context;
import java.io.*;
import java.util.*;
import org.json.*;
import org.slopport.fable.*;
final class CutsceneRegistryChecks {
 private static void check(boolean yes,String message){if(!yes)throw new AssertionError(message);}
 static int run(Context context)throws Exception{
  ByteArrayOutputStream data=new ByteArrayOutputStream();try(InputStream in=context.getAssets().open("cutscene-registry-expected.json")){byte[] b=new byte[4096];int n;while((n=in.read(b))!=-1)data.write(b,0,n);}JSONArray cases=new JSONObject(new String(data.toByteArray(),"UTF-8")).getJSONArray("cases");
  for(int s=0;s<cases.length();s++){
   ArrayList<String> events=new ArrayList<>();CutsceneEntityRegistry<Long> registry=new CutsceneEntityRegistry<>(new CutsceneEntityRegistry.Factory<Long>(){
    public CutsceneEntityState create(Long key){return new CutsceneEntityState(new CutsceneEntityState.Host(){public void refreshMetadata(){events.add("R"+key);}public CutsceneEntityState.Entity entity(){return null;}});}
    public void discard(Long key,CutsceneEntityState state){events.add("D"+key);}
   });JSONObject c=cases.getJSONObject(s);ArrayList<CutsceneEntityRegistry<Long>.Lease> leases=new ArrayList<>();
   for(int k=0;k<3;k++){int count=c.getJSONArray("external_leases").getInt(k);CutsceneEntityRegistry<Long>.Lease first=registry.acquire((long)k+1);if(count==0)first.close();else{leases.add(first);for(int n=1;n<count;n++)leases.add(registry.acquire((long)k+1));}}
   events.clear();registry.refresh();JSONArray expected=c.getJSONArray("events");check(events.size()==expected.length(),"Registry event count "+s);for(int i=0;i<events.size();i++)check(events.get(i).equals(expected.getString(i)),"Original registry event order "+s+"/"+i);
   int expectedSize=Integer.bitCount(c.getInt("survivors"));check(registry.size()==expectedSize,"Registry survivors "+s);for(CutsceneEntityRegistry<Long>.Lease lease:leases)lease.close();registry.refresh();check(registry.size()==0,"Released registry entry retained");
  }
  final int[] created={0},discarded={0},metadata={0};final float[] position={1,2,3};
  CutsceneEntityState.Physics physics=new CutsceneEntityState.Physics(){public float[] position(){return position;}public float yaw(){return .25f;}};
  CutsceneEntityState.Entity entity=new CutsceneEntityState.Entity(){public int flags(){return 0;}public CutsceneEntityState.Physics physics(){return physics;}};
  CutsceneEntityRegistry<Long> registry=new CutsceneEntityRegistry<>(new CutsceneEntityRegistry.Factory<Long>(){public CutsceneEntityState create(Long key){created[0]++;CutsceneEntityState state=new CutsceneEntityState(new CutsceneEntityState.Host(){public void refreshMetadata(){metadata[0]++;}public CutsceneEntityState.Entity entity(){return entity;}});state.bindPose();return state;}public void discard(Long key,CutsceneEntityState state){discarded[0]++;}});
  CutsceneEntityRegistry<Long>.Lease a=registry.acquire(0x100000001L);CutsceneEntityState old=a.state();position[0]=10;
  CutsceneEntityRegistry<Long>.Lease b=registry.acquire(0x100000001L);check(a.state()==b.state()&&created[0]==1&&metadata[0]==1&&b.state().pose()[0]==1,"Cached lookup refreshed pose or replaced wrapper");
  registry.refresh();check(b.state().pose()[0]==10,"Frame did not refresh retained wrapper");
  CutsceneEntityRegistry<Long>.Lease other=registry.acquire(0x200000001L);check(other.state()!=a.state()&&created[0]==2,"High half of identity ignored");
  a.close();a.close();b.close();check(registry.size()==2,"Release immediately removed cached entry");registry.refresh();check(registry.size()==1&&discarded[0]==1,"Frame ownership sweep incorrect");
  boolean closed=false;try{a.state();}catch(IllegalStateException expected){closed=true;}check(closed,"Closed lease remained usable");
  CutsceneEntityRegistry<Long>.Lease fresh=registry.acquire(0x100000001L);check(fresh.state()!=old&&fresh.state().pose()[0]==10&&created[0]==3,"Evicted identity reused stale wrapper");fresh.close();other.close();registry.refresh();check(registry.size()==0&&discarded[0]==3,"Lifecycle cleanup incomplete");
  final CutsceneEntityState[] rebound=new CutsceneEntityState[1];final boolean[] replace={false};
  CutsceneEntityState.Entity removed=new CutsceneEntityState.Entity(){public int flags(){return 1;}public CutsceneEntityState.Physics physics(){return physics;}};
  rebound[0]=new CutsceneEntityState(new CutsceneEntityState.Host(){public void refreshMetadata(){if(replace[0]){replace[0]=false;rebound[0].bindPose();}}public CutsceneEntityState.Entity entity(){return removed;}});
  rebound[0].bindPose();check(rebound[0].pose()[0]==10&&!rebound[0].available(),"Binding incorrectly used frame availability gate");position[0]=20;rebound[0].refresh();check(rebound[0].pose()[0]==10,"Removed entity frame refreshed pose");replace[0]=true;rebound[0].refreshMetadataOnly();check(rebound[0].pose()[0]==20,"Metadata rebind did not initialize replacement pose");
  return cases.length();
 }
}
