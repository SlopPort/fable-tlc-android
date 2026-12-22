package org.slopport.fable;
import java.io.IOException;

/** Resumable ordered command-array stage, not the full RunCutsceneMacro lifecycle.
 * Owns lexical retention and the pump. The caller selects the original command array.
 * Missing world handlers block in place; no command is silently accepted as executed.
 * Host callbacks must not reenter mutating operations.
 */
public final class CutsceneCommandStream implements AutoCloseable {
 public enum State { READY, WAITING, BLOCKED, DONE }
 /** Synchronous handler only. Return false without effects when not implemented.
  * Actor/resource/argument guards and world effects belong to the handler.
  * Empty verb denotes a line with no known prefix, also requiring explicit handling.
  */
 public interface Handler {boolean execute(int line,int group,String verb,String[] fields)throws IOException;}
 private final String[] lines;
 private final NativeCutsceneLexer lexer;
 private final CutscenePump pump;
 private final Handler handler;
 private int index,group;
 private String[] fields,groups;
 private boolean closed,advancing,cameraPause=true;
 public CutsceneCommandStream(String[] commands,CutscenePump.Host host,Handler handler)throws IOException{
  if(commands==null)throw new IllegalArgumentException("Missing command array");
  lines=commands.clone();for(String line:lines)if(line==null)throw new IllegalArgumentException("Missing command line");
  this.handler=handler;pump=new CutscenePump(host);lexer=new NativeCutsceneLexer();
 }
 private void open(){if(closed)throw new IllegalStateException("Closed command stream");}
 public synchronized int lineIndex(){open();return index;}
 public synchronized int groupIndex(){open();return group;}
 public synchronized int timecode(){open();return pump.timecode();}
 public synchronized boolean scriptFramesEnabled(){open();return pump.scriptFramesEnabled();}
 public synchronized boolean cameraPauseEnabled(){open();return cameraPause;}
 /** One comparison group or one logical pump at most. No implicit wall-clock delay.
  * BLOCKED retains the exact line/group and can be retried after installing host state.
  */
 public synchronized State advance()throws IOException{
  open();if(advancing)throw new IllegalStateException("Reentrant command stream");advancing=true;
  try{
   if(pump.pending()){pump.advance();return pump.pending()?State.WAITING:State.READY;}
   if(index==lines.length)return State.DONE;
   if(fields==null){fields=lexer.parse(lines[index]);groups=NativeCutscene.verbGroups(fields[1]);group=0;}
   String verb=groups[group];
   boolean any=false;for(String v:groups)any|=!v.isEmpty();
   if(!any){if(handler==null||!handler.execute(index,-1,"",fields.clone()))return State.BLOCKED;group=4;}
   else {
    if(!verb.isEmpty()){
     if(group==1&&verb.equals("DoScriptFrame"))pump.beginFrames(fields[2]);
     else if(group==2&&verb.equals("ScriptFrame"))pump.setScriptFrame(fields[2]);
     else if(group==2&&verb.equals("CameraPause"))cameraPause=(NativeCutscene.tokenFlags(fields[2])&NativeCutscene.MATCH_FALSE)==0;
     else if(group==3&&verb.equals("GamePause"))pump.beginPauseToken53(fields[2],fields[3]);
     else if(group==3&&verb.equals("StartTimeCode"))pump.startTimeCode();
     else if(handler==null||!handler.execute(index,group,verb,fields.clone()))return State.BLOCKED;
    }
    group++;
   }
   if(group==4){index++;group=0;fields=null;groups=null;}
   return pump.pending()?State.WAITING:index==lines.length?State.DONE:State.READY;
  }catch(IOException|RuntimeException|Error failure){release();closed=true;throw failure;}finally{advancing=false;}
 }
 private void release(){pump.close();lexer.close();}
 @Override public synchronized void close(){if(advancing)throw new IllegalStateException("Reentrant command stream close");if(!closed){release();closed=true;}}
}
