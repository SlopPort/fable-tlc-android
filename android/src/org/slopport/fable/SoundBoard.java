package org.slopport.fable;

import android.media.AudioFormat;
import android.media.AudioManager;
import android.media.AudioTrack;
import java.util.ArrayList;
import java.util.HashMap;
import java.util.List;
import java.util.Map;
import java.util.Random;

/**
 * Claude 2026-11-30 (step 37): world sound for the walk scene from Fable's .lug banks.
 * - ambience: village.lug VillageBackground_02 (stereo, 10 s) looped quietly + a random one-shot (birds, rooster, cow bells,
 *   dogs, village chatter) every 3-9 s at a random volume. The engine's real sound-theme scheduling (SOUND_THEME_VILLAGE
 *   etc.) is NOT decoded: ids and timing are a hand-made choice.
 * - footsteps: Ingame.lug criteria "SI_HERO_CHILD;SE_FOOTSTEP;MATERIAL_<M>" (the real tag the engine uses), a random variant per step.
 * Clips are decoded natively once and kept as PCM. Step 437: they used to be one static AudioTrack each (337 tracks); Android ran
 * out of track memory (AudioTrack error -12, "play() called on uninitialized AudioTrack" for voices and later sounds). Now one-shots
 * play through a pool of 8 tracks (oldest replaced), loops get their own track.
 */
final class SoundBoard {
 private final NativeScene scene;
 private final Random random=new Random(7);
 static final class Clip{final short[] pcm;final int ch,rate;Clip(short[] p,int c,int r){pcm=p;ch=c;rate=r;}}
 private final Map<String,Clip> tracks=new HashMap<>();
 private final AudioTrack[] pool=new AudioTrack[8];private int poolAt;
 private final Map<String,AudioTrack> loops=new HashMap<>();
 private final Map<String,List<String>> footsteps=new HashMap<>();
 private final List<String> oneShots=new ArrayList<>();
 private final List<String> smash=new ArrayList<>(); // step 120: Ingame.lug CS_CREATE_PARTICLE_SMASH_BARREL_OUTSIDE_01
 private final Map<String,List<String>> fx=new HashMap<>(); // step 130: combat effects by engine criteria tag
 static final String[][] FX={{"swing","SI_HERO_CHILD;SE_UNARMED_SWING"},{"kick","SI_HERO_CHILD;SE_KICK"},{"impact","SE_COLLISION;MATERIAL_FLESH_HUMAN;MATERIAL_FLESH_HUMAN"},
  {"block","SE_COLLISION;MATERIAL_FLESH_HUMAN_DEFENSE"},{"hurt","SI_HERO_CHILD;SE_HIT"},{"fall","SI_HERO_CHILD;SE_FALL_TO_GROUND"},{"lightning_start","CS_HERO_ABILITY_LIGHTNING_INIT"},{"lightning","CS_HERO_ABILITY_LIGHTNING_CONTINUOUS"},{"lightning_end","CS_HERO_ABILITY_LIGHTNING_END_HERO"},{"fire_start","CS_HERO_ABILITY_FIREBALL_INIT"},{"shield_start","CS_HERO_ABILITY_SHIELD_INIT"},{"shield_cast","CS_HERO_ABILITY_SHIELD_CAST"},{"shield_loop","CS_HERO_ABILITY_SHIELD_CONTINUOUS_NO_POWERUP"},{"shield_end","CS_HERO_ABILITY_SHIELD_END"},{"drain_loop","CS_HERO_ABILITY_DRAIN_LIFE_CONTINUOUS"},{"drain_leave","CS_HERO_ABILITY_DRAIN_LIFE_SOUL_LEAVING"},{"drain_absorb","CS_HERO_ABILITY_DRAIN_LIFE_SOUL_ABSORB"},{"slow_start","CS_HERO_ABILITY_SLOW_TIME_INIT"},{"slow_cast","CS_HERO_ABILITY_SLOW_TIME_CAST"},{"slow_loop","CS_HERO_ABILITY_SLOW_TIME_CONTINUOUS"},{"slow_end","CS_HERO_ABILITY_SLOW_TIME_END"},{"multi_cast","CS_HERO_ABILITY_MULTI_ARROW_CAST"},{"serie0","CS_HERO_ABILITY_MULTI_STRIKE_LEVEL_1"},{"serie1","CS_HERO_ABILITY_MULTI_STRIKE_LEVEL_2"},{"serie2","CS_HERO_ABILITY_MULTI_STRIKE_LEVEL_3"},{"serie3","CS_HERO_ABILITY_MULTI_STRIKE_LEVEL_4"},{"wrath_start0","CS_HERO_ABILITY_DIVINE_WRATH_POWERUP_START_1"},{"wrath_start1","CS_HERO_ABILITY_DIVINE_WRATH_POWERUP_START_2"},{"wrath_start2","CS_HERO_ABILITY_DIVINE_WRATH_POWERUP_START_3"},{"wrath_start3","CS_HERO_ABILITY_DIVINE_WRATH_POWERUP_START_4"},{"wrath_loop0","CS_HERO_ABILITY_DIVINE_WRATH_POWERUP_LOOP_1"},{"wrath_loop1","CS_HERO_ABILITY_DIVINE_WRATH_POWERUP_LOOP_2"},{"wrath_loop2","CS_HERO_ABILITY_DIVINE_WRATH_POWERUP_LOOP_3"},{"wrath_loop3","CS_HERO_ABILITY_DIVINE_WRATH_POWERUP_LOOP_4"},{"wrath_release0","CS_HERO_ABILITY_DIVINE_WRATH_RELEASE_1"},{"wrath_release1","CS_HERO_ABILITY_DIVINE_WRATH_RELEASE_2"},{"wrath_release2","CS_HERO_ABILITY_DIVINE_WRATH_RELEASE_3"},{"wrath_release3","CS_HERO_ABILITY_DIVINE_WRATH_RELEASE_4"},{"wrath_rel_loop0","CS_HERO_ABILITY_DIVINE_WRATH_RELEASE_LOOP_1"},{"wrath_rel_loop1","CS_HERO_ABILITY_DIVINE_WRATH_RELEASE_LOOP_2"},{"wrath_rel_loop2","CS_HERO_ABILITY_DIVINE_WRATH_RELEASE_LOOP_3"},{"wrath_rel_loop3","CS_HERO_ABILITY_DIVINE_WRATH_RELEASE_LOOP_4"},{"wrath_cancel0","CS_HERO_ABILITY_DIVINE_WRATH_CANCEL_1"},{"wrath_cancel1","CS_HERO_ABILITY_DIVINE_WRATH_CANCEL_2"},{"wrath_cancel2","CS_HERO_ABILITY_DIVINE_WRATH_CANCEL_3"},{"wrath_cancel3","CS_HERO_ABILITY_DIVINE_WRATH_CANCEL_4"},{"wrath_end0","CS_HERO_ABILITY_DIVINE_WRATH_FINISH_1"},{"wrath_end1","CS_HERO_ABILITY_DIVINE_WRATH_FINISH_2"},{"wrath_end2","CS_HERO_ABILITY_DIVINE_WRATH_FINISH_3"},{"wrath_end3","CS_HERO_ABILITY_DIVINE_WRATH_FINISH_4"},{"dark_start0","CS_HERO_ABILITY_UNHOLY_POWER_POWERUP_START_1"},{"dark_start1","CS_HERO_ABILITY_UNHOLY_POWER_POWERUP_START_2"},{"dark_start2","CS_HERO_ABILITY_UNHOLY_POWER_POWERUP_START_3"},{"dark_start3","CS_HERO_ABILITY_UNHOLY_POWER_POWERUP_START_4"},{"dark_loop0","CS_HERO_ABILITY_UNHOLY_POWER_POWERUP_LOOP_1"},{"dark_loop1","CS_HERO_ABILITY_UNHOLY_POWER_POWERUP_LOOP_2"},{"dark_loop2","CS_HERO_ABILITY_UNHOLY_POWER_POWERUP_LOOP_3"},{"dark_loop3","CS_HERO_ABILITY_UNHOLY_POWER_POWERUP_LOOP_4"},{"dark_release0","CS_HERO_ABILITY_UNHOLY_POWER_RELEASE_1"},{"dark_release1","CS_HERO_ABILITY_UNHOLY_POWER_RELEASE_2"},{"dark_release2","CS_HERO_ABILITY_UNHOLY_POWER_RELEASE_3"},{"dark_release3","CS_HERO_ABILITY_UNHOLY_POWER_RELEASE_4"},{"dark_rel_loop0","CS_HERO_ABILITY_UNHOLY_POWER_RELEASE_LOOP_1"},{"dark_rel_loop1","CS_HERO_ABILITY_UNHOLY_POWER_RELEASE_LOOP_2"},{"dark_rel_loop2","CS_HERO_ABILITY_UNHOLY_POWER_RELEASE_LOOP_3"},{"dark_rel_loop3","CS_HERO_ABILITY_UNHOLY_POWER_RELEASE_LOOP_4"},{"dark_cancel0","CS_HERO_ABILITY_UNHOLY_POWER_CANCEL_1"},{"dark_cancel1","CS_HERO_ABILITY_UNHOLY_POWER_CANCEL_2"},{"dark_cancel2","CS_HERO_ABILITY_UNHOLY_POWER_CANCEL_3"},{"dark_cancel3","CS_HERO_ABILITY_UNHOLY_POWER_CANCEL_4"},{"dark_end0","CS_HERO_ABILITY_UNHOLY_POWER_FINISH_1"},{"dark_end1","CS_HERO_ABILITY_UNHOLY_POWER_FINISH_2"},{"dark_end2","CS_HERO_ABILITY_UNHOLY_POWER_FINISH_3"},{"dark_end3","CS_HERO_ABILITY_UNHOLY_POWER_FINISH_4"},{"beast_in","CS_HERO_ABILITY_SUMMON_CREATURE_APPEAR"},{"beast_out","CS_HERO_ABILITY_SUMMON_CREATURE_DISAPPEAR"},{"beast_up","CS_HERO_ABILITY_SUMMON_CREATURE_UPGRADE"},{"ghost_in","CS_HERO_ABILITY_GHOSTLY_SWORD_APPEAR"},{"ghost_out","CS_HERO_ABILITY_GHOSTLY_SWORD_DISAPPEAR"},{"turn_loop","CS_HERO_ABILITY_TURNCOAT_CONTINUOUS"},{"turn_chant","CS_HERO_ABILITY_TURNCOAT_ABSORB"},{"turn_release","CS_HERO_ABILITY_TURNCOAT_RELEASE"},{"charge_start","CS_HERO_ABILITY_BATTLE_CHARGE_INIT"},{"charge_hit","CS_HERO_ABILITY_BATTLE_CHARGE_COLLISION"},{"charge_cast0","CS_HERO_ABILITY_BATTLE_CHARGE_CAST_NO_POWERUP"},{"charge_cast1","CS_HERO_ABILITY_BATTLE_CHARGE_CAST_LEVEL_1"},{"charge_cast2","CS_HERO_ABILITY_BATTLE_CHARGE_CAST_LEVEL_2"},{"charge_cast3","CS_HERO_ABILITY_BATTLE_CHARGE_CAST_LEVEL_3"},{"rush_cast","CS_HERO_ABILITY_ASSASSIN_RUSH_CAST"},{"rush_hit","CS_HERO_ABILITY_ASSASSIN_RUSH_COLLISION"},{"rage_start","CS_HERO_ABILITY_BEZERK_INIT"},{"rage_cast","CS_HERO_ABILITY_BEZERK_CAST"},{"rage_loop0","CS_HERO_ABILITY_BEZERK_CONTINUOUS_NO_POWERUP"},{"rage_end0","CS_HERO_ABILITY_BEZERK_END_NO_POWERUP"},{"rage_loop1","CS_HERO_ABILITY_BEZERK_CONTINUOUS_LEVEL_1"},{"rage_end1","CS_HERO_ABILITY_BEZERK_END_LEVEL_1"},{"rage_loop2","CS_HERO_ABILITY_BEZERK_CONTINUOUS_LEVEL_2"},{"rage_end2","CS_HERO_ABILITY_BEZERK_END_LEVEL_2"},{"rage_loop3","CS_HERO_ABILITY_BEZERK_CONTINUOUS_LEVEL_3"},{"rage_end3","CS_HERO_ABILITY_BEZERK_END_LEVEL_3"},{"push_start","CS_HERO_ABILITY_FORCE_PUSH_INIT"},{"push_cast0","CS_HERO_ABILITY_FORCE_PUSH_CAST_NO_POWERUP"},{"push_cast1","CS_HERO_ABILITY_FORCE_PUSH_CAST_LEVEL_1"},{"push_cast2","CS_HERO_ABILITY_FORCE_PUSH_CAST_LEVEL_2"},{"push_cast3","CS_HERO_ABILITY_FORCE_PUSH_CAST_LEVEL_3"},{"flame_start","CS_HERO_ABILITY_ENFLAME_INIT"},{"flame_up1","CS_HERO_ABILITY_ENFLAME_POWERUP_LEVEL_1"},{"flame_cast1","CS_HERO_ABILITY_ENFLAME_CAST_LEVEL_1"},{"flame_up2","CS_HERO_ABILITY_ENFLAME_POWERUP_LEVEL_2"},{"flame_cast2","CS_HERO_ABILITY_ENFLAME_CAST_LEVEL_2"},{"flame_up3","CS_HERO_ABILITY_ENFLAME_POWERUP_LEVEL_3"},{"flame_cast3","CS_HERO_ABILITY_ENFLAME_CAST_LEVEL_3"},{"flame_cast0","CS_HERO_ABILITY_ENFLAME_CAST_NO_POWERUP"},{"fire_loop","CS_HERO_ABILITY_FIREBALL_LOOP"},{"fire_up1","CS_HERO_ABILITY_FIREBALL_POWERUP_1"},{"fire_up2","CS_HERO_ABILITY_FIREBALL_POWERUP_2"},{"fire_up3","CS_HERO_ABILITY_FIREBALL_POWERUP_3"},{"fire_cast0","CS_HERO_ABILITY_FIREBALL_CAST_NO_POWERUP"},{"fire_cast1","CS_HERO_ABILITY_FIREBALL_CAST_LEVEL_1"},{"fire_cast2","CS_HERO_ABILITY_FIREBALL_CAST_LEVEL_2"},{"fire_cast3","CS_HERO_ABILITY_FIREBALL_CAST_LEVEL_3"},{"fire_hit0","CS_HERO_ABILITY_FIREBALL_EXPLOSION_NO_POWERUP"},{"fire_hit1","CS_HERO_ABILITY_FIREBALL_EXPLOSION_LEVEL_1"},{"fire_hit2","CS_HERO_ABILITY_FIREBALL_EXPLOSION_LEVEL_2"},{"fire_hit3","CS_HERO_ABILITY_FIREBALL_EXPLOSION_LEVEL_3"},{"heal0","CS_HERO_ABILITY_HEAL_LIFE_CONTINUOUS_LEVEL_1"},{"heal1","CS_HERO_ABILITY_HEAL_LIFE_CONTINUOUS_LEVEL_2"},{"heal2","CS_HERO_ABILITY_HEAL_LIFE_CONTINUOUS_LEVEL_3"},{"heal3","CS_HERO_ABILITY_HEAL_LIFE_CONTINUOUS_LEVEL_4"}};
 private AudioTrack loop;
 private long nextOneShot;
 int village=-1,ingame=-1;

 SoundBoard(NativeScene scene){this.scene=scene;}

 /** Step 438: AudioAttributes instead of the deprecated stream-type constructor (logged 2 warnings per track, ~20k per campaign). */
 static AudioTrack build(int rate,int ch,int bytes){return new AudioTrack.Builder().setAudioAttributes(new android.media.AudioAttributes.Builder().setUsage(android.media.AudioAttributes.USAGE_GAME).setContentType(android.media.AudioAttributes.CONTENT_TYPE_SONIFICATION).build()).setAudioFormat(new AudioFormat.Builder().setSampleRate(rate).setEncoding(AudioFormat.ENCODING_PCM_16BIT).setChannelMask(ch==2?AudioFormat.CHANNEL_OUT_STEREO:AudioFormat.CHANNEL_OUT_MONO).build()).setBufferSizeInBytes(bytes).setTransferMode(AudioTrack.MODE_STATIC).build();}
 private static AudioTrack make(Clip c){AudioTrack t=build(c.rate,c.ch,c.pcm.length*2);t.write(c.pcm,0,c.pcm.length);return t;}
 private static void free(AudioTrack t){if(t!=null)try{t.release();}catch(RuntimeException ignored){}}
 private Clip track(int slot,int id){String key=slot+":"+id;Clip t=tracks.get(key);if(t!=null)return t;
  short[] raw=scene.soundClip(slot,id);int ch=raw[0],rate=raw[1]*10,n=raw.length-2;if(n<=0)return null;short[] pcm=new short[n];System.arraycopy(raw,2,pcm,0,n);
  t=new Clip(pcm,ch,rate);tracks.put(key,t);return t;}

 /** Decodes everything up front (loader thread). Returns a short report. */
 String prepare(){int clips=0;
  if(village>=0){
   try{Clip lc=track(village,79);if(lc!=null){loop=make(lc);loop.setLoopPoints(0,lc.pcm.length/lc.ch,-1);loop.setStereoVolume(0.35f,0.35f);clips++;}}catch(RuntimeException e){android.util.Log.w("SlopPortWalk","ambience loop failed: "+e);}
   int[][] ranges={{1,4},{5,39},{56,59},{40,55},{76,78}}; // cow bells, birds, rooster, dogs, village chatter (village.lug ids)
   for(int[] r:ranges)for(int id=r[0];id<=r[1];id++){try{if(track(village,id)!=null){oneShots.add(village+":"+id);clips++;}}catch(RuntimeException ignored){}}}
  if(ingame>=0)for(String m:new String[]{"GRASS","WOOD","EARTH","ROCK","SAND","WATER","MUD"}){List<String> keys=new ArrayList<>();
   for(int id:scene.soundTag(ingame,"SI_HERO_CHILD;SE_FOOTSTEP;MATERIAL_"+m)){try{if(track(ingame,id)!=null){keys.add(ingame+":"+id);clips++;}}catch(RuntimeException ignored){}}footsteps.put(m,keys);}
  if(ingame>=0)try{for(int id:scene.soundTag(ingame,"CS_CREATE_PARTICLE_SMASH_BARREL_OUTSIDE_01")){try{if(track(ingame,id)!=null){smash.add(ingame+":"+id);clips++;}}catch(RuntimeException ignored){}}}catch(RuntimeException e){android.util.Log.w("SlopPortWalk","smash sound tag failed: "+e);}
  if(ingame>=0)for(String[] f:FX){List<String> keys=new ArrayList<>();try{for(int id:scene.soundTag(ingame,f[1])){try{if(track(ingame,id)!=null){keys.add(ingame+":"+id);clips++;}}catch(RuntimeException ignored){}}}catch(RuntimeException e){android.util.Log.w("SlopPortWalk","fx tag "+f[1]+" failed: "+e);}fx.put(f[0],keys);}
  StringBuilder fs=new StringBuilder();for(String[] f:FX)fs.append(' ').append(f[0]).append('=').append(fx.get(f[0])==null?0:fx.get(f[0]).size());
  return "clips="+clips+fs+" smash="+smash.size()+" oneShots="+oneShots.size()+" steps="+footsteps.toString().replaceAll("=\\[[^\\]]*\\]","")+" grass="+(footsteps.containsKey("GRASS")?footsteps.get("GRASS").size():0);}

 private void play(String key,float volume){Clip c=tracks.get(key);if(c==null)return;try{int i=poolAt;poolAt=(poolAt+1)%pool.length;free(pool[i]);pool[i]=null;AudioTrack t=make(c);pool[i]=t;t.setStereoVolume(volume,volume);t.play();}catch(IllegalStateException e){android.util.Log.w("SlopPortWalk","sound "+key+" failed: "+e);}}

 void start(){if(loop!=null)try{loop.play();}catch(IllegalStateException ignored){}nextOneShot=System.nanoTime()+2_000_000_000L;}
 void pause(){if(loop!=null)try{loop.pause();}catch(IllegalStateException ignored){}}

 /** Call every frame. */
 void tick(long now){if(oneShots.isEmpty()||now<nextOneShot)return;String key=oneShots.get(random.nextInt(oneShots.size()));play(key,0.15f+0.25f*random.nextFloat());nextOneShot=now+3_000_000_000L+(long)(random.nextFloat()*6e9);}

 /** Step 120: barrel smash — the engine's sound for CS_CREATE_PARTICLE_SMASH_BARREL_OUTSIDE_01 (random variant); false when none. */
 boolean smash(float volume){if(smash.isEmpty())return false;play(smash.get(random.nextInt(smash.size())),volume);return true;}

 /** Step 130: combat effect (swing/kick/impact/block/hurt/fall), random variant; false when none loaded. */
 boolean fx(String name,float volume){List<String> keys=fx.get(name);if(keys==null||keys.isEmpty())return false;play(keys.get(random.nextInt(keys.size())),volume);return true;}

 /** Step 296: sound that repeats until stopFx. */
 void loopFx(String name,float volume){List<String> keys=fx.get(name);if(keys==null||keys.isEmpty())return;Clip c=tracks.get(keys.get(0));if(c==null)return;try{free(loops.remove(name));AudioTrack t=make(c);loops.put(name,t);t.setLoopPoints(0,c.pcm.length/c.ch,-1);t.setStereoVolume(volume,volume);t.play();}catch(RuntimeException e){android.util.Log.w("SlopPortWalk","loop "+name+": "+e);}}
 void stopFx(String name){free(loops.remove(name));}

 /** Step 179: cutscene sounds with no criteria tag; ids from Ingame.met (u32 id before the .wav path). */
 static final Map<String,Integer> SND_IDS=new HashMap<>();static{SND_IDS.put("SND_GUILDALARM_01",566);}
 /** Step 179: cutscene PlaySound by engine tag (e.g. SND_GUILDALARM_01) from Ingame.lug, decoded on demand; false when not found. */
 boolean tag(String name,float volume){if(ingame<0)return false;int[] ids;try{ids=scene.soundTag(ingame,name);}catch(RuntimeException e){return false;}if((ids==null||ids.length==0)&&SND_IDS.containsKey(name))ids=new int[]{SND_IDS.get(name)};if(ids==null||ids.length==0)return false;try{if(track(ingame,ids[0])==null)return false;}catch(RuntimeException e){return false;}play(ingame+":"+ids[0],volume);return true;}

 /** One footstep on a material (GRASS/WOOD/EARTH/ROCK); returns false when none is loaded. */
 boolean step(String material,float volume){List<String> keys=footsteps.get(material);if(keys==null||keys.isEmpty())keys=footsteps.get("GRASS");if(keys==null||keys.isEmpty())return false;play(keys.get(random.nextInt(keys.size())),volume);return true;}

 /** Claude 2026-11-30 (step 38): footstep material from a terrain ENGINE_THEME name. NAME HEURISTIC — the theme's own
  *  sound material (if the engine stores one in ENGINE_THEME) is not decoded. */
 static String materialOfTheme(String theme){String t=theme==null?"":theme.toUpperCase(java.util.Locale.ROOT);
  if(t.contains("WATER")||t.startsWith("SEA_"))return "WATER";if(t.contains("COBBLE")||t.contains("PAVING")||t.contains("ROCK")||t.contains("STONE"))return "ROCK";
  if(t.contains("SAND")||t.contains("BEACH"))return "SAND";if(t.contains("MUD")||t.contains("PATH")||t.contains("EARTH")||t.contains("CROPFIELD"))return "EARTH";return "GRASS";}
 void release(){for(int i=0;i<pool.length;i++){free(pool[i]);pool[i]=null;}for(AudioTrack t:loops.values())free(t);loops.clear();free(loop);tracks.clear();loop=null;}
}
