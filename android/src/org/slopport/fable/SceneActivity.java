package org.slopport.fable;
import android.app.Activity;
import android.os.Bundle;
import android.opengl.GLSurfaceView;
import android.view.Choreographer;
import android.widget.*;
import javax.microedition.khronos.egl.EGLConfig;
import javax.microedition.khronos.opengles.GL10;

/** Synthetic native GL geometry, not retail world rendering. */
public final class SceneActivity extends Activity implements Choreographer.FrameCallback {
 private GLSurfaceView surface;
 private Renderer renderer;
 private boolean running;
 private long nextFrame;
 private int fps=30;
 private TextView status;
 private volatile String failure;
 private boolean terrainAnnounced;
 private final java.util.concurrent.ExecutorService worker=java.util.concurrent.Executors.newSingleThreadExecutor();
 public org.json.JSONObject metricsSnapshot()throws org.json.JSONException{
  org.json.JSONObject result=renderer.metrics.snapshot().put("selected_fps",fps).put("buffer_width",640).put("buffer_height",360).put("work_kind","native_GL_CPU_submission");
  double[] state=renderer.lastState;if(state!=null)result.put("native_state",new org.json.JSONArray(state));return result;
 }
 @Override public void onCreate(Bundle saved){
  super.onCreate(saved);LinearLayout layout=new LinearLayout(this);layout.setOrientation(1);layout.setPadding(12,12,12,12);
  TextView title=new TextView(this);title.setText("Scena testowa C++ / OpenGL ES 2");title.setTextSize(23);layout.addView(title);
  status=new TextView(this);status.setText("Sześcian i podłoże / 640×360\nGeometria testowa, bez świata Fable.");layout.addView(status);
  renderer=new Renderer();LinearLayout controls=new LinearLayout(this);
  for(int rate:new int[]{30,60}){Button button=new Button(this);button.setText(rate+" FPS");button.setOnClickListener(v->{fps=rate;nextFrame=0;renderer.metrics=new RuntimeMetrics();});controls.addView(button);}
  Button motion=new Button(this);motion.setText("Zatrzymaj ruch");motion.setOnClickListener(v->{renderer.animated=!renderer.animated;motion.setText(renderer.animated?"Zatrzymaj ruch":"Wznów ruch");});if(!getIntent().getBooleanExtra("terrain",false)&&!getIntent().getBooleanExtra("mesh",false))controls.addView(motion);else renderer.animated=false;layout.addView(controls);
  surface=new GLSurfaceView(this){@Override protected void onMeasure(int width,int height){int w=MeasureSpec.getSize(width),h=w*360/640;if(MeasureSpec.getMode(height)!=MeasureSpec.UNSPECIFIED)h=Math.min(h,MeasureSpec.getSize(height));setMeasuredDimension(w,h);}};
  surface.setEGLContextClientVersion(2);surface.setEGLConfigChooser(8,8,8,8,16,0);surface.setPreserveEGLContextOnPause(false);surface.getHolder().setFixedSize(640,360);
  surface.setRenderer(renderer);surface.setRenderMode(GLSurfaceView.RENDERMODE_WHEN_DIRTY);layout.addView(surface,new LinearLayout.LayoutParams(-1,0,1));setContentView(layout);
  if(getIntent().getBooleanExtra("terrain",false)){
   status.setText("Wczytywanie terenu ogrodu Oakvale…\nWysokości z LEV; kolory poglądowe, bez obiektów i materiałów gry.");
   worker.execute(()->{try(android.os.ParcelFileDescriptor fd=android.os.ParcelFileDescriptor.open(new java.io.File(getExternalFilesDir(null),"Fable/data/Levels/FinalAlbion.wad"),android.os.ParcelFileDescriptor.MODE_READ_ONLY)){
    byte[] bytes=NativeWorldBank.read(fd.getFd(),"Data/Levels/FinalAlbion/StartOakvaleMemorialGarden.lev");surface.queueEvent(()->{try{renderer.scene.loadTerrain(bytes);}catch(RuntimeException e){failure=e.toString();}});surface.requestRender();
   }catch(Exception e){failure=e.toString();}});
  }
  if(getIntent().getBooleanExtra("mesh",false)){
   status.setText("Wczytywanie modelu z graphics.big…");
   worker.execute(()->{try(android.os.ParcelFileDescriptor fd=android.os.ParcelFileDescriptor.open(new java.io.File(getExternalFilesDir(null),"Fable/data/graphics/graphics.big"),android.os.ParcelFileDescriptor.MODE_READ_ONLY)){
    renderer.scene.loadMesh(fd.getFd(),getIntent().getBooleanExtra("reflection",false)?"MESH_TG_REDCOIN_01":getIntent().getBooleanExtra("cutout",false)?"MESH_VILLAGE_WINDOW_TYPE_03":getIntent().getBooleanExtra("window",false)?"MESH_WINDOW_6_NOTBROKEN":"MESH_OBJECT_STATUE_BEAR");
    if(getIntent().getBooleanExtra("textured",false))try(android.os.ParcelFileDescriptor names=android.os.ParcelFileDescriptor.open(new java.io.File(getExternalFilesDir(null),"Fable/data/CompiledDefs/names.bin"),android.os.ParcelFileDescriptor.MODE_READ_ONLY);android.os.ParcelFileDescriptor game=android.os.ParcelFileDescriptor.open(new java.io.File(getExternalFilesDir(null),"Fable/data/CompiledDefs/game.bin"),android.os.ParcelFileDescriptor.MODE_READ_ONLY)){renderer.scene.loadEnginePolicy(names.getFd(),game.getFd());String lookup=new org.json.JSONObject(NativeTextureBank.environmentPolicy(names.getFd(),game.getFd())).getString("texture");java.io.File table=new java.io.File(getExternalFilesDir(null),"Fable/data/LightingTable/"+lookup);if(table.length()<18||table.length()>4*1024*1024)throw new java.io.IOException("Lighting table size outside limit");byte[] tga;try(java.io.InputStream in=new java.io.FileInputStream(table);java.io.ByteArrayOutputStream out=new java.io.ByteArrayOutputStream()){byte[] block=new byte[4096];int count;while((count=in.read(block))!=-1){if(out.size()+count>4*1024*1024)throw new java.io.IOException("Lighting table grew outside limit");out.write(block,0,count);}tga=out.toByteArray();}renderer.scene.loadLighting(names.getFd(),game.getFd(),lookup,tga);}
    if(getIntent().getBooleanExtra("textured",false))try(android.os.ParcelFileDescriptor textures=android.os.ParcelFileDescriptor.open(new java.io.File(getExternalFilesDir(null),"Fable/data/graphics/pc/textures.big"),android.os.ParcelFileDescriptor.MODE_READ_ONLY)){renderer.scene.loadMaterials(textures.getFd());}
    surface.requestRender();
   }catch(Exception e){failure=e.toString();}});
  }
 }
 @Override protected void onResume(){super.onResume();surface.onResume();renderer.scene.resetClock();nextFrame=0;running=true;Choreographer.getInstance().postFrameCallback(this);}
 @Override protected void onPause(){running=false;Choreographer.getInstance().removeFrameCallback(this);surface.onPause();renderer.scene.resetClock();renderer.metrics.pause();super.onPause();}
 @Override protected void onDestroy(){worker.shutdownNow();renderer.scene.close();super.onDestroy();}
 @Override public void doFrame(long now){
  if(!running)return;
  if(failure!=null){status.setText("Scena zatrzymana: "+failure);running=false;return;}
  double[] current=renderer.lastState;if(!terrainAnnounced&&current!=null&&current.length>8&&current[8]==1){terrainAnnounced=true;status.setText("Teren ogrodu Oakvale / LEV\n36 fragmentów / 9409 wysokości\nKolory poglądowe, bez obiektów i materiałów gry.");}
  if(!terrainAnnounced&&current!=null&&current.length>8&&current[8]==2&&!getIntent().getBooleanExtra("textured",false)){terrainAnnounced=true;status.setText("Posąg niedźwiedzia / oryginalny MBANK\n2983 wierzchołki / 6596 trójkątów\nKolory poglądowe, bez materiałów i animacji.");}
  if(!terrainAnnounced&&current!=null&&current.length>8&&current[8]==3){terrainAnnounced=true;status.setText("Posąg niedźwiedzia / MBANK + GBANK\nOryginalne tekstury głowy i tułowia oraz UV\nOświetlenie poglądowe; bez animacji.");}
  if(!terrainAnnounced&&current!=null&&current.length>8&&current[8]==4){terrainAnnounced=true;status.setText("Okno / MBANK + DXT3\nOryginalne UV i częściowa przezroczystość\nStała kamera; oświetlenie poglądowe.");}
  if(!terrainAnnounced&&current!=null&&current.length>8&&current[8]==6){terrainAnnounced=true;status.setText("Moneta z Fable\nOdbicia z oryginalnej mapy otoczenia.\nPodgląd przy stałym oświetleniu.");}
  if(!terrainAnnounced&&current!=null&&current.length>8&&current[8]==5){terrainAnnounced=true;status.setText("Okno / DXT1 + BooleanAlpha\nOryginalne UV i wycinanie alfa\nObie flagi: Transparent i BooleanAlpha.");}
  if(nextFrame==0||now>=nextFrame){surface.requestRender();long interval=1000000000L/fps;if(nextFrame==0)nextFrame=now+interval;else nextFrame+=(1+(now-nextFrame)/interval)*interval;}
  Choreographer.getInstance().postFrameCallback(this);
 }
 private final class Renderer implements GLSurfaceView.Renderer {
  final NativeScene scene=new NativeScene();volatile RuntimeMetrics metrics=new RuntimeMetrics();volatile double[] lastState;volatile boolean animated=true;
  @Override public void onSurfaceCreated(GL10 gl,EGLConfig config){try{scene.surface();}catch(RuntimeException e){failure=e.toString();}}
  @Override public void onSurfaceChanged(GL10 gl,int w,int h){if(w!=640||h!=360)failure="Nieprawidłowy rozmiar bufora: "+w+"×"+h;}
  @Override public void onDrawFrame(GL10 gl){if(failure!=null)return;long start=System.nanoTime(),cpu=android.os.Debug.threadCpuTimeNanos();try{lastState=scene.draw(start,animated);metrics.frame(start,System.nanoTime()-start,android.os.Debug.threadCpuTimeNanos()-cpu);}catch(RuntimeException e){failure=e.toString();}}
 }
}
