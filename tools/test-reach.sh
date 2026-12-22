#!/bin/bash
# Step 439: for every region (or those given) logs which exits the hero can walk to. DEV=.. TAP=".." bash tools/test-reach.sh <test dir> <out file> [regions...]
export MSYS_NO_PATHCONV=1; A="adb -s $DEV"; B=/sdcard/Android/data/org.slopport.fable/files; D=$B/$1; T=$1; OUT=$2; shift 2
R=("$@"); [ ${#R[@]} = 0 ] && R=($(grep -A1 -E 'EXIT_FROM=' android/src/org/slopport/fable/RegionGraph.java | grep EXIT_FROM | grep -oE '"[A-Za-z0-9_]+"' | tr -d '"' | sort -u | grep -vE "HeroGuild|LookoutPoint$"))
[ -n "$($A shell "ls $B/vpad_auto 2>/dev/null" </dev/null)" ] && { echo LOCKED; exit 1; }
$A shell "am force-stop org.slopport.fable; mkdir $D && mv $B/save $D/player && cp $B/guild0.items $D/guild0.items.player && cp -r $B/test336/save $B/save && touch $B/reach_test && echo 'wait 1' > $B/vpad_auto" </dev/null || exit 1
$A logcat -c </dev/null; $A shell monkey -p org.slopport.fable 1 </dev/null >/dev/null 2>&1
for i in $(seq 40); do $A shell dumpsys window </dev/null | grep -q "mCurrentFocus.*MainActivity" && break; sleep 0.5; done; sleep 0.5; $A shell input tap $TAP </dev/null
for i in $(seq 40); do $A shell dumpsys window </dev/null | grep -q "mCurrentFocus.*WalkActivity" && break; sleep 0.5; done; sleep 4
: > "$OUT"; for r in "${R[@]}"; do $A logcat -c </dev/null; $A shell "echo $r > $B/region_goto" </dev/null
 for i in $(seq 120); do sleep 0.5; $A logcat -d -s SlopPortReach:I </dev/null | grep -q " DONE" && break; done
 L=$($A logcat -d -s SlopPortReach:I </dev/null | grep -oE "SlopPortReach: .*" | cut -c16-); [ -z "$L" ] && L="$r NO_RESULT"; echo "$L" >> "$OUT"; done
DEV=$DEV bash tools/restore-save.sh $T </dev/null; $A shell "mv $B/reach_test $D/" </dev/null
