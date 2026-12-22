package org.slopport.fable.tests;

import android.app.Instrumentation;
import android.app.Activity;
import android.content.Intent;
import android.net.Uri;
import android.os.Bundle;
import android.os.ParcelFileDescriptor;
import java.io.File;
import java.io.FileOutputStream;
import java.lang.reflect.Field;
import java.lang.reflect.Method;
import java.nio.ByteBuffer;
import java.nio.ByteOrder;
import java.util.Arrays;
import org.json.JSONObject;

/** Separate test APK; invokes the production JNI entry point, never Java fallback. */
public final class NativeChecks extends Instrumentation {
 private Method inspect;
 private int checks;
 private void require(boolean condition, String name) {
  if (!condition) throw new AssertionError(name);
  checks++;
 }
 private String read(File file) throws Exception {
  try (ParcelFileDescriptor fd=ParcelFileDescriptor.open(file,ParcelFileDescriptor.MODE_READ_ONLY)) {
   String result=(String)inspect.invoke(null,fd.getFd());
   require(android.system.Os.fstat(fd.getFileDescriptor()).st_size==file.length(),"JNI preserves caller descriptor");
   return result;
  }
 }
 private static byte[] fixture() {
  ByteBuffer b=ByteBuffer.allocate(107).order(ByteOrder.LITTLE_ENDIAN);
  b.put(new byte[]{'B','I','G','B'}).putInt(100).putInt(72).putInt(35);
  b.putInt(1).putInt(0).putInt(1);
  b.putInt(42).putInt(7).putInt(0).putInt(0).putInt(16).putInt(0);
  b.putInt(4).put(new byte[]{'G','U','I',0}).putInt(0).putInt(0).putInt(0);
  b.putInt(1).put(new byte[]{'G','B','A','N','K','_','T','E','S','T',0});
  b.putInt(122).putInt(1).putInt(16).putInt(56).putInt(1);
  return Arrays.copyOf(b.array(),b.position());
 }
 private void write(File file, byte[] bytes) throws Exception {
  try(FileOutputStream out=new FileOutputStream(file)){out.write(bytes);}
 }
 private void awaitNativeDraw(Activity screen,String expectedTexture)throws Exception {
  Field rendererField=screen.getClass().getDeclaredField("renderer");rendererField.setAccessible(true);
  Object renderer=rendererField.get(screen);
  Field draws=renderer.getClass().getDeclaredField("completedDraws");draws.setAccessible(true);
  long deadline=android.os.SystemClock.uptimeMillis()+10000;
  while(draws.getInt(renderer)==0&&android.os.SystemClock.uptimeMillis()<deadline)Thread.sleep(20);
  require(draws.getInt(renderer)>0,"Native preview GL draw completed");
  Field pending=renderer.getClass().getDeclaredField("pending");pending.setAccessible(true);
  Object pixels=pending.get(renderer);require(pixels!=null,"Native preview pixels exist");
  Field label=pixels.getClass().getDeclaredField("label");label.setAccessible(true);
  require(((String)label.get(pixels)).contains("C++ / OpenGL ES 2"),"Native preview backend");
  require(((String)label.get(pixels)).startsWith(expectedTexture+"\n"),"Requested native texture rendered");
 }
 private void preview(File retail,String texture)throws Exception {
  Activity screen=startActivitySync(new Intent().setClassName(getTargetContext(),"org.slopport.fable.TextureActivity").setData(Uri.fromFile(retail)).putExtra("entry",texture).addFlags(Intent.FLAG_ACTIVITY_NEW_TASK));
  try {
   awaitNativeDraw(screen,texture);
   ActivityMonitor monitor=addMonitor("org.slopport.fable.TextureActivity",null,false);
   final Activity previous=screen;
   try {
    runOnMainSync(()->previous.recreate());
    Activity recreated=waitForMonitorWithTimeout(monitor,10000);
    require(recreated!=null&&recreated!=previous,"Preview Activity recreated");
    if(recreated!=null){screen=recreated;awaitNativeDraw(screen,texture);}
   } finally {removeMonitor(monitor);}
  } finally {final Activity last=screen;runOnMainSync(()->last.finish());waitForIdleSync();}
 }
 @Override public void onCreate(Bundle arguments) { super.onCreate(arguments); start(); }
 @Override public void onStart() {
  Bundle result=new Bundle(); File temporary=null;
  try {
   Class<?> activity=Class.forName("org.slopport.fable.MainActivity",true,getTargetContext().getClassLoader());
   Field loaded=activity.getDeclaredField("NATIVE"); loaded.setAccessible(true);
   require(loaded.getBoolean(null),"Native library loaded");
   inspect=activity.getDeclaredMethod("inspectBank",int.class); inspect.setAccessible(true);
   temporary=File.createTempFile("native-bigb-",".tmp",getTargetContext().getCacheDir());
   byte[] valid=fixture(); write(temporary,valid);
   require(read(temporary).endsWith("PASS: 1 entries validated"),"Synthetic archive");
   for(int length:new int[]{0,15,20,valid.length-1}) {
    write(temporary,Arrays.copyOf(valid,length));
    require(read(temporary).startsWith("FAIL:"),"Reject truncation "+length);
   }
   byte[] wrong=valid.clone(); wrong[0]='X'; write(temporary,wrong);
   require(read(temporary).startsWith("FAIL:"),"Reject wrong magic");
   byte[] outside=valid.clone(); Arrays.fill(outside,8,12,(byte)255); write(temporary,outside);
   require(read(temporary).startsWith("FAIL:"),"Reject invalid footer");
   File retail=new File(getTargetContext().getExternalFilesDir(null),"Fable/data/graphics/pc/frontend.big");
   require(retail.isFile(),"User supplied frontend.big exists");
   for(int i=0;i<3;i++) require(read(retail).endsWith("PASS: 394 entries validated"),"Retail JNI pass "+i);
   for(int i=0;i<2;i++) {
    Activity screen=startActivitySync(new Intent().setClassName(getTargetContext(),"org.slopport.fable.MainActivity").addFlags(Intent.FLAG_ACTIVITY_NEW_TASK));
    runOnMainSync(()->screen.finish());
    waitForIdleSync();
    require(read(retail).endsWith("PASS: 394 entries validated"),"JNI after activity close "+i);
   }
   JSONObject report=new JSONObject();
   report.put("schema",1).put("status","pass");
   report.put("model",android.os.Build.MODEL).put("api",android.os.Build.VERSION.SDK_INT);
   report.put("process_64_bit",android.os.Process.is64Bit());
   report.put("retail_entries",394).put("retail_repetitions",3);
   report.put("activity_open_close_cycles",2);
   report.put("textures",new NativeTextureChecks().run(retail,temporary,getContext().getAssets().open("lzo-vectors.bin")));
   File world=new File(getTargetContext().getExternalFilesDir(null),"Fable/data/Levels/FinalAlbion.wad");
   report.put("world",new NativeWorldChecks().run(world,temporary,getContext().getAssets().open("world-expected.json")));
   report.put("placements",new NativePlacementChecks().run(world,getContext().getAssets().open("placements-expected.json"),new File(getTargetContext().getExternalFilesDir(null),"checks/placements-windows.bin"),new File(getTargetContext().getExternalFilesDir(null),"checks/world-layout-source.wld"),temporary.getParentFile()));
   report.put("levels",new NativeLevelChecks().run(world,getContext().getAssets().open("level-expected.json")));
   report.put("terrain",new NativeTerrainChecks().run(world,getContext().getAssets().open("terrain-expected.json")));
   File graphics=new File(getTargetContext().getExternalFilesDir(null),"Fable/data/graphics/graphics.big");
   report.put("meshes",new NativeMeshChecks().run(graphics,getContext().getAssets().open("mesh-expected.json"),getContext().getAssets().open("mesh-fixture.bin"),getContext().getAssets().open("mesh-tangent-fixture.bin")));
   report.put("definitions",new NativeDefinitionChecks().run(this,new File(getTargetContext().getExternalFilesDir(null),"Fable/data/CompiledDefs"),temporary.getParentFile()));
   report.put("father_rule",new NativeQuestChecks().run(getContext().getAssets().open("father-windows.tsv")));
   report.put("father_replay",new NativeReplayChecks().run(getContext().getAssets().open("father-replays.json")));
   report.put("simulation",new NativeSimulationChecks().run());
   report.put("simulation_screen",new SimulationScreenChecks().run(this));
   report.put("metrics_lifecycle",new MetricsLifecycleChecks().run(this,retail));
   report.put("placed_scene",new NativePlacedSceneChecks().run(this));
   report.put("placed_map_scene",new NativePlacedSceneChecks().runComposed(this));
   report.put("placed_batch_scene",new NativePlacedSceneChecks().runBatch(this));
   report.put("placed_population_scene",new NativePlacedSceneChecks().runPopulation(this));
   report.put("native_scene",new NativeSceneChecks().run(this));
   report.put("terrain_scene",new NativeSceneChecks().runTerrain(this));
   report.put("mesh_scene",new NativeSceneChecks().runMesh(this));
   JSONObject textured=new NativeSceneChecks().runTextured(this);report.put("textured_scene",textured);
   report.put("window_scene",new NativeSceneChecks().runWindow(this));
   report.put("cutout_scene",new NativeSceneChecks().runCutout(this));
   report.put("reflection_scene",new NativeSceneChecks().runReflection(this));
   require(!textured.getJSONObject("image").getString("rgba_crc32").equals(report.getJSONObject("mesh_scene").getJSONObject("image").getString("rgba_crc32")),"Textured render differs from geometry preview");
   preview(retail,"FRONTEND_BACKDROP_01");
   for(String texture:new String[]{"UI_SCREEN_FILTER_SPRITE_FE","HUD_TEXTBOX_BACK_FE","UI_TABLE_BACK_SPRITE_FE","UI_TABLE_BACK_SPRITE_FOR_DIALOG_FE"})preview(retail,texture);
   report.put("checks",checks).put("native_preview_draw",true).put("native_preview_recreation",true);
   report.put("lzo_preview_draws",4).put("lzo_preview_recreations",4);
   report.put("scope","Production JNI BIGB/GBANK and BGRA/DXT decode; not gameplay");
   result.putString("report",report.toString());
   finish(-1,result);
  } catch(Throwable error) {
   result.putString("failure",error.toString()); finish(0,result);
  } finally {if(temporary!=null)temporary.delete();}
 }
}
