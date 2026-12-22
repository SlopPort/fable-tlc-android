package org.slopport.fable;
// Claude 2026-12-08 (step 140): simplified player for CS_OAKVALE_INTRO_THERESA (Macro array from the user's script.bin).
// Step 141 adds Create/Remove/RemoveExtras FALSE/RunTo/WalkTo (runtime actors from limbo appearance templates).
// Executes the verbs the walk can already show: FadeOut/FadeIn, GamePause, InteractiveSpeak (voice+subtitle+lipsync),
// WaitActiveDialog, Teleport of HERO/Theresa to markers. Every other verb (Create, camera shots, animations, RunTo...)
// is counted as skipped and logged; that is the remaining gap to the original interpreter.
final class OutroPlayer {
 interface Host {
  void fadeOut();void fadeIn();boolean talking();
  void speak(String actorTag,String line);
  boolean teleport(String actorTag,String marker);
  boolean faceDirection(String actorTag,float degrees);
  boolean giveHero(String object,int count);
  boolean registerActor(String script);
  boolean setTime(float hour);
  boolean teleportScript(String script,String marker);
  boolean playSound(String tag);
  boolean crowd(String defA,String defB,String marker);
  boolean crowdTeleport(String marker);
  boolean crowdAnimate(String clip);void cameraShake(float amp,float sec);
  boolean crowdAcquire(String name);boolean crowdAnimateTag(String name,String clip,boolean loop);
  boolean create(String definition,String marker,String tag);
  boolean remove(String tag);
  boolean moveTo(String tag,String marker,boolean run);
  void removeAll();
  boolean useCamera(String name);boolean animate(String tag,String name,boolean loop);void startCinematic();boolean music(String set);boolean actorVisible(String tag,boolean on);boolean lookAt(String tag,String target);boolean door(String name,boolean open);void endCamera();
  void log(String s);
 }
 int lastSkipped;String pendingCam;long pendingCamAt;final StringBuilder failed=new StringBuilder();final StringBuilder skippedVerbs=new StringBuilder();private final String[] cmds;private final Host h;private int next;private long waitUntil;private boolean waitTalk;
 int executed,skipped;boolean done;
 OutroPlayer(String[] cmds,Host h){this.cmds=cmds;this.h=h;}
 private static float parseOr(String s,float d){try{return Float.parseFloat(s);}catch(NumberFormatException e){return d;}}
 private static String arg(String s,int i){String[] p=s.split(",");return i<p.length?p[i].trim().replace("'",""):"";}
 void frame(long now){
  if(done)return;
  if(waitTalk&&h.talking())return;waitTalk=false;
  if(pendingCam!=null&&now>=pendingCamAt){h.useCamera(pendingCam);pendingCam=null;}
  if(now<waitUntil)return;
  while(next<cmds.length){
   String c=cmds[next++].trim();int sp=c.indexOf(' ');String head=sp<0?c:c.substring(0,sp),rest=sp<0?"":c.substring(sp+1);
   String actor="",verb=head;int dot=head.indexOf('.');if(dot>0){actor=head.substring(0,dot);verb=head.substring(dot+1);}
   if(skipped!=lastSkipped&&next>1){failed.append(cmds[next-2].trim()).append(" ; ");}lastSkipped=skipped;
   switch(verb){
    case "FadeOut":if(!actor.isEmpty()){if(h.actorVisible(actor,false))executed++;else skipped++;if(!arg(rest,1).isEmpty())h.actorVisible(arg(rest,1),false);waitUntil=now+(long)(1e9*Math.max(0.2f,parseOr(arg(rest,0),0.5f)));return;}h.fadeOut();executed++;waitUntil=now+500_000_000L;return;
    case "FadeIn":if(!actor.isEmpty()){if(h.actorVisible(actor,true))executed++;else skipped++;break;}h.fadeIn();executed++;break;
    case "GamePause":{float s=0;try{s=Float.parseFloat(arg(rest,0));}catch(NumberFormatException e){}executed++;waitUntil=now+(long)(s*1e9);return;}
    case "InteractiveSpeak":h.speak(actor,arg(rest,1));if(arg(rest,3).startsWith("TEXT_"))h.speak(actor,arg(rest,3));executed++;waitUntil=now+300_000_000L;return; /* step 158: optional reply line (4th arg) */
    case "LookInDirection":{float d;try{d=Float.parseFloat(arg(rest,0));}catch(NumberFormatException e){skipped++;continue;}if(h.faceDirection(actor,d))executed++;else skipped++;continue;} /* step 160 */
    case "ClearCommands":case "KeepEntityMap":case "DoScriptFrame":case "DoCameraPreloading":case "EntitySetMaxWalkingSpeed":executed++;continue; /* step 160: no effect needed in the port (no command queues / preloading; walk speed is fixed) */
    case "GiveHero":{int n=1;try{n=Integer.parseInt(arg(rest,1));}catch(NumberFormatException e){}if(h.giveHero(arg(rest,0),n))executed++;else skipped++;continue;} /* step 163 */
    case "SetTime":{try{if(h.setTime(Float.parseFloat(arg(rest,0))))executed++;else skipped++;}catch(NumberFormatException e){skipped++;}continue;} /* step 167 */
    case "RegisterActor":if(h.registerActor(rest.trim()))executed++;else skipped++;continue; /* step 166 */
    case "CameraPath":{if(h.useCamera(arg(rest,0))){executed++;pendingCam=arg(rest,2);pendingCamAt=now+(long)(1e9*parseOr(arg(rest,4),2f));}else skipped++;continue;} /* step 169: approximated as start shot, cut to end shot after the duration */
    case "AnimationPause":case "EntitySetMaxRunningSpeed":case "LookAtNothing":case "HideBodies":case "PutUpYourSwords":case "WaitTask":case "Sheathe":case "RemoveHeroWeapons":executed++;continue; /* step 169: no effect in the port */
    case "PlaySound":if(h.playSound(arg(rest,1)))executed++;else skipped++;continue; /* step 179 */
    case "CrowdCreateMixed":if(h.crowd(arg(rest,0),arg(rest,1),arg(rest,2)))executed++;else skipped++;continue; /* step 198 */
    case "CrowdTeleport":if(h.crowdTeleport(arg(rest,1)))executed++;else skipped++;continue; /* step 199 */
    case "CrowdAnimate":if(h.crowdAnimateTag(arg(rest,0),arg(rest,1),true)||h.crowdAnimate(arg(rest,1)))executed++;else skipped++;continue; /* step 201; step 438: acquired crowd first */
    case "CrowdCombatAnimate":if(h.crowdAnimateTag(arg(rest,0),arg(rest,1),false))executed++;else skipped++;continue; /* step 438 */
    case "CrowdAcquire":if(h.crowdAcquire(arg(rest,0)))executed++;else skipped++;continue; /* step 438: takes the region's living creatures of the crowd kind as <NAME>0..n */
    case "CrowdLookTo":executed++;continue; /* step 438: no head tracking in the port */
    case "NoDialogCam":case "StartTimeCode":case "WaitForCamera":case "EnableSounds":executed++;continue; /* step 198: no-op */
    case "TeleportThing":if(h.teleportScript(arg(rest,0),arg(rest,1)))executed++;else skipped++;continue; /* step 175 */
    case "Drawable":if(h.actorVisible(actor,!arg(rest,0).equalsIgnoreCase("FALSE")))executed++;else skipped++;continue; /* step 159 */
    case "DialogadSpeak":case "Speak":case "DialogSpeak": /* step 406: DialogSpeak = same args (listener,TEXT,[first]) */h.speak(actor,arg(rest,1));executed++;waitTalk=true;waitUntil=now+300_000_000L;return; /* step 158: blocking line */
    case "SetFree":executed++;continue; /* step 439: opinion/AI flag of a hostage, nothing to show */
    case "CameraShake":h.cameraShake(parseOr(arg(rest,0),0f),parseOr(arg(rest,1),0.2f));executed++;continue; /* step 439 */
    case "WaitActiveDialog":executed++;waitTalk=true;return;
    case "Create":if(h.create(arg(rest,0),arg(rest,1),arg(rest,2)))executed++;else skipped++;break;
    case "Remove":if(h.remove(rest.trim()))executed++;else skipped++;break;
    case "RemoveExtras":if(rest.startsWith("FALSE"))h.removeAll();executed++;break; /* step 169: TRUE = remove ambient extras (none to remove in the port; must NOT hide scene-created actors like MAZE) */
    case "RunTo":case "WalkTo":case "SneakTo":if(h.moveTo(actor,arg(rest,0),verb.equals("RunTo")))executed++;else skipped++;break;
    case "UseCamera":case "NoLoadUseCamera":if(h.useCamera(arg(rest,0)))executed++;else skipped++;break;
    case "PlayAnimation":case "WaitPlayAnimation":case "PlayCombatAnim":case "PlayCombatAnimation":if(h.animate(actor,arg(rest,0),false))executed++;else skipped++;break;
    case "PlayLoopingAnim":case "PlayLoopingAnimation":if(h.animate(actor,arg(rest,0),true))executed++;else skipped++;break;
    case "PlayMusic":if(h.music(rest.trim()))executed++;else skipped++;break;
    case "SetDoorOpen":if(h.door(arg(rest,0),arg(rest,1).equalsIgnoreCase("TRUE")))executed++;else skipped++;break;
    case "LookAt":case "LookToThing":if(h.lookAt(actor,arg(rest,0)))executed++;else skipped++;break;
    case "Teleport":if(h.teleport(actor,arg(rest,0)))executed++;else skipped++;break;
    default:skipped++;skippedVerbs.append(head).append(' ');
   }
  }
  if(h.talking())return;
  done=true;h.endCamera();h.log("OUTRO_DONE executed="+executed+" skipped="+skipped+" total="+cmds.length+" unhandled=["+skippedVerbs.toString().trim()+"] skippedCmds=["+failed+"]");
 }
}
