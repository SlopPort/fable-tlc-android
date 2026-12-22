package org.slopport.fable.tests;
import android.app.*;
import android.content.Intent;
import android.net.Uri;
import android.opengl.*;
import android.os.SystemClock;
import org.json.*;
import org.slopport.fable.RuntimeMetrics;
import java.io.File;
import java.lang.reflect.*;
import java.nio.ByteBuffer;
import java.util.concurrent.*;
import java.util.zip.CRC32;

final class MetricsLifecycleChecks {
 private int checks;
 private void require(boolean ok,String name){if(!ok)throw new AssertionError(name);checks++;}
 private Object field(Object o,String name)throws Exception{Field f=o.getClass().getDeclaredField(name);f.setAccessible(true);return f.get(o);}
 private int count(Object o,String name)throws Exception{return (Integer)field(o,name);}
 private JSONObject snapshot(Activity a)throws Exception{return (JSONObject)a.getClass().getMethod("metricsSnapshot").invoke(a);}
 private void awaitDraw(Object renderer,int after)throws Exception{
  long end=SystemClock.uptimeMillis()+10000;while(count(renderer,"completedDraws")<=after&&SystemClock.uptimeMillis()<end)Thread.sleep(20);
  require(count(renderer,"completedDraws")>after,"Texture draw completed");
 }
 private long pixels(Activity screen,Object renderer)throws Exception{
  GLSurfaceView surface=(GLSurfaceView)field(screen,"surface");CountDownLatch ready=new CountDownLatch(1);long[] crc={-1};Throwable[] failure={null};
  Method draw=renderer.getClass().getDeclaredMethod("onDrawFrame",javax.microedition.khronos.opengles.GL10.class);draw.setAccessible(true);
  surface.queueEvent(()->{try{
   // Draw then read before swap: post-swap backbuffer contents are unspecified.
   draw.invoke(renderer,new Object[]{null});ByteBuffer bytes=ByteBuffer.allocateDirect(32*32*4);
   int x=Math.max(0,((Integer)field(renderer,"width"))/2-16),y=Math.max(0,((Integer)field(renderer,"height"))/2-16);
   GLES20.glReadPixels(x,y,32,32,GLES20.GL_RGBA,GLES20.GL_UNSIGNED_BYTE,bytes);
   if(GLES20.glGetError()!=GLES20.GL_NO_ERROR)throw new AssertionError("GL readback failed");
   CRC32 hash=new CRC32();for(int i=0;i<bytes.capacity();i++)hash.update(bytes.get(i)&255);crc[0]=hash.getValue();
  }catch(Throwable error){failure[0]=error;}finally{ready.countDown();}});
  require(ready.await(5,TimeUnit.SECONDS),"Readback completed");if(failure[0]!=null)throw new AssertionError(failure[0]);return crc[0];
 }
 JSONObject run(Instrumentation test,File retail)throws Exception{
  RuntimeMetrics synthetic=new RuntimeMetrics();
  for(int i=0;i<300;i++)synthetic.frame(1000000000L+i*10000000L,1000000L+i,500000);
  JSONObject bounded=synthetic.snapshot();require(bounded.getJSONObject("work").getInt("samples")==256,"Bounded ring size");
  require(Math.abs(bounded.getJSONObject("work").getDouble("p95_ms")-1.000287)<1e-12,"Known work percentile after ring wrap");
  require(bounded.getJSONObject("intervals").getDouble("p99_ms")==10,"Known interval percentile");
  RuntimeMetrics pausedMetrics=new RuntimeMetrics();pausedMetrics.frame(1000,100,50);pausedMetrics.frame(2000,100,50);pausedMetrics.pause();pausedMetrics.frame(9000000000L,100,50);
  require(pausedMetrics.snapshot().getJSONObject("intervals").getInt("samples")==1,"Pause excluded from interval distribution");
  Activity screen=test.startActivitySync(new Intent().setClassName(test.getTargetContext(),"org.slopport.fable.TextureActivity").setData(Uri.fromFile(retail)).putExtra("entry","FRONTEND_BACKDROP_01").addFlags(Intent.FLAG_ACTIVITY_NEW_TASK));
  Activity cover=null;
  try{
   Object renderer=field(screen,"renderer");awaitDraw(renderer,0);long beforeCrc=pixels(screen,renderer);Object pending=field(renderer,"pending");
   JSONObject before=snapshot(screen);require(before.getLong("texture_loads")==1,"One texture decode");require(before.getLong("texture_payload_bytes")==65536,"Known mip payload read");require(before.getLong("decoded_rgba_bytes")==524288,"Known decoded RGBA allocation");
   require(before.getLong("pss_kb")>0&&before.getLong("rss_kb")>0&&before.getLong("native_heap_allocated_bytes")>0,"Real memory samples");
   require(before.getLong("load_wall_ns")>0&&before.getLong("load_thread_cpu_ns")>0&&before.getLong("work_wall_ns")>0,"Load and draw timing recorded");
   int contexts=count(renderer,"contexts"),uploads=count(renderer,"uploads");
   cover=test.startActivitySync(new Intent().setClassName(test.getTargetContext(),"org.slopport.fable.MainActivity").addFlags(Intent.FLAG_ACTIVITY_NEW_TASK));test.waitForIdleSync();
   int paused=count(renderer,"completedDraws");Thread.sleep(200);require(count(renderer,"completedDraws")==paused,"No GL draws in background");
   Activity top=cover;test.runOnMainSync(()->top.finish());cover=null;test.waitForIdleSync();awaitDraw(renderer,paused);
   require(count(renderer,"contexts")>contexts,"Same Activity recreated EGL context");require(count(renderer,"uploads")>uploads,"Texture uploaded into new context");
   require(field(screen,"renderer")==renderer&&field(renderer,"pending")==pending,"CPU image and renderer survive context loss");
   long afterCrc=pixels(screen,renderer);require(beforeCrc==afterCrc,"Pixels match after context loss");
   JSONObject after=snapshot(screen);require(after.getLong("texture_loads")==1&&after.getLong("texture_payload_bytes")==65536,"Context recovery does not reread archive");
   return new JSONObject().put("status","pass").put("checks",checks).put("before",before).put("after",after).put("same_activity_context_recreated",true).put("pixel_patch_crc32",Long.toHexString(afterCrc)).put("pixel_patch_match",true).put("background_draws_stopped",true);
  }finally{if(cover!=null){Activity top=cover;test.runOnMainSync(()->top.finish());}test.runOnMainSync(()->screen.finish());test.waitForIdleSync();}
 }
}
