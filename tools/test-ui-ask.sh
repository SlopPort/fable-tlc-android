#!/bin/bash
# Step 430: presses the Guild Seal and answers the questions by hand. uiautomator does not see the GL game: use fixed places (1920x1080): pause 1831,75; seal 1234,502; Tak 718,625
# Usage: bash tools/test-ui-ask.sh <new test dir> <evidence folder>
export MSYS_NO_PATHCONV=1
A="adb -s ${DEV:-DEVICE_SERIAL}"; B=/sdcard/Android/data/org.slopport.fable/files; D=$B/$1; OUT=$2; mkdir -p "$OUT"
H="$B/strong_test $B/near_test $B/orchard_test $B/bounty_test $B/waspboss.done"
$A shell "am force-stop org.slopport.fable; mkdir $D && mv $B/save $D/player && cp $B/guild0.items $D/guild0.items.player && cp -r $B/test336/save $B/save && touch $H" </dev/null || exit 1
$A logcat -G 16M; $A logcat -c
# taps the button with this text (uiautomator finds the place); $2 = picture name
tapb(){ for i in 1 2 3 4 5 6; do $A shell "uiautomator dump /sdcard/Android/data/org.slopport.fable/files/ui.xml" </dev/null >/dev/null 2>&1; X=$($A shell cat $B/ui.xml </dev/null | tr '>' '\n' | grep "text=\"$1\"" | head -1 | grep -oE 'bounds="\[[0-9]+,[0-9]+\]\[[0-9]+,[0-9]+\]"' | grep -oE '[0-9]+' | tr '\n' ' '); set -- "$1" "$2" $X; [ -n "$3" ] && break; sleep 2; done
 [ -n "$2" ] && $A exec-out screencap -p </dev/null > "$OUT/$2.png"; [ -z "$3" ] && { echo "no button $1"; return 1; }; $A shell input tap $((($3+$5)/2)) $((($4+$6)/2)) </dev/null; echo "tapped $1 at $((($3+$5)/2)),$((($4+$6)/2))"; }
$A shell monkey -p org.slopport.fable 1 >/dev/null 2>&1 </dev/null; sleep 6; $A shell input tap ${TAP:-540 960} </dev/null; sleep 14
tapb II 1_game; sleep 2; tapb "Pieczęć Gildii" 2_pause; sleep 2; tapb Tak 3_seal; sleep 20; $A exec-out screencap -p </dev/null > "$OUT/4_after_seal.png"
tapb Tak 5_boast_orchard; sleep 5; $A exec-out screencap -p </dev/null > "$OUT/6_orchard.png"
$A shell "touch $B/orchard.done $B/bandit.a $B/bandit.b $B/bandit.done $B/arena.done; echo LookoutPoint > $B/region_goto" </dev/null; sleep 22
tapb Tak 7_boast_bounty; sleep 2; tapb Tak 8_boast_time; sleep 4; $A exec-out screencap -p </dev/null > "$OUT/9_bounty.png"
# the warden's room with its scenes, then a run across the room = noise
M2="bounty.a bounty.b bounty.c bounty.done prison.x prison.m prison.r prison.race"; L2=""; for m in $M2; do L2="$L2 $B/$m"; done
$A shell "touch $L2; echo PrisonOffice > $B/region_goto" </dev/null
for i in 1 2 3 4 5 6 7 8; do sleep 6; $A exec-out screencap -p </dev/null > "$OUT/office_$i.png"; done
printf 'stick 0 -0.35 2\nwait 3\nstick 0 -1 3\nwait 2\n' > "$OUT/vp.txt"; bash tools/vpad.sh "$OUT/vp.txt"
for i in 9 a b c d e; do sleep 3; $A exec-out screencap -p </dev/null > "$OUT/office_$i.png"; done
$A logcat -d -v time </dev/null > "$OUT/log.txt"
$A shell "am force-stop org.slopport.fable; mkdir $D/leftover; mv $B/save $D/leftover/; mv $H $B/orchard.done $B/bandit.a $B/bandit.b $B/bandit.done $B/arena.done $L2 $B/prison.wins $B/prison.visits $B/prison.year $B/prison.key $B/prison.a $B/vpad $B/region_goto $B/ui.xml $D/leftover/ 2>/dev/null; mv $D/player $B/save; cp $B/guild0.items $D/leftover/; cp $D/guild0.items.player $B/guild0.items; ls $B/save | wc -l" </dev/null
