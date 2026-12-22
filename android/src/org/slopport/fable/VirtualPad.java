package org.slopport.fable;

import android.app.Activity;
import android.os.Handler;
import android.os.SystemClock;
import android.util.Log;
import android.view.InputDevice;
import android.view.KeyEvent;
import android.view.MotionEvent;
import java.io.File;
import java.nio.file.Files;
import java.util.ArrayList;
import java.util.List;
import java.util.Locale;

/* Step 393: test-only virtual gamepad. Reads files/vpad (one step per line) and sends real gamepad
   KeyEvents / joystick MotionEvents through the activity's dispatch methods, the same path as a physical pad.
   Steps:  wait S | press BTN | hold BTN S | stick LX LY S | look RX RY S | lt S | rt S | seek S (walk to the nearest enemy and attack it) | log TEXT | loop N
   BTN = A B X Y L1 R1 L2 R2 THUMBL THUMBR START SELECT UP DOWN LEFT RIGHT. Comments start with #.
   The file is deleted when the script starts; progress is logged under tag SlopPortPad. */
final class VirtualPad {
 private static final String TAG = "SlopPortPad";
 private static final int SRC = InputDevice.SOURCE_GAMEPAD | InputDevice.SOURCE_JOYSTICK;
 private final Activity act; private final Handler h = new Handler(android.os.Looper.getMainLooper());
 private final List<String> steps = new ArrayList<>(); private int pc; private boolean running;
 private float lx, ly, rx, ry, lt, rt;

 private boolean autoDone; private int autoWait;
 VirtualPad(Activity a) { act = a; }

 /* Call regularly (e.g. once a second); starts a script when files/vpad appears. */
 void poll() {
  if (running) return;
  File f = new File(act.getExternalFilesDir(null), "vpad"); boolean auto = false;
  if (!f.exists()) { f = new File(act.getExternalFilesDir(null), "vpad_auto"); auto = true; if (autoDone || !f.exists() || ++autoWait < 8) return; autoDone = true; } /* step 426: the same script in every region of one test */
  try {
   steps.clear();
   for (String l : new String(Files.readAllBytes(f.toPath()), "UTF-8").split("\n")) {
    l = l.trim(); if (l.isEmpty() || l.startsWith("#")) continue; steps.add(l);
   }
   if (!auto) f.delete();
  } catch (Exception e) { Log.w(TAG, "vpad read " + e); return; }
  List<String> expanded = new ArrayList<>(); int rep = 1;
  for (String s : steps) { if (s.startsWith("loop ")) rep = Math.max(1, Integer.parseInt(s.substring(5).trim())); else expanded.add(s); }
  steps.clear(); for (int r = 0; r < rep; r++) steps.addAll(expanded);
  pc = 0; running = true; Log.i(TAG, "vpad start steps=" + steps.size());
  h.post(this::next);
 }

 private static int key(String b) {
  switch (b.toUpperCase(Locale.ROOT)) {
   case "A": return KeyEvent.KEYCODE_BUTTON_A; case "B": return KeyEvent.KEYCODE_BUTTON_B;
   case "X": return KeyEvent.KEYCODE_BUTTON_X; case "Y": return KeyEvent.KEYCODE_BUTTON_Y;
   case "L1": return KeyEvent.KEYCODE_BUTTON_L1; case "R1": return KeyEvent.KEYCODE_BUTTON_R1;
   case "L2": return KeyEvent.KEYCODE_BUTTON_L2; case "R2": return KeyEvent.KEYCODE_BUTTON_R2;
   case "THUMBL": return KeyEvent.KEYCODE_BUTTON_THUMBL; case "THUMBR": return KeyEvent.KEYCODE_BUTTON_THUMBR;
   case "START": return KeyEvent.KEYCODE_BUTTON_START; case "SELECT": return KeyEvent.KEYCODE_BUTTON_SELECT;
   case "UP": return KeyEvent.KEYCODE_DPAD_UP; case "DOWN": return KeyEvent.KEYCODE_DPAD_DOWN;
   case "LEFT": return KeyEvent.KEYCODE_DPAD_LEFT; case "RIGHT": return KeyEvent.KEYCODE_DPAD_RIGHT;
   default: return -1;
  }
 }

 private void sendKey(int code, int action) {
  long t = SystemClock.uptimeMillis();
  act.dispatchKeyEvent(new KeyEvent(t, t, action, code, 0, 0, KeyEvent.KEYCODE_UNKNOWN, 0, 0, SRC));
 }

 private void sendAxes() {
  long t = SystemClock.uptimeMillis();
  MotionEvent.PointerProperties[] pp = { new MotionEvent.PointerProperties() }; pp[0].id = 0; pp[0].toolType = MotionEvent.TOOL_TYPE_UNKNOWN;
  MotionEvent.PointerCoords[] pc = { new MotionEvent.PointerCoords() };
  pc[0].setAxisValue(MotionEvent.AXIS_X, lx); pc[0].setAxisValue(MotionEvent.AXIS_Y, ly);
  pc[0].setAxisValue(MotionEvent.AXIS_Z, rx); pc[0].setAxisValue(MotionEvent.AXIS_RZ, ry);
  pc[0].setAxisValue(MotionEvent.AXIS_LTRIGGER, lt); pc[0].setAxisValue(MotionEvent.AXIS_RTRIGGER, rt);
  MotionEvent e = MotionEvent.obtain(t, t, MotionEvent.ACTION_MOVE, 1, pp, pc, 0, 0, 1f, 1f, 0, 0, SRC, 0);
  act.dispatchGenericMotionEvent(e); e.recycle();
 }

 /* Resend the held axes every 50 ms for `ms`, then release them and continue. */
 private void holdAxes(long ms, Runnable release) {
  final long end = SystemClock.uptimeMillis() + ms;
  h.post(new Runnable() { public void run() {
   if (SystemClock.uptimeMillis() >= end) { release.run(); sendAxes(); h.post(VirtualPad.this::next); return; }
   sendAxes(); h.postDelayed(this, 50);
  }});
 }

 private void next() {
  if (pc >= steps.size()) { running = false; Log.i(TAG, "vpad done"); return; }
  String s = steps.get(pc++); String[] a = s.split("\\s+"); Log.i(TAG, "vpad " + pc + "/" + steps.size() + " " + s);
  try {
   float sec;
   switch (a[0].toLowerCase(Locale.ROOT)) {
    case "wait": h.postDelayed(this::next, (long) (Float.parseFloat(a[1]) * 1000)); return;
    case "press": { int k = key(a[1]); if (k < 0) break; sendKey(k, KeyEvent.ACTION_DOWN); h.postDelayed(() -> { sendKey(k, KeyEvent.ACTION_UP); next(); }, 80); return; }
    case "hold": { int k = key(a[1]); if (k < 0) break; sendKey(k, KeyEvent.ACTION_DOWN); h.postDelayed(() -> { if (act instanceof WalkActivity) Log.i(TAG, "vpad hold " + a[1] + " block=" + ((WalkActivity) act).padBlock()); sendKey(k, KeyEvent.ACTION_UP); h.postDelayed(() -> { if (act instanceof WalkActivity) Log.i(TAG, "vpad released " + a[1] + " block=" + ((WalkActivity) act).padBlock()); next(); }, 300); }, (long) (Float.parseFloat(a[2]) * 1000)); return; }
    case "stick": lx = Float.parseFloat(a[1]); ly = Float.parseFloat(a[2]); sec = Float.parseFloat(a[3]); holdAxes((long) (sec * 1000), () -> { lx = 0; ly = 0; }); return;
    case "look": rx = Float.parseFloat(a[1]); ry = Float.parseFloat(a[2]); sec = Float.parseFloat(a[3]); holdAxes((long) (sec * 1000), () -> { rx = 0; ry = 0; }); return;
    case "lt": lt = 1f; holdAxes((long) (Float.parseFloat(a[1]) * 1000), () -> lt = 0); return;
    case "rt": rt = 1f; holdAxes((long) (Float.parseFloat(a[1]) * 1000), () -> rt = 0); return;
    case "seek": { final long end = SystemClock.uptimeMillis() + (long) (Float.parseFloat(a[1]) * 1000); h.post(new Runnable() { long lastHit; public void run() {
     if (SystemClock.uptimeMillis() >= end) { lx = 0; ly = 0; sendAxes(); h.post(VirtualPad.this::next); return; }
     float[] s = ((WalkActivity) act).seekStick();
     if (s == null || s[2] < 2.2f) { lx = 0; ly = 0; } else { lx = s[0]; ly = s[1]; }
     sendAxes();
     if (s != null && s[2] < 2.5f && SystemClock.uptimeMillis() - lastHit > 600) { lastHit = SystemClock.uptimeMillis(); sendKey(KeyEvent.KEYCODE_BUTTON_X, KeyEvent.ACTION_DOWN); h.postDelayed(() -> sendKey(KeyEvent.KEYCODE_BUTTON_X, KeyEvent.ACTION_UP), 80); }
     h.postDelayed(this, 50); } }); return; }
    case "log": Log.i(TAG, "vpad mark " + s.substring(3).trim()); break;
    default: Log.w(TAG, "vpad unknown step: " + s);
   }
  } catch (RuntimeException e) { Log.w(TAG, "vpad bad step '" + s + "': " + e); }
  h.post(this::next);
 }
}
