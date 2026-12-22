package org.slopport.fable;
import java.io.IOException;
/** Resumable non-clock GamePause. Each true advance requests one logical pump. */
public final class NativeCutscenePause implements AutoCloseable {
 static {System.loadLibrary("slopport");}
 private long handle;
 public NativeCutscenePause(float seconds)throws IOException{handle=create(seconds);}
 private static native long create(float seconds)throws IOException;
 private static native void destroy(long handle);
 private static native boolean needsSkipCheck(long handle);
 private static native boolean finished(long handle);
 private static native boolean advance(long handle,boolean skipped);
 private void requireOpen(){if(handle==0)throw new IllegalStateException("Closed cutscene pause");}
 public synchronized boolean needsSkipCheck(){requireOpen();return needsSkipCheck(handle);}
 public synchronized boolean finished(){requireOpen();return finished(handle);}
 public synchronized boolean advance(boolean skipped){requireOpen();return advance(handle,skipped);}
 @Override public synchronized void close(){if(handle!=0){destroy(handle);handle=0;}}
}
