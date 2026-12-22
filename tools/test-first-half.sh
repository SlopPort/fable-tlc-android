#!/bin/bash
# Claude 2026-12-19 (step 416): first-half campaign regression in ONE app run on the Huawei:
# wasps -> orchard -> bandit camp (3 stages) -> Arena -> bounty (4 stages) -> prison.
# Moves the player's save aside, uses the test save test336, restores the player's save at the end.
# Run from the SlopPort folder in Git Bash:  bash tools/test-first-half.sh
export MSYS_NO_PATHCONV=1
A="adb -s ${DEV:-DEVICE_SERIAL}"; B=/sdcard/Android/data/org.slopport.fable/files
OUT=docs/evidence/step-416-first-half; mkdir -p "$OUT"; T0=$(date +%s)
cat > "$OUT/vp_seek.txt" <<'X'
seek 900
X
$A shell "am force-stop org.slopport.fable; mkdir $B/test338; mv $B/save $B/test338/player && cp -r $B/test336/save $B/save && touch $B/fast_test $B/wasp_test $B/orchard_test $B/bandit_test $B/bounty_test $B/prison_test" || exit 1
$A logcat -c
$A shell monkey -p org.slopport.fable 1 >/dev/null 2>&1; sleep 6; $A shell input tap ${TAP:-540 960}; sleep 2
wf(){ for i in $(seq $2); do sleep 3; [ -n "$($A shell "ls $B/$1 2>/dev/null")" ] && return 0; $A logcat -d -s AndroidRuntime:E | grep -q FATAL && return 1; done; return 1; }
for r in "PicnicArea waspboss.done 200" "OrchardFarm orchard.done 200" "BanditCampEntrance bandit.a 150" "BanditCampCentre bandit.b 150" "BanditCampBoss bandit.done 200" "Arena arena.done 400" "LookoutPoint bounty.a 60" "GreatwoodEntrance bounty.b 150" "Fisherman bounty.c 150" "GreatwoodLake bounty.done 150" "PrisonCells_1 prison.done 150"; do
 set -- $r; $A shell "echo $1 > $B/region_goto"; sleep 15; bash tools/vpad.sh "$OUT/vp_seek.txt" >/dev/null
 wf $2 $3; ok=$?; [ $ok = 0 ] || { sleep 10; bash tools/vpad.sh "$OUT/vp_seek.txt" >/dev/null; wf $2 100; ok=$?; }
 $A logcat -d -v time -s SlopPortWalk > "$OUT/log_$1.txt"; $A logcat -c
 echo "$1 $2 ok=$((1-ok)) $(( $(date +%s)-T0 )) s" | tee -a "$OUT/result.txt"; [ $ok = 0 ] || break
done
$A shell "am force-stop org.slopport.fable; rm -rf $B/save $B/region_goto $B/vpad $B/fast_test $B/wasp_test $B/orchard_test $B/bandit_test $B/bounty_test $B/prison_test $B/waspboss.done $B/orchard.done $B/bandit.a $B/bandit.b $B/bandit.done $B/arena.done $B/bounty.a $B/bounty.b $B/bounty.c $B/bounty.done $B/prison.a $B/prison.b $B/prison.done; mv $B/test338/player $B/save && rmdir $B/test338"
$A shell "ls $B/save" >/dev/null && echo "player save restored" | tee -a "$OUT/result.txt"
