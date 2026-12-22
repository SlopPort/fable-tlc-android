#!/bin/bash
# Step 427: goes to "Region localX localY" places and takes screenshots; same save handling as test-campaign.sh (no rm).
# Usage: bash tools/tour.sh <new test dir> <evidence folder> "Region [x y]" ...
export MSYS_NO_PATHCONV=1
A="adb -s ${DEV:-DEVICE_SERIAL}"; B=/sdcard/Android/data/org.slopport.fable/files; D=$B/$1; OUT=$2; mkdir -p "$OUT"; shift 2
HK=""; for m in $HOOKS; do HK="$HK $B/$m"; done # HOOKS="orchard_test ...": extra marker files
$A shell "am force-stop org.slopport.fable; mkdir $D && mv $B/save $D/player && cp $B/guild0.items $D/guild0.items.player && cp -r $B/test336/save $B/save && touch $B/fast_test $HK" </dev/null || exit 1
$A logcat -G 16M; $A logcat -c; $A shell monkey -p org.slopport.fable 1 >/dev/null 2>&1 </dev/null; sleep 6; $A shell input tap ${TAP:-540 960} </dev/null; sleep 10
n=0; for r in "$@"; do n=$((n+1)); $A shell "echo $r > $B/region_goto" </dev/null; sleep 17; $A exec-out screencap -p > "$OUT/$(printf %02d $n)_${r%% *}.png" </dev/null; $A shell input swipe 1300 400 900 400 300 </dev/null; sleep 2; $A exec-out screencap -p > "$OUT/$(printf %02d $n)_${r%% *}_b.png" </dev/null; done
$A logcat -d -v time > "$OUT/log.txt" </dev/null
$A shell "am force-stop org.slopport.fable; mkdir $D/leftover; mv $B/save $D/leftover/; mv $B/fast_test $HK $D/leftover/; mv $D/player $B/save; cp $B/guild0.items $D/leftover/; cp $D/guild0.items.player $B/guild0.items; ls $B/save | wc -l" </dev/null
