package org.slopport.fable;
import java.io.IOException;
/** Global Remove routing. A host may block unimplemented destructive operations;
 * a missing/unavailable ordinary target is an original successful no-op. */
public final class CutsceneRemove<T> implements CutsceneCommandStream.Handler {
 public interface Host<T>{boolean alive(T actor);boolean remove(T actor,boolean option,boolean forced)throws IOException;boolean removeDead(String name)throws IOException;}
 private final Host<T> host;private final CutsceneActors<T> actors;
 public CutsceneRemove(Host<T> host,CutsceneActors<T> actors){if(host==null||actors==null)throw new IllegalArgumentException("Missing Remove host");this.host=host;this.actors=actors;}
 @Override public boolean execute(int line,int group,String verb,String[] fields)throws IOException{
  if(group!=3||!verb.equals("Remove"))return false;
  if(fields[2].isEmpty())return true;
  if(fields[3].equalsIgnoreCase("dead"))return host.removeDead(fields[2]);
  T actor=actors.resolve(fields[2]);boolean option=(NativeCutscene.tokenFlags(fields[3])&NativeCutscene.MATCH_TRUE)!=0;
  return !host.alive(actor)||host.remove(actor,option,true);
 }
}
