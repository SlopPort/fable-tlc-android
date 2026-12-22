package org.slopport.fable;
import java.io.IOException;
/** Resumable DoScriptFrame count; advance requests a logical sound/timecode pump. */
public final class NativeCutsceneFrames implements AutoCloseable {
 static {System.loadLibrary("slopport");}
 private long handle;
 public NativeCutsceneFrames(String countToken)throws IOException{handle=create(countToken);}
 private static native long create(String token)throws IOException;
 private static native void destroy(long handle);
 private static native boolean finished(long handle);
 private static native int remaining(long handle);
 private static native boolean advance(long handle);
 private void requireOpen(){if(handle==0)throw new IllegalStateException("Closed cutscene frames");}
 public synchronized boolean finished(){requireOpen();return finished(handle);}
 public synchronized int remaining(){requireOpen();return remaining(handle);}
 public synchronized boolean advance(){requireOpen();return advance(handle);}
 @Override public synchronized void close(){if(handle!=0){destroy(handle);handle=0;}}
}
