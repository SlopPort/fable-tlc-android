#!/bin/bash
# Step 440: stands the hero in front of gates; door_test presses "open" every 4 s; screenshots + log. DEV=.. TAP=".." bash tools/test-gates.sh <test dir> <out dir>
export MSYS_NO_PATHCONV=1; A="adb -s $DEV"; B=/sdcard/Android/data/org.slopport.fable/files; T=$1; D=$B/$T; OUT=$2; mkdir -p "$OUT"
[ -n "$($A shell "ls $B/vpad_auto 2>/dev/null" </dev/null)" ] && { echo LOCKED; exit 1; }
[ -n "$($A shell "ls $B/*.done 2>/dev/null" </dev/null)" ] && { echo "player quest markers exist"; exit 1; }
$A shell "am force-stop org.slopport.fable; mkdir $D && mv $B/save $D/player && cp $B/guild0.items $D/guild0.items.player && cp -r $B/test336/save $B/save && touch $B/wizard.done $B/souls3.done $B/orchard.done && echo 'wait 1' > $B/vpad_auto" </dev/null || exit 1
$A logcat -c </dev/null; $A shell monkey -p org.slopport.fable 1 </dev/null >/dev/null 2>&1
for i in $(seq 40); do $A shell dumpsys window </dev/null | grep -q "mCurrentFocus.*MainActivity" && break; sleep 0.5; done; sleep 0.5; $A shell input tap $TAP </dev/null
for i in $(seq 40); do $A shell dumpsys window </dev/null | grep -q "mCurrentFocus.*WalkActivity" && break; sleep 0.5; done; sleep 4
$A shell "echo '0 4' > $B/door_test" </dev/null
while read -r n r; do $A logcat -c </dev/null; $A shell "echo $r > $B/region_goto" </dev/null
 for i in $(seq 40); do sleep 0.5; $A logcat -d -s SlopPortWalk:I </dev/null | grep -qE "door [0-9]+ .*(open|OPEN)" && break; done; $A exec-out screencap -p > "$OUT/${n}_1.png" </dev/null; sleep 2; $A exec-out screencap -p > "$OUT/${n}_2.png" </dev/null
 echo "== $n $r"; $A logcat -d -s SlopPortWalk:V </dev/null | grep -E " door [0-9]+ |doors \{|door_test" | cut -c34-330 | head -5
done <<'L'
bandit BanditCampEntrance 1937 2123
ring BanditCampCentre 1782 2114.4
raid BanditCampPathEntrance 2287.4 2034.2
necro NorthernWastes1 1015.2 7013
dragon NorthernWastes3 973.2 7766.5
snow SnowspireVillage 796 7668.7
orchard OrchardFarm 3224 3203.3
L
DEV=$DEV bash tools/restore-save.sh $T </dev/null | tail -20; $A shell "mv $B/door_test $D/" </dev/null
