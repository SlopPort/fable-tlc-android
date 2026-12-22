#!/bin/sh
# Step 393: send a virtual-pad script to the Huawei (test only). Usage: tools/vpad.sh script.txt  (or "-" for stdin)
# Steps: wait S | press BTN | hold BTN S | stick LX LY S | look RX RY S | lt S | rt S | log TEXT | loop N
# Progress: adb logcat -s SlopPortPad
export MSYS_NO_PATHCONV=1
A="adb -s ${DEV:-DEVICE_SERIAL}"; D=/sdcard/Android/data/org.slopport.fable/files
if [ "$1" = "-" ]; then F=/tmp/vpad.stdin; cat > "$F"; else F="$1"; fi  # step 417: one fixed temp file, overwritten, never deleted
$A push "$F" $D/vpad.tmp >/dev/null && $A shell mv $D/vpad.tmp $D/vpad && echo "vpad sent ($(grep -cv '^#' "$F") steps)"
