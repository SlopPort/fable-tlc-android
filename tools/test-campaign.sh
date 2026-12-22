#!/bin/bash
# WAIT=n (step 425): try only n*3 s more after the first limit (default 60)
# Step 422: whole-campaign regression on the Huawei, without any rm: first half (wasps..prison) and second half (Hook Coast..dragon).
# The player's save is moved to files/<DIR>/player and moved back at the end; test files end up in files/<DIR>/leftover.
# Step 425: EXTRA="evil_test boast_test" adds hooks, STRONG= (empty) leaves the hero's normal damage.
# Usage (Git Bash, SlopPort folder): bash tools/test-campaign.sh <new dir name, e.g. test353> <evidence folder> [first|second|all|pick] [regexp of done markers for pick]
export MSYS_NO_PATHCONV=1
A="adb -s ${DEV:-DEVICE_SERIAL}"; B=/sdcard/Android/data/org.slopport.fable/files; D=$B/$1; OUT=$2; W=${3:-all}; PICK=$4; mkdir -p "$OUT"; T0=$(date +%s)
echo "seek 900" > "$OUT/vp_seek.txt"
FIRST=("PicnicArea waspboss.done 80" "OrchardFarm orchard.done 100" "BanditCampEntrance bandit.a 100" "BanditCampCentre bandit.b 100" "BanditCampBoss bandit.done 80" "Arena arena.done 400" "LookoutPoint bounty.a 30" "GreatwoodEntrance bounty.b 80" "Fisherman bounty.c 60" "GreatwoodLake bounty.done 60" "PrisonSecretPassageExterior prison.done 400")
SECOND=("HookCoast wizard.done 200" "KrakenChamber kraken.done 80" "SnowspireVillage oracle.done 300" "Arena souls1.done 80" "OakvaleMemorialGarden souls2.done 80" "GraveyardCircle souls3.done 80" "DemonDoor_LookoutPoint fireheart.done 80" "FrescoDome jack.done 100" "DragonCliff2 dragon.done 150")
HOOKS="${FAST-fast_test} ${STRONG-strong_test} ${GEAR-gear_test} fireheart_auto near_test wasp_test orchard_test bandit_test arena_test bounty_test prison_test race_watch $EXTRA"; DONE="waspboss.done orchard.done bandit.a bandit.b bandit.done arena.done bounty.a bounty.b bounty.c bounty.done prison.x prison.m prison.r prison.race prison.wins prison.visits prison.year prison.key prison.a prison.c prison.b prison.done oracle.a oracle.b oracle.c ship.done wizard.done kraken.done oracle.done souls1.done souls2.done souls3.done fireheart.done jack.done dragon.done region_goto vpad"
case $W in first) L=("${FIRST[@]}");; second) L=("${SECOND[@]}");; pick) L=(); SKIP=""; for r in "${FIRST[@]}" "${SECOND[@]}"; do set -- $r; if echo $2 | grep -qE "^($PICK)$"; then L+=("$r"); else SKIP="$SKIP $B/$2"; fi; done;; *) L=("${FIRST[@]}" "${SECOND[@]}");; esac
H=""; for h in $HOOKS; do H="$H $B/$h"; done; [ $W = second ] && H="$H $B/waspboss.done $B/orchard.done $B/bandit.a $B/bandit.b $B/bandit.done $B/arena.done $B/bounty.a $B/bounty.b $B/bounty.c $B/bounty.done $B/prison.a $B/prison.b $B/prison.done"
[ $W = pick ] && H="$H $SKIP"
# step 438: lock - files/vpad_auto exists while a campaign runs on this phone (moved away at the end / by restore-save.sh)
[ -n "$($A shell "ls $B/vpad_auto 2>/dev/null" </dev/null)" ] && { echo "LOCKED: another test runs on ${DEV:-DEVICE_SERIAL} (or run tools/restore-save.sh)"; exit 1; }
$A shell "am force-stop org.slopport.fable; mkdir $D && mv $B/save $D/player && cp $B/guild0.items $D/guild0.items.player && cp -r $B/test336/save $B/save && touch $H && echo 'seek 900' > $B/vpad_auto" || exit 1
$A logcat -G 16M; $A logcat -c; $A shell monkey -p org.slopport.fable 1 >/dev/null 2>&1
# step 437: tap as soon as the menu has focus (was a fixed 6 s), then wait for the walk to have focus (was a fixed 4 s)
for i in $(seq 20); do $A shell dumpsys window | grep -q "mCurrentFocus.*MainActivity" && break; sleep 0.5; done; sleep 0.5; $A shell input tap ${TAP:-540 960}
for i in $(seq 20); do $A shell dumpsys window | grep -q "mCurrentFocus.*WalkActivity" && break; sleep 0.5; done
# one empty adb answer is not a dead game (step 433)
alive(){ for t in 1 2 3; do timeout 120 $A wait-for-device; [ -n "$($A shell pidof org.slopport.fable)" ] && return 0; sleep 2; done; return 1; }
# step 437 (faster, same checks): poll every second instead of every 3 s (LIMIT/WAIT and the stage limits stay in units of 3 s), the
# liveness check (pidof) every 3rd poll, a screenshot every SHOT*3 polls (same spacing in seconds as before: 24 s by default).
wf(){ local n=$(( $2*3 )) s=$(( ${SHOT:-8}*3 )); for i in $(seq $n); do sleep 1; [ -n "$($A shell "ls $B/$1 2>/dev/null")" ] && return 0; [ $((i%3)) = 0 ] && { alive || { echo "APP GONE"; return 2; }; }; [ $((i%s)) = $((s/2)) ] && $A exec-out screencap -p > "$OUT/${3}_$((i/3)).png"; done; return 1; }
for r in "${L[@]}"; do set -- $r; $A shell "echo $1 > $B/region_goto" # step 437: no fixed 5 s wait, wf polls from the start
 wf $2 ${LIMIT:-$3} $1; ok=$?; [ $ok = 1 ] && { bash tools/vpad.sh "$OUT/vp_seek.txt" >/dev/null; wf $2 ${WAIT:-60} $1_b; ok=$?; }
 sleep 1; $A logcat -d -v time > "$OUT/log_$2.txt"; $A logcat -c; echo "$1 $2 $([ $ok = 0 ] && echo OK || echo FAIL) $(( $(date +%s)-T0 )) s" | tee -a "$OUT/result.txt"; [ $ok = 0 ] || break; done
M=""; for m in vpad_auto $HOOKS $DONE; do M="$M $B/$m"; done
$A shell "am force-stop org.slopport.fable; mkdir $D/leftover; mv $B/save $D/leftover/; mv $M $D/leftover/ 2>/dev/null; mv $D/player $B/save; cp $B/guild0.items $D/leftover/; cp $D/guild0.items.player $B/guild0.items; ls $B/save | wc -l"
