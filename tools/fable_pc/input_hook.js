// Frida: feeds Fable synthetic DirectInput state so the bot works without window focus.
// Load at spawn (before DirectInput8Create). The bot writes the control file:
//   one line, comma separated: DIK scancodes in hex (e.g. "11,2a") and/or lmb,rmb, and "mx=<dx>,my=<dy>".
var CTRL = 'C:/Users/USER/AppData/Local/Temp/fable_bot_keys.txt';
var keys = new Uint8Array(256), lmb = 0, rmb = 0, mdx = 0, mdy = 0, hwnd = ptr(0);
function poll() {
  try { var t = File.readAllText(CTRL).trim(); } catch (e) { t = ''; }
  keys.fill(0); lmb = rmb = 0; mdx = mdy = 0;
  t.split(',').forEach(function (s) { s = s.trim(); if (!s) return;
    if (s === 'lmb') lmb = 0x80; else if (s === 'rmb') rmb = 0x80;
    else if (s.indexOf('mx=') === 0) mdx = parseInt(s.slice(3)); else if (s.indexOf('my=') === 0) mdy = parseInt(s.slice(3));
    else keys[parseInt(s, 16) & 0xff] = 0x80; });
}
setInterval(poll, 30);
var hooked = {};
function hookDevice(dev) {
  var vt = dev.readPointer();
  var acq = vt.add(7 * 4).readPointer(), gds = vt.add(9 * 4).readPointer(), gdd = vt.add(10 * 4).readPointer();
  if (!hooked[acq]) { hooked[acq] = 1; Interceptor.replace(acq, new NativeCallback(function () { return 0; }, 'int', ['pointer'], 'stdcall')); }
  if (!hooked[gds]) { hooked[gds] = 1;
    var orig = new NativeFunction(gds, 'int', ['pointer', 'uint', 'pointer'], 'stdcall');
    Interceptor.replace(gds, new NativeCallback(function (self, size, buf) {
      orig(self, size, buf); // may fail without focus; we overwrite anyway
      if (size === 256) buf.writeByteArray(keys.buffer);
      else if (size === 16 || size === 20) { // DIMOUSESTATE / DIMOUSESTATE2
        buf.writeS32(mdx); buf.add(4).writeS32(mdy); buf.add(8).writeS32(0);
        buf.add(12).writeU8(lmb); buf.add(13).writeU8(rmb); mdx = mdy = 0; }
      return 0; }, 'int', ['pointer', 'uint', 'pointer'], 'stdcall'));
  }
  if (!hooked[gdd]) { hooked[gdd] = 1; // buffered data: report "no events" so polled state is used
    Interceptor.replace(gdd, new NativeCallback(function (self, cb, data, inout, flags) {
      if (!inout.isNull()) inout.writeU32(0); return 0; }, 'int', ['pointer', 'uint', 'pointer', 'pointer', 'uint'], 'stdcall'));
  }
}
var DI8 = Module.load('dinput8.dll'), U32 = Process.getModuleByName('user32.dll');
// Works when attached after the game started: create our own keyboard device to reach the shared vtable.
var create = new NativeFunction(DI8.getExportByName('DirectInput8Create'), 'int', ['pointer', 'uint', 'pointer', 'pointer', 'pointer'], 'stdcall');
function guid(s) { var b = Memory.alloc(16), p = s.replace(/-/g, '');
  b.writeU32(parseInt(p.slice(0, 8), 16)); b.add(4).writeU16(parseInt(p.slice(8, 12), 16)); b.add(6).writeU16(parseInt(p.slice(12, 16), 16));
  for (var k = 0; k < 8; k++) b.add(8 + k).writeU8(parseInt(p.slice(16 + 2 * k, 18 + 2 * k), 16)); return b; }
var IID_IDirectInput8A = guid('BF798030-483A-4DA2-AA99-5D64ED369700'), GUID_SysKeyboard = guid('6F1D2B61-D5A0-11CF-BFC7-444553540000');
var hinst = Process.getModuleByName('Fable.exe').base, ppdi = Memory.alloc(4);
var hr = create(hinst, 0x0800, IID_IDirectInput8A, ppdi, ptr(0));
var di = ppdi.readPointer(), cd = new NativeFunction(di.readPointer().add(3 * 4).readPointer(), 'int', ['pointer', 'pointer', 'pointer', 'pointer'], 'stdcall');
var ppdev = Memory.alloc(4), hr2 = cd(di, GUID_SysKeyboard, ppdev, ptr(0));
send({create: hr, createDevice: hr2});
if (hr2 === 0) { hookDevice(ppdev.readPointer()); send({device: 'vtable hooked'}); }
// pretend Fable always has focus
['GetForegroundWindow', 'GetFocus'].forEach(function (n) {
  Interceptor.attach(U32.getExportByName(n), { onLeave: function (r) {
    if (hwnd.isNull()) { var fw = new NativeFunction(U32.getExportByName('FindWindowW'), 'pointer', ['pointer', 'pointer'], 'stdcall');
      hwnd = fw(ptr(0), Memory.allocUtf16String('Fable - The Lost Chapters ')); }
    if (!hwnd.isNull()) r.replace(hwnd); } });
});
send({input_hook: 'armed'});
