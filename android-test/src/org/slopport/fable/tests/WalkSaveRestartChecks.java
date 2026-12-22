package org.slopport.fable.tests;
import android.app.*;
import android.content.Intent;
import android.os.*;
import java.io.*;
import java.lang.reflect.*;
import org.json.*;
import org.slopport.fable.NativeScene;

public final class WalkSaveRestartChecks extends Instrumentation {
 private String phase;
 @Override public void onCreate(Bundle args){super.onCreate(args);phase=args.getString("phase");start();}
 private Object field(Object target,String name)throws Exception{Field f=target.getClass().getDeclaredField(name);f.setAccessible(true);return f.get(target);}
 @Override public void onStart(){Bundle result=new Bundle();try{
  if("cleanup".equals(phase)){
   File dir=new File(getTargetContext().getCacheDir(),"walk-save-restart-probe");
   for(String name:new String[]{"slot0.json","slot0.json.bak","slot0.json.tmp"}){File file=new File(dir,name);if(file.exists()&&!file.delete())throw new IOException("Probe cleanup failed");}
   if(dir.exists()&&!dir.delete())throw new IOException("Probe directory cleanup failed");
   result.putString("report",new JSONObject().put("status","pass").put("phase",phase).put("pid",android.os.Process.myPid()).toString());finish(-1,result);return;
  }
  if(!"seed".equals(phase)&&!"recover".equals(phase))throw new IllegalArgumentException("Unknown phase");
  File dir=new File(getTargetContext().getCacheDir(),"walk-save-restart-probe");
  if("seed".equals(phase)&&dir.exists())throw new IOException("Prior probe directory exists");
  Intent intent=new Intent().setClassName("org.slopport.fable","org.slopport.fable.WalkActivity").addFlags(Intent.FLAG_ACTIVITY_NEW_TASK).putExtra("save_restart_probe",true);
  Activity activity=startActivitySync(intent);long deadline=SystemClock.uptimeMillis()+180000;
  while(!(Boolean)field(activity,"ready")){Object error=field(activity,"failure");if(error!=null)throw new AssertionError(error.toString());if(SystemClock.uptimeMillis()>deadline)throw new AssertionError("Walk load timeout");Thread.sleep(100);}
  NativeScene scene=(NativeScene)field(activity,"scene");
  org.slopport.fable.NativeCutscene outroScene=(org.slopport.fable.NativeCutscene)field(activity,"outroScene");
  if(outroScene==null||outroScene.commands.length!=8||outroScene.commands[0].length!=134||outroScene.commands[1].length!=4||outroScene.commands[2].length!=2)throw new AssertionError("Actual WalkActivity did not load outro commands");
  boolean runtimeRestored="recover".equals(phase);int runtimeMatrixValues=0;
  JSONObject initialRuntime=scene.runtimeActors().toJson();
  if(initialRuntime.getJSONArray("records").length()!=(runtimeRestored?2:0)||!initialRuntime.getString("sequence").equals(runtimeRestored?"2":"0"))throw new AssertionError("Initial/restored runtime population differs");
  int creatureMatrixValues=0,invalidCreatureStates=0,physicsValues=0;
  if(runtimeRestored){
   JSONObject savedBody=new JSONObject(new JSONObject(new String(java.nio.file.Files.readAllBytes(new File(dir,"slot0.json").toPath()),"UTF-8")).getString("body"));
   JSONObject world=savedBody.getJSONObject("world");if(world.getInt("version")!=8)throw new AssertionError("Expected world v8");
   JSONArray saved=world.getJSONArray("creature_state"),actual=scene.creatureState().toJson();
   if(saved.length()!=actual.length())throw new AssertionError("Restored creature population differs");
   java.util.HashMap<String,JSONObject> byUid=new java.util.HashMap<>();for(int i=0;i<actual.length();i++)byUid.put(actual.getJSONObject(i).getString("uid"),actual.getJSONObject(i));
   for(int i=0;i<saved.length();i++){JSONObject before=saved.getJSONObject(i),after=byUid.get(before.getString("uid"));if(after==null)throw new AssertionError("Creature UID missing after restart");
    for(String flag:new String[]{"drawable","limbo","hidden"})if(before.getBoolean(flag)!=after.getBoolean(flag))throw new AssertionError("Creature flag lost after restart");
    for(int k=0;k<16;k++){if(before.getJSONArray("model_bits").getInt(k)!=after.getJSONArray("model_bits").getInt(k))throw new AssertionError("Creature transform lost after restart");creatureMatrixValues++;}
    if(before.isNull("physics_bits")!=after.isNull("physics_bits"))throw new AssertionError("Physics availability lost after restart");
    if(!before.isNull("physics_bits"))for(int k=0;k<7;k++){if(before.getJSONArray("physics_bits").getInt(k)!=after.getJSONArray("physics_bits").getInt(k))throw new AssertionError("Physics float bits lost after restart");physicsValues++;}
   }
  }
  float[] theresaMarker=scene.markerPosition("MK_OIF_THERESA");
  int originalTheresa=-1;for(int i=0;i<1000;i++){try{if("NOVI_Theresa".equals(scene.actorScript(i))){originalTheresa=i;break;}}catch(Exception end){break;}}
  if(originalTheresa<0||theresaMarker==null)throw new AssertionError("Missing Theresa appearance or marker");
  float[] originalTheresaPosition=scene.actorPosition(originalTheresa);
  int createdTheresa=-1,hiddenTheresa=-1;
  if(!runtimeRestored){
   long revision=scene.runtimeActorRevision();
   createdTheresa=scene.spawnLoadedCreature("CREATURE_YOUNG_SISTER","MK_OIF_THERESA","Theresa","NULL");
   hiddenTheresa=scene.spawnLoadedCreature("CREATURE_YOUNG_SISTER","MK_OIF_THERESA","TheresaHidden","NULL");
   scene.setActorHidden(hiddenTheresa,true);
   if(scene.runtimeActorRevision()==revision)throw new AssertionError("Runtime edit does not trigger autosave");
  }else{
   for(int i=0;i<1000;i++){try{String script=scene.actorScript(i);if("Theresa".equals(script))createdTheresa=i;if("TheresaHidden".equals(script))hiddenTheresa=i;}catch(Exception end){break;}}
   JSONObject document=new JSONObject(new String(java.nio.file.Files.readAllBytes(new File(dir,"slot0.json").toPath()),"UTF-8"));
   JSONArray savedActors=new JSONObject(document.getString("body")).getJSONObject("world").getJSONObject("runtime_actors").getJSONArray("records");
   JSONArray actualActors=initialRuntime.getJSONArray("records");
   for(int actor=0;actor<2;actor++){
    JSONObject savedActor=savedActors.getJSONObject(actor),actualActor=actualActors.getJSONObject(actor);
    for(String key:new String[]{"uid","source_uid","definition","script","section"})if(!savedActor.getString(key).equals(actualActor.getString(key)))throw new AssertionError("Runtime identity differs after process restart");
    if(savedActor.getBoolean("hidden")!=actualActor.getBoolean("hidden"))throw new AssertionError("Runtime hidden state differs");
    for(int k=0;k<16;k++){if(savedActor.getJSONArray("model_bits").getInt(k)!=actualActor.getJSONArray("model_bits").getInt(k))throw new AssertionError("Runtime transform differs after restart");runtimeMatrixValues++;}
   }
  }
  float[] expectedCreatedPosition=theresaMarker.clone();if(runtimeRestored)expectedCreatedPosition[0]+=.375f;
  if(createdTheresa<0||hiddenTheresa<0||!scene.actorScript(createdTheresa).equals("Theresa")||!scene.actorActive(createdTheresa)||scene.actorActive(hiddenTheresa)||!java.util.Arrays.equals(expectedCreatedPosition,scene.actorPosition(createdTheresa))||!java.util.Arrays.equals(originalTheresaPosition,scene.actorPosition(originalTheresa)))throw new AssertionError("Runtime Theresa identity/placement/visibility differs");
  int rejectedCreates=0;
  for(int invalid=0;invalid<3;invalid++){
   boolean failed=false;
   try{scene.spawnLoadedCreature(invalid==2?"UNKNOWN_CREATURE":"CREATURE_YOUNG_SISTER",invalid==1?"UNKNOWN_MARKER":"MK_OIF_THERESA",invalid==0?"Theresa":"INVALID_CREATION","NULL");}catch(Exception expected){failed=true;}
   if(!failed||!java.util.Arrays.equals(expectedCreatedPosition,scene.actorPosition(createdTheresa)))throw new AssertionError("Invalid creation changed runtime actor");
   rejectedCreates++;
  }
  String staticUid=scene.actorUid(originalTheresa),runtimeUid=scene.actorUid(createdTheresa),limboUid=scene.actorUid(0);
  if(!runtimeRestored){
   float[] placement=scene.actorPlacementByUid(staticUid),rhs=org.slopport.fable.NativeCutscene.facingRhs(new float[]{.125f,.125f,.25f});System.arraycopy(rhs,0,placement,3,6);placement[9]=.017f;scene.setActorPlacementByUid(staticUid,placement);
   float[] model=scene.actorModelByUid(staticUid);model[12]+=.125f;model[13]-=.25f;model[3]=Float.intBitsToFloat(0x80000000);scene.setActorModelByUid(staticUid,model);
   model=scene.actorModelByUid(runtimeUid);model[12]+=.375f;scene.setActorModelByUid(runtimeUid,model);
   scene.setActorDrawableByUid(staticUid,false);scene.setActorDrawableByUid(runtimeUid,false);scene.setActorLimboByUid(limboUid,true);scene.setActorLimboByUid(scene.actorUid(hiddenTheresa),true);
  }
  if(Float.floatToRawIntBits(scene.actorModelByUid(staticUid)[3])!=0x80000000)throw new AssertionError("Signed zero lost in creature state roundtrip");
  float[] retainedPlacement=scene.actorPlacementByUid(staticUid);if(retainedPlacement==null||Float.floatToRawIntBits(retainedPlacement[9])!=Float.floatToRawIntBits(.017f))throw new AssertionError("Known independent scale lost");
  if(scene.actorDrawableByUid(runtimeUid)||!scene.actorActiveByUid(runtimeUid)||!scene.actorLimboByUid(limboUid))throw new AssertionError("Drawable/activity/limbo states conflated");
  float[] moved=scene.actorPositionByUid(runtimeUid);if(scene.nearestActor(moved[0],moved[1],.001f)!=createdTheresa)throw new AssertionError("Invisible drawable lost interaction");
  scene.setActorLimboByUid(runtimeUid,true);if(scene.actorActiveByUid(runtimeUid)||scene.actorIndexByUid(runtimeUid)!=createdTheresa||scene.nearestActor(moved[0],moved[1],.001f)==createdTheresa)throw new AssertionError("Limbo did not preserve UID and suppress interaction");
  scene.setActorLimboByUid(runtimeUid,false);if(!scene.actorActiveByUid(runtimeUid)||scene.actorDrawableByUid(runtimeUid))throw new AssertionError("Leaving limbo changed drawable state");
  long flagRevision=scene.runtimeActorRevision();scene.setActorDrawableByUid(runtimeUid,false);scene.setActorLimboByUid(runtimeUid,false);if(scene.runtimeActorRevision()!=flagRevision)throw new AssertionError("Idempotent actor state changed revision");
  float[] baselineModel=scene.actorModelByUid(runtimeUid);for(int bad=0;bad<4;bad++){
   float[] invalid=bad==0?null:bad==1?new float[15]:baselineModel.clone();if(bad==2)invalid[0]=Float.NaN;if(bad==3)invalid[15]=0;
   boolean failed=false;try{scene.setActorModelByUid(runtimeUid,invalid);}catch(RuntimeException expected){failed=true;}
   if(!failed||!java.util.Arrays.equals(baselineModel,scene.actorModelByUid(runtimeUid))||scene.runtimeActorRevision()!=flagRevision)throw new AssertionError("Invalid direct creature transform committed");
  }
  int live=-1,dead=-1;
  for(int actor=0;actor<1000;actor++){
   String script;try{script=scene.actorScript(actor);}catch(Exception end){break;}
   if("NOVI_LiveFather".equals(script))live=actor;
   if("OVI_DeadFather".equals(script))dead=actor;
  }
  if(live<0||dead<0)throw new AssertionError("Missing phase actors");
  boolean expectPost="recover".equals(phase);
  float[] outro=scene.markerPosition("M_TriggerOutro");
  if(outro==null||outro.length!=3)throw new AssertionError("Missing active outro marker");
  for(float v:outro)if(!Float.isFinite(v))throw new AssertionError("Nonfinite marker world position");
  if(scene.markerPosition("NONEXISTENT_MARKER")!=null)throw new AssertionError("Unknown marker resolved");
  scene.setWorldSections(new String[]{"NULL",expectPost?"Q__OakValeIntro_PostAttack":"Q_NewOakValeIntro_PreAttack"});
  if(scene.markerPosition("M_TriggerOutro")!=null)throw new AssertionError("Omitted quest section still resolves marker");
  Method ensureIntro=activity.getClass().getDeclaredMethod("ensureIntroSection",NativeScene.class);ensureIntro.setAccessible(true);ensureIntro.invoke(null,scene);
  if(!java.util.Arrays.equals(outro,scene.markerPosition("M_TriggerOutro")))throw new AssertionError("Legacy active quest section not repaired");
  float[] expectedOutro={3456f+83.421387f,736f+206.634155f,13.091315f};
  if(!java.util.Arrays.equals(outro,expectedOutro))throw new AssertionError("Marker WLD origin/local coordinate conversion differs");
  float[][] markerOffsets={{0,0,0},{1,0,0},{2,0,0},{3,0,0},{0,0,1},{0,0,2},{0,2,0},{1,1,1}};
  boolean[] markerAnswers={true,true,false,false,true,false,false,true};
  for(int i=0;i<markerOffsets.length;i++){
   float[] offset=markerOffsets[i];
   if(scene.markerWithinRadius("M_TriggerOutro",outro[0]+offset[0],outro[1]+offset[1],outro[2]+offset[2],2f)!=markerAnswers[i])throw new AssertionError("Original marker radius case differs: "+i);
  }


  if(scene.actorActive(live)==expectPost||scene.actorActive(dead)!=expectPost)throw new AssertionError("Initial/restored creature phase differs");
  if(scene.worldHour()!=(expectPost?23f:11f)||!scene.worldLightingTheme().equals(expectPost?"ENVIRONMENT_OV_POSTATTACK":"ENVIRONMENT_THEME1"))throw new AssertionError("Initial/restored time or environment differs");
  float[] initialLighting=scene.worldLightSample();
  scene.selectWorldLighting("ENVIRONMENT_THEME1");scene.setWorldHour(11f);float[] dayLighting=scene.worldLightSample();
  scene.selectWorldLighting("ENVIRONMENT_OV_POSTATTACK");scene.setWorldHour(23f);float[] postLighting=scene.worldLightSample();
  if(java.util.Arrays.equals(dayLighting,postLighting))throw new AssertionError("Post-attack lighting matches daytime");
  if(expectPost&&!java.util.Arrays.equals(initialLighting,postLighting))throw new AssertionError("Restored renderer lighting sample differs");

  int[] initialPost=scene.sectionPopulation("Q__OakValeIntro_PostAttack");
  if(initialPost[0]==0||(expectPost?initialPost[1]==0:initialPost[1]!=0)||(!expectPost&&initialPost[2]!=0))throw new AssertionError("Initial/restored static phase differs");
  scene.setWorldSections(new String[]{"NULL","Q_NewOakValeIntro","Q__OakValeIntro_PostAttack"});
  if(scene.actorActive(live)||!scene.actorActive(dead))throw new AssertionError("Post-attack creature section selection failed");
  int[] postPopulation=scene.sectionPopulation("Q__OakValeIntro_PostAttack");
  if(postPopulation[1]==0||postPopulation[2]==0)throw new AssertionError("Post-attack statics missing from render/collision");
  float[] deadPosition=scene.actorPosition(dead);
  if(scene.nearestActor(deadPosition[0],deadPosition[1],.01f)!=dead)throw new AssertionError("Active post-attack actor not selectable");
  scene.setWorldSections(new String[]{"NULL","Q_NewOakValeIntro","Q_NewOakValeIntro_PreAttack"});
  if(!scene.actorActive(live)||scene.actorActive(dead)||scene.nearestActor(deadPosition[0],deadPosition[1],.01f)==dead)throw new AssertionError("Inactive section actor remains selectable");
  int[] inactivePost=scene.sectionPopulation("Q__OakValeIntro_PostAttack");
  if(inactivePost[1]!=0||inactivePost[2]!=0)throw new AssertionError("Inactive statics remain visible or collidable");
  int[] prePopulation=scene.sectionPopulation("Q_NewOakValeIntro_PreAttack");
  if(prePopulation[1]==0)throw new AssertionError("Pre-attack statics missing");


  scene.setWorldSections(new String[]{"NULL","Q_NewOakValeIntro","Q__OakValeIntro_PostAttack"});

  if(!java.util.Arrays.equals(postPopulation,scene.sectionPopulation("Q__OakValeIntro_PostAttack")))throw new AssertionError("Static phase roundtrip differs");
  if("seed".equals(phase)){
   java.util.List<float[]> spots=(java.util.List<float[]>)field(activity,"barrelSpots");if(spots.isEmpty())throw new AssertionError("No barrels loaded");float[] spot=spots.get(0);
   if(scene.breakInstance(spot[0],spot[1],.005f,"OBJECT_BARREL_BREAKABLE").isEmpty())throw new AssertionError("Barrel break failed");
   int door=scene.nearestDoor((Float)field(activity,"x"),(Float)field(activity,"y"),10000);
   if(door<0||!scene.toggleDoor(door)||scene.openDoors().length!=1)throw new AssertionError("Door open failed");
   File file=new File(dir,"slot0.json");boolean written=false;
   while(SystemClock.uptimeMillis()<deadline){if(file.isFile())try{JSONObject document=new JSONObject(new String(java.nio.file.Files.readAllBytes(file.toPath()),"UTF-8"));JSONObject body=new JSONObject(document.getString("body"));if(body.getJSONObject("world").getJSONArray("broken_barrels").length()==1&&body.getJSONObject("world").getJSONArray("open_doors").length()==1&&body.getJSONObject("world").getJSONObject("runtime_actors").getJSONArray("records").length()==2&&body.getJSONObject("world").getDouble("hour")==23.0&&body.getJSONObject("world").getString("lighting_theme").equals("ENVIRONMENT_OV_POSTATTACK")&&body.getJSONObject("world").getJSONArray("world_sections").toString().contains("Q__OakValeIntro_PostAttack")){written=true;break;}}catch(Exception pending){}Thread.sleep(100);}
   if(!written)throw new AssertionError("Autosave timeout");
  }
  if(scene.brokenBarrelCount()!=1)throw new AssertionError("Destroyed barrel state differs");
  if(scene.openDoors().length!=1)throw new AssertionError("Open door state differs");
  int rejected=0,collisionChanges=0,poseValues=0,rebuildPaths=0;
  if("recover".equals(phase)){
   String[] originalDoors=scene.openDoors(),originalBarrels=scene.brokenBarrels();
   int door=scene.nearestDoor((Float)field(activity,"x"),(Float)field(activity,"y"),10000);
   float[] position=scene.actorPosition(door);
   JSONObject snapshot=org.slopport.fable.WorldState.capture(scene,(String)field(activity,"LEVEL"));
   JSONObject legacy=new JSONObject(snapshot.toString());
   legacy.put("version",3).put("creature_sections",legacy.getJSONArray("world_sections"));legacy.remove("world_sections");
   scene.setWorldSections(new String[]{});
   if(scene.nearestDoor(position[0],position[1],10000)!=-1||scene.actorActive(dead)||scene.sectionPopulation("NULL")[1]!=0||scene.sectionPopulation("NULL")[2]!=0)throw new AssertionError("Empty section selection did not disable world");
   if(scene.markerPosition("M_TriggerOutro")!=null)throw new AssertionError("Inactive marker resolved");
   org.slopport.fable.WorldState.restore(scene,legacy,(String)field(activity,"LEVEL"));
   if(!scene.actorActive(dead)||!java.util.Arrays.equals(postPopulation,scene.sectionPopulation("Q__OakValeIntro_PostAttack"))||!java.util.Arrays.equals(originalDoors,scene.openDoors()))throw new AssertionError("Legacy v3 section migration failed");
   if(scene.toggleDoor(door))throw new AssertionError("Expected closed door for collision comparison");
   java.util.ArrayList<float[]> paths=new java.util.ArrayList<>(),closedMoves=new java.util.ArrayList<>();
   for(int z=-1;z<=1;z++)for(int x=-4;x<=4;x++)for(int y=-4;y<=4;y++){
    float ax=position[0]+x*.5f,ay=position[1]+y*.5f,feet=position[2]+z*.5f;
    float[] path={ax,ay,feet,ax+.15f,ay+.15f};paths.add(path);
    closedMoves.add(scene.collideMove(path[0],path[1],path[2],path[3],path[4],.35f));
   }
   scene.buildWalkCollision();
   for(int i=0;i<paths.size();i++){
    float[] path=paths.get(i);
    float[] after=scene.collideMove(path[0],path[1],path[2],path[3],path[4],.35f);
    if(!java.util.Arrays.equals(closedMoves.get(i),after))throw new AssertionError("Collision rebuild changed a closed door path: "+i);
    rebuildPaths++;
   }
   org.slopport.fable.WorldState.restore(scene,snapshot,(String)field(activity,"LEVEL"));
   for(int i=0;i<paths.size();i++){
    float[] path=paths.get(i),closed=closedMoves.get(i);
    float[] restored=scene.collideMove(path[0],path[1],path[2],path[3],path[4],.35f);
    if(Math.abs(restored[0]-closed[0])+Math.abs(restored[1]-closed[1])>.0001f)collisionChanges++;
   }
   if(collisionChanges==0)throw new AssertionError("Restored open door collision matches closed state for all sampled paths");
   java.util.ArrayList<float[]> beforeRebuild=new java.util.ArrayList<>();
   for(float[] path:paths)beforeRebuild.add(scene.collideMove(path[0],path[1],path[2],path[3],path[4],.35f));
   scene.buildWalkCollision();
   for(int i=0;i<paths.size();i++){
    float[] path=paths.get(i);
    float[] after=scene.collideMove(path[0],path[1],path[2],path[3],path[4],.35f);
    if(!java.util.Arrays.equals(beforeRebuild.get(i),after))throw new AssertionError("Collision rebuild changed an open door path: "+i);
    rebuildPaths++;
   }
   float[] restoredPose=scene.doorPose(door);
   if(restoredPose.length==0)throw new AssertionError("Door has no pose matrices");
   for(float value:restoredPose)if(!Float.isFinite(value))throw new AssertionError("Nonfinite restored pose");
   if(scene.toggleDoor(door))throw new AssertionError("Expected closing transition");
   long poseDeadline=SystemClock.uptimeMillis()+15000;
   while(java.util.Arrays.equals(restoredPose,scene.doorPose(door))&&SystemClock.uptimeMillis()<poseDeadline)Thread.sleep(20);
   if(java.util.Arrays.equals(restoredPose,scene.doorPose(door)))throw new AssertionError("Closing did not change door pose");
   if(!scene.toggleDoor(door))throw new AssertionError("Expected natural opening transition");
   poseDeadline=SystemClock.uptimeMillis()+15000;
   while(!java.util.Arrays.equals(restoredPose,scene.doorPose(door))&&SystemClock.uptimeMillis()<poseDeadline)Thread.sleep(20);
   if(!java.util.Arrays.equals(restoredPose,scene.doorPose(door)))throw new AssertionError("Natural open pose differs from restored pose");
   poseValues=restoredPose.length;


   for(int i=0;i<3;i++){
    boolean failed=false;
    try{if(i==2)scene.restoreWorld(originalBarrels,new String[]{},new String[]{"NULL","NULL"});else scene.restoreWorld(i==0?new String[]{"99999999999999999999"}:originalBarrels,i==0?new String[]{}:new String[]{"99999999999999999999"});}catch(Exception expected){failed=true;}
    if(!failed||!java.util.Arrays.equals(postPopulation,scene.sectionPopulation("Q__OakValeIntro_PostAttack"))||!java.util.Arrays.equals(originalDoors,scene.openDoors())||!java.util.Arrays.equals(originalBarrels,scene.brokenBarrels()))throw new AssertionError("Partial world restore after invalid input");
    rejected++;
   }
  }
  if(expectPost){
   JSONObject saved=org.slopport.fable.WorldState.capture(scene,(String)field(activity,"LEVEL"));
   for(int i=0;i<3;i++){
    JSONObject invalid=new JSONObject(saved.toString());
    if(i==0)invalid.put("hour","23");
    if(i==1)invalid.put("hour",12.0).put("lighting_theme","UNKNOWN_LIGHTING_THEME").put("open_doors",new JSONArray());
    if(i==2)invalid.put("hour",12.0).put("lighting_theme","ENVIRONMENT_THEME1").put("open_doors",new JSONArray().put("99999999999999999999"));
    boolean failed=false;try{org.slopport.fable.WorldState.restore(scene,invalid,(String)field(activity,"LEVEL"));}catch(Exception expected){failed=true;}
    if(!failed||scene.worldHour()!=23f||!scene.worldLightingTheme().equals("ENVIRONMENT_OV_POSTATTACK")||scene.openDoors().length!=1||scene.brokenBarrelCount()!=1||!java.util.Arrays.equals(postLighting,scene.worldLightSample()))throw new AssertionError("Partial lighting/world restore after invalid input");
    rejected++;
   }
  }
  if(runtimeRestored){
   JSONObject snapshot=org.slopport.fable.WorldState.capture(scene,(String)field(activity,"LEVEL"));String baseline=scene.creatureState().toJson().toString();long revision=scene.runtimeActorRevision();
   for(int bad=0;bad<15;bad++){
    JSONObject invalid=new JSONObject(snapshot.toString());JSONArray rows=invalid.getJSONArray("creature_state");
    if(bad==0)rows.getJSONObject(0).put("uid","UNKNOWN_CREATURE_UID");
    if(bad==1)rows.getJSONObject(1).put("uid",rows.getJSONObject(0).getString("uid"));
    if(bad==2)rows.remove(0);
    if(bad==3)rows.getJSONObject(0).getJSONArray("model").put(0,"NaN");
    if(bad==4){rows.getJSONObject(0).getJSONArray("model").put(15,0);rows.getJSONObject(0).getJSONArray("model_bits").put(15,0);}
    if(bad==5)rows.getJSONObject(0).put("drawable","false");
    if(bad==6)rows.getJSONObject(0).put("limbo",1);
    if(bad==7)for(int i=0;i<rows.length();i++)if(rows.getJSONObject(i).getString("uid").equals(runtimeUid)){JSONArray model=rows.getJSONObject(i).getJSONArray("model");model.put(12,model.getDouble(12)+.125);rows.getJSONObject(i).getJSONArray("model_bits").put(12,Float.floatToRawIntBits((float)model.getDouble(12)));break;}
    if(bad==8)rows.getJSONObject(0).getJSONArray("model_bits").put(0,1);
    if(bad==9)rows.getJSONObject(0).getJSONArray("model_bits").remove(0);
    if(bad==10)rows.getJSONObject(0).getJSONArray("model_bits").put(0,1.5);
    if(bad==11)rows.getJSONObject(0).getJSONArray("model_bits").put(0,"0");
    if(bad==12)rows.getJSONObject(0).getJSONArray("model_bits").put(0,0x7fc00000);
    if(bad==13)rows.getJSONObject(0).getJSONArray("model_bits").put(0,4294967296L);
    if(bad==14)rows.getJSONObject(0).remove("model_bits");
    invalid.put("open_doors",new JSONArray()).put("hour",12.0).put("lighting_theme","ENVIRONMENT_THEME1");
    boolean failed=false;try{org.slopport.fable.WorldState.restore(scene,invalid,(String)field(activity,"LEVEL"));}catch(Exception expected){failed=true;}
    if(!failed||!baseline.equals(scene.creatureState().toJson().toString())||scene.runtimeActorRevision()!=revision||scene.openDoors().length!=1||scene.worldHour()!=23f)throw new AssertionError("Invalid creature snapshot partially committed");invalidCreatureStates++;
   }
  }
  if(runtimeRestored){
   JSONObject snapshot=org.slopport.fable.WorldState.capture(scene,(String)field(activity,"LEVEL"));JSONObject legacy=new JSONObject(snapshot.toString());legacy.put("version",6);legacy.remove("creature_state");
   JSONArray old=legacy.getJSONObject("runtime_actors").getJSONArray("records");for(int i=0;i<old.length();i++)old.getJSONObject(i).remove("model_bits");
   org.slopport.fable.WorldState.restore(scene,legacy,(String)field(activity,"LEVEL"));
   if(!scene.actorDrawableByUid(runtimeUid)||scene.actorLimboByUid(limboUid)||scene.actorDrawableByUid(staticUid)!=true)throw new AssertionError("Legacy v6 drawable/limbo defaults differ");
   org.slopport.fable.WorldState.restore(scene,snapshot,(String)field(activity,"LEVEL"));
   if(scene.actorDrawableByUid(runtimeUid)||!scene.actorLimboByUid(limboUid)||Float.floatToRawIntBits(scene.actorModelByUid(staticUid)[3])!=0x80000000)throw new AssertionError("V7 state not restored after v6 migration");
  }
  int rejectedRuntimeStates=0;
  if(runtimeRestored){
   JSONObject snapshot=org.slopport.fable.WorldState.capture(scene,(String)field(activity,"LEVEL"));
   String baselineRuntime=scene.runtimeActors().toJson().toString();long revision=scene.runtimeActorRevision();
   for(int i=0;i<5;i++){
    JSONObject invalid=new JSONObject(snapshot.toString());JSONArray actors=invalid.getJSONObject("runtime_actors").getJSONArray("records");
    if(i==0)actors.getJSONObject(0).put("source_uid","99999999999999999999");
    if(i==1)actors.getJSONObject(1).put("uid",actors.getJSONObject(0).getString("uid"));
    if(i==2)actors.getJSONObject(0).getJSONArray("model").put(0,"1");
    if(i==3)actors.getJSONObject(0).put("definition","UNKNOWN_CREATURE");
    if(i==4)actors.getJSONObject(0).put("script","NOVI_LiveFather");
    invalid.put("open_doors",new JSONArray()).put("hour",12.0).put("lighting_theme","ENVIRONMENT_THEME1");
    boolean failed=false;try{org.slopport.fable.WorldState.restore(scene,invalid,(String)field(activity,"LEVEL"));}catch(Exception expected){failed=true;}
    if(!failed||!baselineRuntime.equals(scene.runtimeActors().toJson().toString())||scene.runtimeActorRevision()!=revision||scene.openDoors().length!=1||scene.worldHour()!=23f||!scene.worldLightingTheme().equals("ENVIRONMENT_OV_POSTATTACK"))throw new AssertionError("Partial restore after invalid runtime state");
    rejectedRuntimeStates++;
   }
   int next=scene.spawnLoadedCreature("CREATURE_YOUNG_SISTER","MK_OIF_THERESA","NEXT_RUNTIME","NULL");
   JSONArray expanded=scene.runtimeActors().toJson().getJSONArray("records");
   if(!expanded.getJSONObject(2).getString("uid").equals("runtime:3"))throw new AssertionError("Runtime sequence reused an ID after restart");
   org.slopport.fable.WorldState.restore(scene,snapshot,(String)field(activity,"LEVEL"));
   if(scene.runtimeActors().toJson().getJSONArray("records").length()!=2||!scene.runtimeActors().toJson().getString("sequence").equals("3"))throw new AssertionError("Runtime snapshot removal/monotonic sequence differs");
   String uid="runtime:1";int before=scene.actorIndexByUid(uid);float[] position=scene.actorPositionByUid(uid);
   final boolean[] resourcePresent={true};final String[] worldTarget={null};final String boundUid=uid;
   org.slopport.fable.CutsceneActors<String> actorBindings=new org.slopport.fable.CutsceneActors<>(new org.slopport.fable.CutsceneActors.Host<String>(){
    public String hero(){return "HERO";}public String world(String query){return worldTarget[0];}
   });
   actorBindings.bind("Theresa",new org.slopport.fable.CutsceneActors.Resource<String>(){
    public boolean available(){return resourcePresent[0];}public String actor(){return boundUid;}
   });
   actorBindings.registerActor("NOVI_Theresa");
   if(!uid.equals(actorBindings.resolve("Theresa"))||actorBindings.resolve("NOVI_Theresa")!=null)throw new AssertionError("Registration changed alias binding");

   if(before<0||!uid.equals(scene.actorUid(before)))throw new AssertionError("UID lookup differs");
   JSONObject reordered=new JSONObject(snapshot.toString());JSONArray records=reordered.getJSONObject("runtime_actors").getJSONArray("records");
   reordered.getJSONObject("runtime_actors").put("records",new JSONArray().put(records.getJSONObject(1)).put(records.getJSONObject(0)));
   org.slopport.fable.WorldState.restore(scene,reordered,(String)field(activity,"LEVEL"));
   int transientIndex=scene.actorIndexByUid(uid);
   if(transientIndex==before||!java.util.Arrays.equals(position,scene.actorPositionByUid(uid)))throw new AssertionError("UID failed after reorder");
   long uidRevision=scene.runtimeActorRevision();scene.setActorHiddenByUid(uid,true);
   if(scene.actorActiveByUid(uid)||scene.runtimeActorRevision()==uidRevision)throw new AssertionError("UID hide failed");
   if(!uid.equals(actorBindings.resolve("Theresa"))||!java.util.Arrays.equals(position,scene.actorPositionByUid(actorBindings.resolve("Theresa"))))throw new AssertionError("Hidden actor lost its resource binding");
   scene.setActorHiddenByUid(uid,false);
   if(!scene.actorActiveByUid(uid)||scene.actorIndexByUid("runtime:2")<0)throw new AssertionError("UID visibility/hidden identity differs");
   JSONObject removed=new JSONObject(reordered.toString());removed.getJSONObject("runtime_actors").put("records",new JSONArray().put(records.getJSONObject(1)));
   JSONArray full=removed.getJSONArray("creature_state"),kept=new JSONArray();for(int i=0;i<full.length();i++)if(!full.getJSONObject(i).getString("uid").equals(uid))kept.put(full.getJSONObject(i));removed.put("creature_state",kept);
   org.slopport.fable.WorldState.restore(scene,removed,(String)field(activity,"LEVEL"));
   int replacement=scene.spawnLoadedCreature("CREATURE_YOUNG_SISTER","MK_OIF_THERESA","Theresa","NULL");
   if(replacement!=transientIndex||!scene.actorUid(replacement).equals("runtime:4")||scene.actorIndexByUid(uid)!=-1||scene.actorActiveByUid(uid))throw new AssertionError("Removed UID retargeted to replacement");
   boolean missingPosition=false,missingHide=false;
   try{scene.actorPositionByUid(uid);}catch(IllegalStateException expected){missingPosition=true;}
   try{scene.setActorHiddenByUid(uid,true);}catch(IllegalStateException expected){missingHide=true;}
   if(!missingPosition||!missingHide||!scene.actorActiveByUid("runtime:4"))throw new AssertionError("Absent UID mutated replacement");
   resourcePresent[0]=false;worldTarget[0]="runtime:4";
   if(!"runtime:4".equals(actorBindings.resolve("Theresa")))throw new AssertionError("Unavailable resource omitted explicit world fallback");
   for(String invalidUid:new String[]{null,"",new String(new char[257]).replace('\0','x')}){boolean invalidRejected=false;try{scene.actorIndexByUid(invalidUid);}catch(RuntimeException expected){invalidRejected=true;}if(!invalidRejected)throw new AssertionError("Invalid UID accepted");}
   org.slopport.fable.WorldState.restore(scene,snapshot,(String)field(activity,"LEVEL"));
   if(!scene.actorActiveByUid(uid)||!java.util.Arrays.equals(position,scene.actorPositionByUid(uid))||!scene.runtimeActors().toJson().getString("sequence").equals("4"))throw new AssertionError("UID failed after restoration");
   resourcePresent[0]=true;
   if(!uid.equals(actorBindings.resolve("Theresa"))||!java.util.Arrays.equals(position,scene.actorPositionByUid(actorBindings.resolve("Theresa"))))throw new AssertionError("Binding failed after world restoration");

  }
  result.putString("report",new JSONObject().put("status","pass").put("phase",phase).put("pid",android.os.Process.myPid()).put("broken_barrels",scene.brokenBarrelCount()).put("open_doors",scene.openDoors().length).put("atomic_rejections",rejected).put("collision_changed_paths",collisionChanges).put("matching_pose_values",poseValues).put("collision_rebuild_matching_paths",rebuildPaths).put("section_selection",true).put("post_static_instances",postPopulation[0]).put("post_static_visible",postPopulation[1]).put("post_static_collision_triangles",postPopulation[2]).put("pre_static_visible",prePopulation[1]).put("post_attack_phase_restored",expectPost).put("legacy_v3_world_sections",expectPost).put("hour",scene.worldHour()).put("lighting_theme",scene.worldLightingTheme()).put("lighting_sample_values",postLighting.length).put("lighting_restored",expectPost).put("outro_marker_world",new JSONArray(outro)).put("marker_original_radius_cases",markerOffsets.length).put("legacy_intro_section_repaired",true).put("outro_scene_loaded",true).put("runtime_creature_created",true).put("invalid_creations_rejected",rejectedCreates).put("runtime_population_restored",runtimeRestored).put("runtime_matrix_values",runtimeMatrixValues).put("physics_values",physicsValues).put("creature_matrix_values",creatureMatrixValues).put("invalid_creature_states",invalidCreatureStates).put("drawable_limbo_separated",true).put("invalid_direct_models",4).put("signed_zero_restored",runtimeRestored).put("legacy_v6_actor_migration",runtimeRestored).put("invalid_runtime_states",rejectedRuntimeStates).put("uid_rebound_after_reorder",expectPost).put("removed_uid_not_retargeted",expectPost).put("uid_binding_context",expectPost).toString());finish(-1,result);
 }catch(Throwable error){result.putString("failure",error.toString());finish(0,result);}}
}
