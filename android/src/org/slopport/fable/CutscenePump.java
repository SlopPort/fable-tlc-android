package org.slopport.fable;
import java.io.IOException;

/** Typed wait/controller stage. Host supplies real engine work; no command routing,
 * wall-clock scheduling or scene checkpoint is implied here.
 * Host callbacks may inspect this object but must not reenter mutating operations.
 */
public final class CutscenePump implements AutoCloseable {
 public interface Host {void scriptFrame();void sound(int timecode);boolean skipped();}
 public interface ClockHost extends Host {double time();boolean terminated();}
 private final Host host;
 private NativeCutsceneFrames frames;
 private NativeCutscenePause pause;
 private NativeCutsceneClockPause clock;
 private boolean scriptFrames=true,closed,pumping;
 private int timecode=-1;
 public CutscenePump(Host host){if(host==null)throw new IllegalArgumentException("Missing pump host");this.host=host;}
 private void requireOpen(){if(closed)throw new IllegalStateException("Closed cutscene pump");}
 private void requireIdle(){requireOpen();if(pumping||frames!=null||pause!=null||clock!=null)throw new IllegalStateException("Cutscene wait still active");}
 public synchronized boolean pending(){requireOpen();return frames!=null||pause!=null||clock!=null;}
 public synchronized boolean scriptFramesEnabled(){requireOpen();return scriptFrames;}
 public synchronized int timecode(){requireOpen();return timecode;}
 public synchronized void setScriptFrame(String token)throws IOException{requireIdle();boolean enabled=(NativeCutscene.tokenFlags(token)&NativeCutscene.MATCH_FALSE)==0;scriptFrames=enabled;}
 public synchronized void startTimeCode(){requireIdle();timecode=0;}
 public synchronized void beginFrames(String token)throws IOException{
  requireIdle();NativeCutsceneFrames next=new NativeCutsceneFrames(token);if(next.finished())next.close();else frames=next;
 }
 public synchronized void beginPause(float seconds)throws IOException{requireIdle();pause=new NativeCutscenePause(seconds);}
 public synchronized void beginClockPause(float seconds)throws IOException{
  requireIdle();if(!(host instanceof ClockHost))throw new IllegalStateException("Missing clock host");
  pumping=true;try{NativeCutsceneClockPause next=new NativeCutsceneClockPause(seconds,((ClockHost)host).time());clock=next;}catch(RuntimeException|Error failure){closed=true;throw failure;}finally{pumping=false;}
 }
 /** Already-selected non-clock GamePause; an absent duration skips the body. */
 public synchronized void beginPauseToken53(String token)throws IOException{requireIdle();if(token!=null&&!token.isEmpty())beginPause(NativeCutscene.floatToken53(token));}
 /** Already-selected GamePause; clock matching follows the original mode word. */
 public synchronized void beginPauseToken53(String token,String mode)throws IOException{requireIdle();if(token==null||token.isEmpty())return;float seconds=NativeCutscene.floatToken53(token);if(NativeCutscene.clockToken(mode))beginClockPause(seconds);else beginPause(seconds);}
 private void releaseWait(){if(frames!=null){frames.close();frames=null;}if(pause!=null){pause.close();pause=null;}if(clock!=null){clock.close();clock=null;}}
 /** Emits at most one ordered host script/sound/timecode step. */
 public synchronized boolean advance()throws IOException{
  requireOpen();if(pumping)throw new IllegalStateException("Reentrant cutscene pump");if(frames==null&&pause==null&&clock==null)return false;
  pumping=true;
  try{
   boolean requested;
   if(clock!=null){requested=clock.ready(((ClockHost)host).time());if(requested&&host.skipped()){clock.cancel();requested=false;}}
   else requested=pause!=null?pause.advance(pause.needsSkipCheck()&&host.skipped()):frames.advance();
   if(requested){if(scriptFrames)host.scriptFrame();host.sound(timecode);if(timecode!=-1)timecode++;}
   if(clock!=null&&requested&&((ClockHost)host).terminated())clock.cancel();
   if(clock!=null?clock.finished():pause!=null?pause.finished():frames.finished())releaseWait();
   return requested;
  }catch(IOException|RuntimeException|Error failure){releaseWait();closed=true;throw failure;}finally{pumping=false;}
 }
 @Override public synchronized void close(){if(pumping)throw new IllegalStateException("Reentrant cutscene close");if(!closed){releaseWait();closed=true;}}
}
