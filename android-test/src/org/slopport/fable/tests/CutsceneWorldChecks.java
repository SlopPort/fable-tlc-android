package org.slopport.fable.tests;
import android.app.*;
import android.content.Intent;
import android.os.*;
import java.io.*;
import java.lang.reflect.Field;
import java.util.*;
import org.json.*;
import org.slopport.fable.*;

public final class CutsceneWorldChecks extends Instrumentation {
 private String phase;
 private static Object field(Object o,String n)throws Exception{Field f=o.getClass().getDeclaredField(n);f.setAccessible(true);return f.get(o);}
 private static void check(boolean yes,String message){if(!yes)throw new AssertionError(message);}
 @Override public void onCreate(Bundle args){super.onCreate(args);phase=args.getString("phase");start();}
 private static void drain(CutsceneCommandStream s)throws Exception{for(int i=0;i<32;i++){CutsceneCommandStream.State state=s.advance();check(state!=CutsceneCommandStream.State.BLOCKED,"Unexpected world command block");if(state==CutsceneCommandStream.State.DONE)return;}throw new AssertionError("Unbounded world commands");}
 @Override public void onStart(){Bundle result=new Bundle();Activity activity=null;try{
  File dir=new File(getTargetContext().getCacheDir(),"cutscene-commands-probe");
  if("cleanup".equals(phase)){
   for(String n:new String[]{"slot0.json","slot0.json.bak","slot0.json.tmp"}){File f=new File(dir,n);if(f.exists()&&!f.delete())throw new IOException("Probe cleanup failed");}
   if(dir.exists()&&!dir.delete())throw new IOException("Probe directory not empty");
   result.putString("report",new JSONObject().put("status","pass").put("phase",phase).toString());finish(-1,result);return;
  }
  check("run".equals(phase)&&!dir.exists(),"Invalid phase or existing probe");
  activity=startActivitySync(new Intent().setClassName("org.slopport.fable","org.slopport.fable.WalkActivity").addFlags(Intent.FLAG_ACTIVITY_NEW_TASK).putExtra("cutscene_commands_probe",true));
  long deadline=SystemClock.uptimeMillis()+180000;
  while(!(Boolean)field(activity,"ready")){Object error=field(activity,"failure");if(error!=null)throw new AssertionError(error.toString());check(SystemClock.uptimeMillis()<deadline,"Walk load timeout");Thread.sleep(100);}
  NativeScene scene=(NativeScene)field(activity,"scene");
  int loadedThingChecks=LoadedThingChecks.run(scene);
  int creaturePlacementChecks=CreaturePlacementChecks.run(scene);
  int cameraCommonChecks=CameraCommonChecks.run(getContext());
  int[] terrainWaterChecks=TerrainWaterChecks.run(getContext(),scene);
  int terrainSurfaceChecks=TerrainSurfaceChecks.run(getContext());
  int[] terrainBoundaryChecks=TerrainBoundaryChecks.run(getContext(),scene);
  int[] terrainFlagsChecks=TerrainFlagsChecks.run(getContext(),scene);
  int terrainMarchChecks=TerrainMarchChecks.run(getContext());
  int[] terrainNormalChecks=TerrainNormalChecks.run(getContext(),scene);
  int[] terrainHeightChecks=TerrainHeightChecks.run(getContext(),scene);
  int cameraWorldChecks=CameraWorldChecks.run(getContext());
  int cameraObstacleChecks=CameraObstacleChecks.run(getContext());
  int cameraCharacterChecks=CameraCharacterChecks.run(getContext());
  int cameraHeroChecks=CameraHeroChecks.run(getContext());
  int cameraInstallChecks=CameraInstallChecks.run(getContext());
  int cameraRollChecks=CameraRollChecks.run(getContext());
  int cameraViewChecks=CameraViewChecks.run(getContext());
  int cameraConfigChecks=CameraConfigChecks.run(getContext());
  int[] cameraControllerChecks=CameraControllerChecks.run(getContext());
  int cameraPoseChecks=CameraPoseChecks.run(getContext());
  int cameraMathChecks=CameraMathChecks.run(getContext());
  int[] cameraSourceChecks=ScriptedCameraPointChecks.run(scene,getContext());
  CutsceneActors<String> actors=new CutsceneActors<>(new CutsceneActors.Host<String>(){public String hero(){return "own hero";}public String world(String name){return "own world";}});
  LoadedCutsceneCommands commands=new LoadedCutsceneCommands(scene,actors);
  CutscenePump.Host host=new CutscenePump.Host(){public void scriptFrame(){throw new AssertionError("Unexpected script pump");}public void sound(int tc){throw new AssertionError("Unexpected sound pump");}public boolean skipped(){throw new AssertionError("Unexpected skip check");}};
  NativeCutscene outro=(NativeCutscene)field(activity,"outroScene");
  int loadedExtrasCount=LoadedExtrasWorldChecks.run(scene,outro);
  try(CutsceneCommandStream stream=new CutsceneCommandStream(outro.commands[NativeCutscene.MACRO],host,commands)){
   check(stream.advance()==CutsceneCommandStream.State.READY,"RegisterActor not accepted");
   for(int i=0;i<16;i++){if(stream.advance()==CutsceneCommandStream.State.BLOCKED)break;}
   check(stream.lineIndex()==2&&stream.groupIndex()==3&&!stream.cameraPauseEnabled(),"Actual scene bypassed unimplemented FadeOut host");
   check(Arrays.equals(actors.registeredNames(),new String[]{"NOVI_Theresa"}),"Actual registration differs");
  }
  try(CutsceneCommandStream stream=new CutsceneCommandStream(new String[]{"RegisterActor","RegisterActor ownActor","RegisterActor ownActor"},host,commands)){drain(stream);check(actors.registeredNames().length==2,"Empty or duplicate registration differs");}
  CutsceneScreenFade realFade=(CutsceneScreenFade)field(activity,"cutsceneFade");
  final int[] partialPumps=new int[2];CutscenePump.Host partialHost=new CutscenePump.Host(){public void scriptFrame(){partialPumps[0]++;}public void sound(int tc){partialPumps[1]++;}public boolean skipped(){return false;}};
  try(CutsceneCommandStream stream=new CutsceneCommandStream(outro.commands[NativeCutscene.MACRO],partialHost,(line,group,verb,fields)->realFade.execute(line,group,verb,fields)||commands.execute(line,group,verb,fields))){
   for(int i=0;i<80;i++){if(stream.advance()==CutsceneCommandStream.State.BLOCKED)break;}
   check(stream.lineIndex()==5&&stream.groupIndex()==0&&!stream.cameraPauseEnabled(),"Actual prefix bypassed RemoveExtras");
   check(partialPumps[0]==9&&partialPumps[1]==9,"Actual GamePause logical pump count differs");
  }
  deadline=SystemClock.uptimeMillis()+10000;while(realFade.coverage()!=1){check(SystemClock.uptimeMillis()<deadline,"Rendered fade-out timeout");Thread.sleep(20);}
  CutsceneFadeView overlay=(CutsceneFadeView)field(activity,"cutsceneFadeView");final int[] fadePixels=new int[2];
  runOnMainSync(()->{android.graphics.Bitmap b=android.graphics.Bitmap.createBitmap(8,8,android.graphics.Bitmap.Config.ARGB_8888);b.eraseColor(android.graphics.Color.GREEN);overlay.draw(new android.graphics.Canvas(b));fadePixels[0]=b.getPixel(3,3);b.recycle();});
  String fadeInLine=null;try(NativeCutsceneLexer lexer=new NativeCutsceneLexer()){for(String line:outro.commands[NativeCutscene.MACRO])if(lexer.parse(line)[1].startsWith("FadeIn")){fadeInLine=line;break;}}
  check(fadeInLine!=null,"Missing actual FadeIn line");try(CutsceneCommandStream stream=new CutsceneCommandStream(new String[]{fadeInLine},host,realFade)){drain(stream);}
  deadline=SystemClock.uptimeMillis()+10000;while(realFade.active()){check(SystemClock.uptimeMillis()<deadline,"Rendered fade-in timeout");Thread.sleep(20);}
  runOnMainSync(()->{android.graphics.Bitmap b=android.graphics.Bitmap.createBitmap(8,8,android.graphics.Bitmap.Config.ARGB_8888);b.eraseColor(android.graphics.Color.GREEN);overlay.draw(new android.graphics.Canvas(b));fadePixels[1]=b.getPixel(3,3);b.recycle();});
  check(fadePixels[0]==android.graphics.Color.BLACK&&fadePixels[1]==android.graphics.Color.GREEN,"Actual fade overlay pixels differ");
  int door=-1;
  HashMap<String,Integer> counts=new HashMap<>();
  for(int i=0;i<4096;i++){String candidate;try{candidate=scene.actorScript(i);}catch(RuntimeException end){break;}if(scene.actorActive(i))counts.put(candidate,counts.containsKey(candidate)?counts.get(candidate)+1:1);}
  for(int i=0;i<4096;i++){
   String candidate;try{candidate=scene.actorScript(i);}catch(RuntimeException end){break;}
   if(!candidate.equals("NOVI_BlockingGate")||!scene.actorActive(i)||counts.get(candidate)!=1||!scene.actorName(i).contains("DOOR"))continue;
   try{if(scene.doorPose(i).length>0){door=i;break;}}catch(RuntimeException notDoor){}
  }
  check(door>=0,"Missing named loaded door");
  String script=scene.actorScript(door),uid=scene.actorUid(door);check(!script.isEmpty()&&!script.contains("'"),"Missing named door");
  check(scene.setLoadedDoorOpen(script,false),"Cannot close actual gate");Thread.sleep(3000);float[] closedPose=scene.doorPose(door);
  try(CutsceneCommandStream stream=new CutsceneCommandStream(new String[]{outro.commands[NativeCutscene.MACRO][4]},host,commands)){drain(stream);}
  check(Arrays.asList(scene.openDoors()).contains(uid),"Actual SetDoorOpen did not open blocking gate");Thread.sleep(3000);
  float[] openPose=scene.doorPose(door);check(closedPose.length==openPose.length&&!Arrays.equals(closedPose,openPose),"Actual gate animation did not change pose");for(float v:openPose)check(Float.isFinite(v),"Nonfinite gate pose");
  ByteArrayOutputStream bytes=new ByteArrayOutputStream();try(InputStream in=getContext().getAssets().open("cutscene-door-expected.json")){byte[] b=new byte[4096];int n;while((n=in.read(b))!=-1)bytes.write(b,0,n);}
  JSONArray references=new JSONObject(new String(bytes.toByteArray(),"UTF-8")).getJSONArray("cases");int cases=0;
  for(int r=0;r<references.length();r++){
   JSONObject reference=references.getJSONObject(r);if(!reference.getString("name").equals("OwnDoor")||reference.getInt("kind")!=2)continue;
   String token=reference.isNull("token")?null:reference.getString("token");boolean initial=reference.getBoolean("initial");
   check(scene.setLoadedDoorOpen(script,initial),"Cannot initialize door");
   String line="SetDoorOpen '"+script+"'"+(token==null?"":",'"+token+"'");
   try(CutsceneCommandStream stream=new CutsceneCommandStream(new String[]{line,line},host,commands)){drain(stream);}
   check(Arrays.asList(scene.openDoors()).contains(uid)==reference.getBoolean("open"),"Original explicit desired state differs");cases++;
  }
  check(scene.setLoadedDoorOpen(script,false),"Close failed");float[] position=scene.actorPosition(door);ArrayList<float[]> paths=new ArrayList<>(),closed=new ArrayList<>();
  for(int z=-1;z<=1;z++)for(int x=-4;x<=4;x++)for(int y=-4;y<=4;y++){float ax=position[0]+x*.5f,ay=position[1]+y*.5f,feet=position[2]+z*.5f;float[] p={ax,ay,feet,ax+.15f,ay+.15f};paths.add(p);closed.add(scene.collideMove(p[0],p[1],p[2],p[3],p[4],.35f));}
  check(scene.setLoadedDoorOpen(script,true),"Open failed");int changed=0;
  for(int i=0;i<paths.size();i++){float[] p=paths.get(i);if(!Arrays.equals(closed.get(i),scene.collideMove(p[0],p[1],p[2],p[3],p[4],.35f)))changed++;}check(changed>0,"Door collision did not change");
  scene.buildWalkCollision();for(float[] p:paths)check(scene.collideMove(p[0],p[1],p[2],p[3],p[4],.35f).length==2,"Invalid rebuilt collision");
  scene.setLoadedDoorOpen(script,false);for(int i=0;i<paths.size();i++){float[] p=paths.get(i);check(Arrays.equals(closed.get(i),scene.collideMove(p[0],p[1],p[2],p[3],p[4],.35f)),"Closing did not restore collision");}
  try(CutsceneCommandStream stream=new CutsceneCommandStream(new String[]{"SetDoorOpen OwnMissingDoor,TRUE"},host,commands)){for(int i=0;i<3;i++)stream.advance();check(stream.advance()==CutsceneCommandStream.State.BLOCKED&&stream.lineIndex()==0,"Missing door silently accepted");}
  try(CutsceneCommandStream stream=new CutsceneCommandStream(new String[]{"SetDoorOpen"},host,commands)){drain(stream);}
  result.putString("report",new JSONObject().put("status","pass").put("phase",phase).put("creature_placement_checks",creaturePlacementChecks).put("loaded_thing_checks",loadedThingChecks).put("loaded_extras_count",loadedExtrasCount).put("loaded_extras_macro5",true).put("macro5_complete",true).put("remove_live_blocked",true).put("camera_character_observations",cameraCharacterChecks).put("camera_obstacle_observations",cameraObstacleChecks).put("camera_world_observations",cameraWorldChecks).put("terrain_height_observations",terrainHeightChecks[0]).put("terrain_height_retail_checks",terrainHeightChecks[1]).put("terrain_normal_observations",terrainNormalChecks[0]).put("terrain_normal_retail_checks",terrainNormalChecks[1]).put("terrain_normal_missing_checks",terrainNormalChecks[2]).put("terrain_march_observations",terrainMarchChecks).put("terrain_flags_observations",terrainFlagsChecks[0]).put("terrain_flags_retail_checks",terrainFlagsChecks[1]).put("terrain_flags_missing_checks",terrainFlagsChecks[2]).put("terrain_water_observations",terrainWaterChecks[0]).put("terrain_water_retail_checks",terrainWaterChecks[1]).put("terrain_water_retail_nonzero",terrainWaterChecks[2]).put("terrain_water_missing_checks",terrainWaterChecks[3]).put("terrain_surface_observations",terrainSurfaceChecks).put("terrain_boundary_observations",terrainBoundaryChecks[0]).put("terrain_boundary_retail_checks",terrainBoundaryChecks[1]).put("terrain_boundary_retail_hits",terrainBoundaryChecks[2]).put("terrain_boundary_invalid_checks",terrainBoundaryChecks[3]).put("camera_common_observations",cameraCommonChecks).put("camera_hero_observations",cameraHeroChecks).put("camera_install_observations",cameraInstallChecks).put("camera_roll_observations",cameraRollChecks).put("camera_view_observations",cameraViewChecks).put("camera_config_observations",cameraConfigChecks).put("camera_controller_observations",cameraControllerChecks[0]).put("camera_reset_observations",cameraControllerChecks[1]).put("camera_pose_observations",cameraPoseChecks).put("camera_math_observations",cameraMathChecks).put("camera_source_points",cameraSourceChecks[0]).put("camera_source_values",cameraSourceChecks[1]).put("camera_parser_rejections",cameraSourceChecks[2]).put("reference_state_cases",cases).put("collision_paths",paths.size()).put("changed_paths",changed).put("actual_registration",true).put("actual_fade_lines",true).put("partial_scene_pumps",partialPumps[0]).put("actual_gate_command",true).put("gate_pose_changed",true).put("missing_target_blocked",true).put("process_64_bit",android.os.Process.is64Bit()).toString());finish(-1,result);
 }catch(Throwable failure){result.putString("failure",failure.toString());finish(0,result);}finally{if(activity!=null){final Activity a=activity;runOnMainSync(()->a.finish());}}}
}
