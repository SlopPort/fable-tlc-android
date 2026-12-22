#!/bin/bash
# Step 426: puts the player's save back after an interrupted tools/test-campaign.sh (no rm). Usage: bash tools/restore-save.sh <test dir>
export MSYS_NO_PATHCONV=1
A="adb -s ${DEV:-DEVICE_SERIAL}"; B=/sdcard/Android/data/org.slopport.fable/files; D=$B/$1
[ -n "$($A shell "ls -d $D/player 2>/dev/null" </dev/null)" ] || { echo "no $1/player"; exit 1; }
eval "$(grep -E '^HOOKS=|^HOOKS=.*DONE=' "$(dirname "$0")/test-campaign.sh")"
M=""; for m in $HOOKS $DONE evil_test boast_test vpad_auto; do M="$M $B/$m"; done
$A shell "am force-stop org.slopport.fable; mkdir $D/leftover; mv $B/save $D/leftover/; mv $M $D/leftover/ 2>/dev/null; mv $D/player $B/save; [ -f $D/guild0.items.player ] && cp $D/guild0.items.player $B/guild0.items; ls $B/save | wc -l; ls $B | grep -v ^test" </dev/null
