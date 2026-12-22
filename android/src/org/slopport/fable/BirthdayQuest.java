package org.slopport.fable;

/**
 * Claude 2026-11-30 (step 40): quest Q_NewOakValeIntro "Birthday Gift" as a talk-driven state machine.
 * Roles come from the real .tng ScriptName of each spawn (NOVI_LiveFather, NOVI_AffairWife, NOVI_AffairMan, NOVI_AffairWoman,
 * NOVI_BarrelMan, NOVI_BarrelThug, NOVI_Bully, NOVI_Victim, NOVI_TeddyGirl, NOVI_BookTrader, NOVI_Theresa) and every line is a real
 * TEXT_QST_048_* entry (voice from ScriptDialogue.lut). The FLOW (which line when, state names, 1 gold per good deed, sweets for 3 gold)
 * is reconstructed from the line texts, NOT from the engine's quest script, which is not decoded.
 * Step 42: the bully is beaten off with 3 strikes (onHit; was a talk stand-in in step 40). Stand-ins until objects exist:
 * the teddy bear is an inventory flag (no world object), the barrel watch = stay within 6 m of the start spot for 20 s.
 * Father intro gate/commit uses the recovered NOVI_LiveFather rule (NativeQuestRules.fatherIntroBoundary).
 */
final class BirthdayQuest {
 interface Host {
  /** Queue lines spoken by actor (in order); after runs on the render thread when the last line ends (may be null). */
  void say(int actor,Runnable after,String... lines);
  /** Yes/No question with a text.big line; the answer callback runs on the render thread. */
  void ask(String questionLine,Runnable yes,Runnable no);
  default void deed(int d){} /* step 312: +1 good, -1 bad */void note(String text);
  String text(String line);
  int actor(String script);
  float[] hero();
  boolean atOutro();
  /** Nearest OBJECT_BARREL_BREAKABLE placement to (x,y), or null (step 43). */
  float[] barrelSpot(float x,float y);
  /** Step 97: walk an NPC to (x,y) (straight line, walk/run clip); onArrive within stopAt m. Returns false when it cannot. */
  boolean walkTo(int actor,float x,float y,float stopAt,boolean run,Runnable onArrive);
  float[] position(int actor);
  /** Marker position by ScriptName, or null. */
  float[] marker(String script);
  /** Step 98: walk the NPC back to its spawn spot after delay seconds. */
  void goHome(int actor,float delay);
 }
 static final String P="TEXT_QST_048_";
 private final Host h;
 int fatherFlag,deedsUnpaid,gold,good,bad,affair,barrel,teddy,sweets;boolean traderMet,theresaMet,bullyScared,complete,outroRequested,deadDadDone; /* step 148: CS_OAKVALEINTRO_HESDEADJIM played */
 private float[] watchAt;private long watchStart;boolean watchArrived;
 String objective="";
 BirthdayQuest(Host host){h=host;}

 private static String[] L(String... s){String[] o=new String[s.length];for(int i=0;i<s.length;i++)o[i]=P+s[i];return o;}
 private void log(String e){android.util.Log.i("SlopPortWalk","quest Q_NewOakValeIntro event="+e+" "+state());}
 String state(){return "flag="+fatherFlag+" met="+(traderMet?"T":"")+(theresaMet?"S":"")+(bullyScared?"B":"")+" gold="+gold+" unpaid="+deedsUnpaid+" good="+good+" bad="+bad+" affair="+affair+" barrel="+barrel+" teddy="+teddy+" sweets="+sweets+" bullyHits="+bullyHits+" victimHits="+victimHits+" barrelsBroken="+barrelsBroken+" outroRequested="+outroRequested;}
 private void setObjective(String id){objective=h.text("TEXT_QUEST_OAKVALE_INTRO_"+id);}
 private void goodDeed(String what){good++;h.deed(1);deedsUnpaid++;h.note(strip(h.text(P+"SCRMSG_DID_GOOD_DEED")));if(fatherFlag!=0)setObjective("OBJECTIVE_02");log("GOOD_DEED_"+what);}
 private void badDeed(String what){bad++;h.deed(-1);h.note(strip(h.text(P+"SCRMSG_DID_BAD_DEED")));log("BAD_DEED_"+what);}
 static String strip(String s){return s.replaceAll("\\[[A-Z_]+\\]\\s*","");}

 /** Claude 2026-11-30 (step 41): save/restore. A running barrel watch is not saved (restarts at 0 = talk to the worker again). */
 org.json.JSONObject toJson()throws org.json.JSONException{org.json.JSONObject o=new org.json.JSONObject();
  o.put("version",3).put("fatherFlag",fatherFlag).put("unpaid",deedsUnpaid).put("gold",gold).put("good",good).put("bad",bad).put("affair",affair).put("barrel",barrel==1||barrel==2?0:barrel)
   .put("teddy",teddy).put("sweets",sweets).put("traderMet",traderMet).put("theresaMet",theresaMet).put("bullyScared",bullyScared).put("complete",complete).put("outroRequested",outroRequested).put("deadDadDone",deadDadDone).put("objective",objective).put("bullyHits",bullyHits).put("victimHits",victimHits).put("barrelsBroken",barrelsBroken);return o;}
 void fromJson(org.json.JSONObject o){fatherFlag=o.optInt("fatherFlag");deedsUnpaid=o.optInt("unpaid");gold=o.optInt("gold");good=o.optInt("good");bad=o.optInt("bad");affair=o.optInt("affair");
  barrel=o.optInt("barrel");teddy=o.optInt("teddy");sweets=o.optInt("sweets");traderMet=o.optBoolean("traderMet");theresaMet=o.optBoolean("theresaMet");bullyScared=o.optBoolean("bullyScared");
  // Version 1 marked gift delivery as quest completion; that milestone is not completion.
  complete=o.optInt("version",1)>=2&&o.optBoolean("complete");objective=o.optString("objective");outroRequested=o.optBoolean("outroRequested");deadDadDone=o.optBoolean("deadDadDone");
  bullyHits=Math.max(0,o.optInt("bullyHits",bullyScared?3:0));victimHits=Math.max(0,o.optInt("victimHits",0));barrelsBroken=Math.max(0,o.optInt("barrelsBroken",0));}

 int bullyHits,victimHits,barrelsBroken;boolean barrelBrokenOnWatch;
 /** Claude 2026-11-30 (step 43): a breakable barrel was smashed. During the barrel watch: bad deed (once), the thug cheers,
  *  and the worker comes back to LETDOWN_BROKEN instead of THANKS. Smashed barrels are not saved (they are back after a restart). */
 void onBarrelBroken(){barrelsBroken++;log("BARREL_BROKEN n="+barrelsBroken);if(barrel!=1)return;
  if(!barrelBrokenOnWatch){barrelBrokenOnWatch=true;badDeed("BARREL_SMASH");}int thug=h.actor("NOVI_BarrelThug");if(thug>=0)h.say(thug,null,L(barrelsBroken%2==1?"BARRELTHUG_SCRMSG_WELLDONE_10":"BARRELTHUG_SCRMSG_WELLDONE_30"));}
 /** Claude 2026-11-30 (step 42): the hero struck an NPC (no line is playing). Bully: 3 strikes -> BULLY_GOING_AWAY, bullyScared
  *  (step 40's talk stand-in removed). Victim: hitting him is a bad deed (once). Others: their ON_HIT / DONT_HIT line. Hit counts are chosen. */
 void onHit(int a,String script){
  switch(script){
   case "NOVI_Bully":if(bullyScared){h.say(a,null,L("BULLY_GOING_AWAY"));return;}bullyHits++;log("BULLY_HIT n="+bullyHits);
    if(bullyHits>=3){h.say(a,()->{bullyScared=true;log("BULLY_BEATEN");},L("BULLY_GOING_AWAY"));}else h.say(a,null,L(bullyHits==1?"BULLY_SCRMSG_GET_OFF_10":"BULLY_SCRMSG_GET_OFF_20"));return;
   case "NOVI_Victim":victimHits++;h.say(a,victimHits==1?()->badDeed("HIT_VICTIM"):null,L(victimHits==1?"VICTIM_ON_ATTACKED_10":"VICTIM_POST_ENCOUNTER_HIT"));return;
   case "NOVI_LiveFather":h.say(a,null,L("DAD_TEMPER_10","DAD_TEMPER_20"));return;
   case "NOVI_Theresa":h.say(a,null,L("THERESA_DONT_HIT"));return;
   case "NOVI_TeddyGirl":h.say(a,null,L("TEDDYGIRL_DONT_HIT"));return;
   case "NOVI_AffairMan":h.say(a,null,L("AFFAIRMAN_ON_HIT_10","AFFAIRMAN_ON_HIT_20"));return;
   case "NOVI_AffairWoman":h.say(a,null,L("AFFAIRWOMAN_ON_HIT"));return;
   case "NOVI_AffairWife":h.say(a,null,L("AFFAIR_WIFE_ON_HIT"));return;
   case "NOVI_BookTrader":h.say(a,null,L("TRADER_ON_HIT"));return;
   case "NOVI_BarrelThug":h.say(a,null,L("BARRELTHUG_WHY_HIT"));return;
   default:}}

 /** Returns true when the quest handled this talk. */
 boolean onTalk(int a,String script){
  switch(script){
   case "NOVI_LiveFather":return father(a);
   case "NOVI_AffairWife":
    if(affair==2){h.ask(P+"AFFAIR_WIFE_QUESTION",()->h.say(a,()->{affair=3;goodDeed("AFFAIR_TOLD");confrontation(a);},L("AFFAIR_WIFE_THANKYOU_10","AFFAIR_WIFE_THANKYOU_20")),()->h.say(a,null,L("AFFAIR_WIFE_WHERES_HUSBAND")));return true;}
    if(affair==3){h.say(a,null,L("AFFAIR_WIFE_THANKYOU_SINGLE"));return true;}
    if(affair>=4){h.say(a,null,L("AFFAIR_WIFE_WHERES_HUSBAND"));return true;}
    h.say(a,()->{if(affair<1)affair=1;log("AFFAIR_WIFE_ASKS");},affair==0?L("AFFAIR_WIFE_LAYABOUT_10","AFFAIR_WIFE_LAYABOUT_20","AFFAIR_WIFE_LAYABOUT_30","AFFAIR_WIFE_LAYABOUT_40"):L("AFFAIR_WIFE_PLEA_10","AFFAIR_WIFE_PLEA_20"));return true;
   case "NOVI_AffairMan":
    if(affair<2){h.say(a,()->h.ask(P+"AFFAIRMAN_QUESTION_WILL_YOU_TELL",()->h.say(a,()->{affair=4;gold++;badDeed("AFFAIR_BRIBE");},L("AFFAIRMAN_GOOD_LAD_10","AFFAIRMAN_GOOD_LAD_20","AFFAIRMAN_GOOD_LAD_30")),()->{affair=2;log("AFFAIR_FOUND");}),
      L("AFFAIRMAN_INTRO_10","AFFAIRMAN_INTRO_20","AFFAIRMAN_INTRO_30","AFFAIRMAN_INTRO_40","AFFAIRMAN_INTRO_50"));return true;}
    h.say(a,null,L(affair==2?"AFFAIRMAN_DONT_TELL":affair==3?"AFFAIRMAN_HOW_FIND_OUT":"AFFAIRMAN_SHOO"));return true;
   case "NOVI_AffairWoman":h.say(a,null,L("AFFAIRWOMAN_BUSY"));return true;
   case "NOVI_BarrelMan":
    if(barrel==0){h.say(a,()->{barrel=1;float[] hp=h.hero();float[] b=h.barrelSpot(hp[0],hp[1]);watchAt=b!=null?b:hp;watchArrived=false;manAway=true;watchStart=WalkActivity.gameClock();log("BARREL_WATCH_START spot="+watchAt[0]+","+watchAt[1]);},L("BARRELMAN_FAVOUR_10","BARRELMAN_FAVOUR_20","BARRELMAN_FAVOUR_30","BARRELMAN_FAVOUR_40","BARRELMAN_FAVOUR_50"));return true;}
    h.say(a,null,L(barrel==1?"BARRELMAN_NOT_LARKING":"BARRELMAN_NO_TIME"));return true;
   case "NOVI_BarrelThug":h.say(a,null,barrel==1?L("BARRELTHUG_SMASH","BARRELTHUG_EXPLAIN_10","BARRELTHUG_EXPLAIN_20","BARRELTHUG_EXPLAIN_30"):L("BARRELTHUG_SCRMSG_INTRO_10"));return true;
   case "NOVI_Bully":
    if(teddy==2){h.ask(P+"GIVE_TEDDY_TO_BULLY",()->h.say(a,()->{teddy=4;gold++;badDeed("TEDDY_TO_BULLY");},L("BULLY_FOUND_TEDDY_TWO_10","BULLY_FOUND_TEDDY_TWO_20")),()->h.say(a,null,L("BULLY_BADGERING")));return true;}
    if(!bullyScared){h.say(a,null,L("BULLY_GET_LOST_10","BULLY_GET_LOST_20","BULLY_GET_LOST_30","BULLY_GET_LOST_40"));return true;}
    h.say(a,null,L("BULLY_BADGERING"));return true;
   case "NOVI_Victim":
    if(bullyScared&&teddy<2){h.say(a,()->{teddy=2;log("GOT_TEDDY");},L("VICTIM_THANKS","VICTIM_THANKS_HAVE_ROSIE"));return true;}
    h.say(a,null,bullyScared?L("VICTIM_THANKS"):L("VICTIM_PLEA_10","VICTIM_PLEA_20","VICTIM_PLEA_30"));return true;
   case "NOVI_TeddyGirl":
    if(teddy==2){h.ask(P+"GIVE_TEDDY_TO_GIRL",()->h.say(a,()->{teddy=3;goodDeed("TEDDY_RETURNED");},L("TEDDYGIRL_FOUND_TEDDY_10","TEDDYGIRL_FOUND_TEDDY_20")),()->h.say(a,null,L("TEDDYGIRL_REPEAT_PLEA")));return true;}
    if(teddy==0){h.say(a,()->{teddy=1;log("TEDDY_LOST");},L("TEDDYGIRL_LOST_TEDDY_10","TEDDYGIRL_LOST_TEDDY_20","TEDDYGIRL_LOST_TEDDY_30"));return true;}
    h.say(a,null,L(teddy==1?"TEDDYGIRL_REPEAT_PLEA":teddy==3?"TEDDYGIRL_REPEAT_FOUND":"TEDDYGIRL_TEDDY_RUINED"));return true;
   case "NOVI_BookTrader":return trader(a);
   case "NOVI_Theresa":
    if(sweets==1){h.ask(P+"GIVE_CHOCOLATE_BOX",()->h.say(a,()->{sweets=2;setObjective("OBJECTIVE_05");log("GIFT_DELIVERED");},L("THERESA_HELLO_10","THERESA_HELLO_20")),()->h.say(a,null,L("THERESA_REALLY_GET_PRESENT")));return true;}
    if(sweets==2){h.say(a,null,L("THERESA_HELLO_20"));return true;}
    if(!theresaMet){h.say(a,()->{theresaMet=true;log("THERESA_MET");},L("THERESA_INTRODUCTION_10","THERESA_INTRODUCTION_20","THERESA_INTRODUCTION_30","THERESA_INTRODUCTION_40","THERESA_INTRODUCTION_50"));return true;}
    h.say(a,null,L("THERESA_REALLY_GET_PRESENT"));return true;
   default:return false;}}

 private boolean father(int a){
  if(fatherFlag==0){int[] r;try{r=NativeQuestRules.fatherIntroBoundary(fatherFlag,false);}catch(java.io.IOException e){return false;}if(r==null||r[0]==0)return false;log("FATHER_INTRO_START");
   h.say(a,()->{int[] c;try{c=NativeQuestRules.fatherIntroBoundary(fatherFlag,true);}catch(java.io.IOException e){c=null;}if(c!=null)fatherFlag=c[1];setObjective("OBJECTIVE_01");
     h.note(h.text("TEXT_QUEST_OAKVALE_INTRO_TITLE")+": "+objective);log("QUEST_START flag="+fatherFlag);},
    L("FATHER_INTRO_10","FATHER_INTRO_20","FATHER_INTRO_30","FATHER_INTRO_60","FATHER_INTRO_70","FATHER_INTRO_80","FATHER_INTRO_100"));return true;}
  if(sweets>=1){h.say(a,null,L("DAD_GIVE_PRESENT_10","DAD_GIVE_PRESENT_20"));return true;}
  if(deedsUnpaid>0){int pay=deedsUnpaid;String[] lines=bad>0?L("DAD_GIVE_REWARD_PART_BAD_10","DAD_GIVE_REWARD_PART_BAD_20","DAD_GIVE_REWARD_PART_BAD_30"):L("DAD_GIVE_REWARD_JUST_GOOD");
   if(gold+pay>=3){String[] more=L("FATHER_INTRO_90");String[] all=new String[lines.length+1];System.arraycopy(lines,0,all,0,lines.length);all[lines.length]=more[0];lines=all;}
   h.say(a,()->{gold+=pay;deedsUnpaid=0;h.note("+"+pay+" zł  (razem "+gold+")");setObjective(gold>=3?"OBJECTIVE_03":"OBJECTIVE_01");log("REWARD paid="+pay);},lines);return true;}
  h.say(a,null,gold>=3?L("DAD_YOU_HAVE_ENOUGH"):good==0?L("DAD_DONE_NOTHING_YET"):bad>0?L("DAD_ANTISOCIAL_10","DAD_ANTISOCIAL_20"):L("DAD_DO_MORE"));return true;}

 private boolean trader(int a){
  if(sweets>=1){h.say(a,null,L("TRADER_ROLL_UP_10"));return true;}
  Runnable offer=()->{if(gold>=3)h.ask(P+"TRADER_BUY_SWEETS",()->h.say(a,()->{gold-=3;sweets=1;setObjective("OBJECTIVE_04");h.note(h.text(P+"GIVE_CHOCOLATE_BOX").replace("?",""));log("SWEETS_BOUGHT");},L("TRADER_GIVES_SWEETS")),()->h.say(a,null,L("TRADER_BUY_LATER_10","TRADER_BUY_LATER_20")));
   else h.say(a,null,L("TRADER_NOT_ENOUGH_CASH_10","TRADER_NOT_ENOUGH_CASH_20","TRADER_NOT_ENOUGH_CASH_30"));};
  if(!traderMet){h.say(a,()->{traderMet=true;log("TRADER_MET");offer.run();},L("TRADER_INTRO_10","TRADER_INTRO_20","TRADER_INTRO_30","TRADER_INTRO_40","TRADER_INTRO_50"));return true;}
  h.say(a,offer,L("TRADER_STILL_GOT_10","TRADER_STILL_GOT_20"));return true;}

 /** Per frame (render thread) while no line is playing: barrel watch. */
 // Claude 2026-12-05 (step 97): NPCs move for the scenes the lines describe. Targets/timing are chosen, not the engine's script.
 // Affair: after the good deed the wife says RUNNING_TO_HUBBY, runs to the husband and they argue (WHATS_THIS / IN_TROUBLE);
 // the other woman runs to the real marker AffairWomanRunOffPoint when it is loaded.
 private void confrontation(int wife){int man=h.actor("NOVI_AffairMan"),woman=h.actor("NOVI_AffairWoman");if(man<0)return;float[] mp=h.position(man);
  h.say(wife,()->{boolean ok=h.walkTo(wife,mp[0],mp[1],1.3f,true,()->{log("AFFAIR_CONFRONTATION");
    if(woman>=0){float[] run=h.marker("AffairWomanRunOffPoint");if(run!=null)h.walkTo(woman,run[0],run[1],0.5f,true,null);}
    h.say(wife,null,L("AFFAIR_WIFE_WHATS_THIS_10"));h.say(man,null,L("AFFAIRMAN_IN_TROUBLE_10"));h.say(wife,null,L("AFFAIR_WIFE_WHATS_THIS_20"));h.say(man,()->{log("AFFAIR_ARGUMENT_DONE");h.goHome(wife,6f);if(woman>=0)h.goHome(woman,25f);},L("AFFAIRMAN_IN_TROUBLE_40"));});
   if(!ok)log("AFFAIR_WALK_UNAVAILABLE");},L("AFFAIR_WIFE_RUNNING_TO_HUBBY"));}
 // Barrel watch: the worker walks ~14 m away from the barrels once the hero arrives ("call of nature") and walks back to the hero
 // before THANKS / LETDOWN.
 private boolean manAway;private void returnMan(){manAway=false;int man=h.actor("NOVI_BarrelMan");if(man<0||watchAt==null)return;float[] mp=h.position(man);
  float dx=mp[0]-watchAt[0],dy=mp[1]-watchAt[1],d=(float)Math.max(0.1,Math.hypot(dx,dy));h.walkTo(man,mp[0]+dx/d*14f,mp[1]+dy/d*14f,0.5f,false,()->log("BARRELMAN_AWAY"));}
 private void comeBack(int man,Runnable then){float[] hp=h.hero();if(!h.walkTo(man,hp[0],hp[1],1.6f,false,then))then.run();}
 void tick(long now){
  if(sweets==2&&!complete&&!outroRequested&&h.atOutro()){outroRequested=true;log("OUTRO_REQUESTED");}

  if(barrel!=1||watchAt==null)return;if(watchArrived&&manAway)returnMan();float[] p=h.hero();float d=(float)Math.hypot(p[0]-watchAt[0],p[1]-watchAt[1]);int man=h.actor("NOVI_BarrelMan");
  /* step 43: the watch spot is the nearest breakable barrel to the worker; reach it (8 m) within 30 s, then stay 20 s */
  if(!watchArrived){if(d<=8f){watchArrived=true;watchStart=now;log("BARREL_WATCH_ARRIVED");}else if(now-watchStart>30_000_000_000L){d=99f;}else return;}
  if(d>8f){barrel=3;log("BARREL_WATCH_FAILED");if(man>=0)comeBack(man,()->h.say(man,()->h.goHome(man,4f),L("SCRMSG_BARRELMAN_WHERE_GONE","BARRELMAN_LETDOWN_NOT_BROKE_10","BARRELMAN_LETDOWN_NOT_BROKE_20")));return;}
  if(now-watchStart>20_000_000_000L&&barrelBrokenOnWatch){barrel=3;log("BARREL_WATCH_BROKEN");if(man>=0)comeBack(man,()->h.say(man,()->h.goHome(man,4f),L("BARRELMAN_LETDOWN_BROKEN_10","BARRELMAN_LETDOWN_BROKEN_20","BARRELMAN_LETDOWN_BROKEN_30")));return;}
  if(now-watchStart>20_000_000_000L){barrel=2;if(man>=0)comeBack(man,()->h.say(man,()->{barrel=3;goodDeed("BARREL_WATCHED");h.goHome(man,4f);},L("BARRELMAN_THANKS_10","BARRELMAN_THANKS_20")));else{barrel=3;goodDeed("BARREL_WATCHED");}}}
}
