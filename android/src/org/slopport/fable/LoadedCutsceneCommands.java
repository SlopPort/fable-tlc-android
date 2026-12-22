package org.slopport.fable;
import java.io.IOException;

/** RegisterActor plus SetDoorOpen for unique active doors already loaded by NativeScene.
 * Other commands and missing/unrepresented targets remain blocked in the stream.
 * Incoming resource aliases are deliberately not used by SetDoorOpen: its original
 * body resolves HERO/world directly, independently of the actor-resource map.
 */
public final class LoadedCutsceneCommands implements CutsceneCommandStream.Handler {
 private final NativeScene scene;
 private final CutsceneActors<?> actors;
 public LoadedCutsceneCommands(NativeScene scene,CutsceneActors<?> actors){
  if(scene==null||actors==null)throw new IllegalArgumentException("Missing loaded scene or actor state");this.scene=scene;this.actors=actors;
 }
 @Override public boolean execute(int line,int group,String verb,String[] fields)throws IOException{
  if(group==0&&verb.equals("RegisterActor")){actors.registerActor(fields[2]);return true;}
  if(group==3&&verb.equals("SetDoorOpen")){
   if(fields[2].isEmpty())return true;
   return scene.setLoadedDoorOpen(fields[2],(NativeCutscene.tokenFlags(fields[3])&NativeCutscene.MATCH_FALSE)==0);
  }
  return false;
 }
}
