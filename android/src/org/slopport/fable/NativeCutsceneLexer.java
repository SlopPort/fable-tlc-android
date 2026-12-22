package org.slopport.fable;
import java.io.IOException;
/** Stateful lexical stage: actor, dispatch text, and 12 argument fields.
 * Fields 11/12 retain original cross-command state. No command execution.
 */
public final class NativeCutsceneLexer implements AutoCloseable {
 static {System.loadLibrary("slopport");}
 private long handle;
 public NativeCutsceneLexer()throws IOException{handle=create();}
 private static native long create()throws IOException;
 private static native void destroy(long handle);
 private static native String[] parse(long handle,String line)throws IOException;
 public synchronized String[] parse(String line)throws IOException{if(handle==0)throw new IllegalStateException("Closed cutscene lexer");return parse(handle,line);}
 @Override public synchronized void close(){if(handle!=0){destroy(handle);handle=0;}}
}
