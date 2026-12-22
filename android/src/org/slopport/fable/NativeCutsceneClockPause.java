package org.slopport.fable;
import java.io.IOException;
/** Clock-mode wait body for an explicit finite double-valued clock source. */
public final class NativeCutsceneClockPause implements AutoCloseable {
 static {System.loadLibrary("slopport");}
 private long handle;
 public NativeCutsceneClockPause(float seconds,double start)throws IOException{handle=create(seconds,start);}
 private static native long create(float seconds,double start)throws IOException;
 private static native void destroy(long handle);
 private static native boolean ready(long handle,double now)throws IOException;
 private static native boolean finished(long handle);
 private static native double deadline(long handle);
 private static native void cancel(long handle);
 private void requireOpen(){if(handle==0)throw new IllegalStateException("Closed clock pause");}
 public synchronized boolean ready(double now)throws IOException{requireOpen();return ready(handle,now);}
 public synchronized boolean finished(){requireOpen();return finished(handle);}
 public synchronized double deadline(){requireOpen();return deadline(handle);}
 public synchronized void cancel(){requireOpen();cancel(handle);}
 @Override public synchronized void close(){if(handle!=0){destroy(handle);handle=0;}}
}
