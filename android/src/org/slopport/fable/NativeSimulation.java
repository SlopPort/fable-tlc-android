package org.slopport.fable;

/** One native session. All access, including close, is serialized on this object. */
public final class NativeSimulation implements AutoCloseable {
 static {System.loadLibrary("slopport");}
 private long handle=create();
 private static native long create();
 private static native double[] advance(long handle,long now);
 private static native void reset(long handle);
 private static native void destroy(long handle);
 private void requireOpen(){if(handle==0)throw new IllegalStateException("Simulation is closed");}
 /** ticks, current XYZ, alpha, steps this frame, dropped ticks, clamped ns, interpolated XYZ. */
 public synchronized double[] frame(long monotonicNanos){requireOpen();return advance(handle,monotonicNanos);}
 /** Resume anchors a fresh clock; paused time never becomes simulation debt. */
 public synchronized void resetClock(){requireOpen();reset(handle);}
 @Override public synchronized void close(){if(handle!=0){destroy(handle);handle=0;}}
}
