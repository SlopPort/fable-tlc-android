// Frida hooks for a bot-driven Fable PC session. Load into a process started by
// `python bot.py start` (created suspended in the game folder), then `python bot.py resume <pid>`.
//  1. IDirect3D9::CreateDevice -> forces windowed mode, so the game keeps rendering without focus.
//  2. IDirect3DDevice9::Present on the real device -> on request saves the back buffer (bot "shot").
//  3. DirectInput8 devices -> keyboard/mouse state comes from the bot's control file.
//  4. GetForegroundWindow/GetFocus -> always the game window.
var TMP = 'C:\\Users\\USER\\AppData\\Local\\Temp\\';
var CTRL = TMP + 'fable_bot_keys.txt', REQ = TMP + 'fable_bot_shot.req', OUT = TMP + 'fable_bot_shot.bmp';
var k32 = Process.getModuleByName('kernel32.dll');
var attrs = new NativeFunction(k32.getExportByName('GetFileAttributesA'), 'uint', ['pointer'], 'stdcall');
var del = new NativeFunction(k32.getExportByName('DeleteFileA'), 'int', ['pointer'], 'stdcall');
var reqPath = Memory.allocAnsiString(REQ), outPath = Memory.allocAnsiString(OUT);
function call(obj, idx, ret, args) { return new NativeFunction(obj.readPointer().add(idx * 4).readPointer(), ret, ['pointer'].concat(args), 'stdcall'); }

// ---- input ----
// Polled state (GetDeviceState) and buffered events (GetDeviceData) are both synthesised from the control file.
var keys = new Uint8Array(256), btn = [0, 0], mdx = 0, mdy = 0, lastText = '';
var kinds = {}, queues = {}, stats = {}, seq = 1;   // device pointer -> 'k' | 'm' | 'other'
function push(kind, ofs, data) { Object.keys(kinds).forEach(function (d) { if (kinds[d] === kind) { var q = queues[d]; q.push([ofs, data]); if (q.length > 64) q.shift(); } }); }
setInterval(function () {
  var t; try { t = File.readAllText(CTRL).trim(); } catch (e) { return; }
  if (t === lastText) return; lastText = t;
  var nk = new Uint8Array(256), nb = [0, 0];
  t.split(',').forEach(function (s) { s = s.trim(); if (!s) return;
    if (s === 'lmb') nb[0] = 0x80; else if (s === 'rmb') nb[1] = 0x80;
    else if (s.indexOf('mx=') === 0) { var dx = parseInt(s.slice(3)); mdx += dx; push('m', 0, dx); }
    else if (s.indexOf('my=') === 0) { var dy = parseInt(s.slice(3)); mdy += dy; push('m', 4, dy); }
    else nk[parseInt(s, 16) & 0xff] = 0x80; });
  for (var i = 0; i < 256; i++) if (nk[i] !== keys[i]) push('k', i, nk[i]);
  for (var j = 0; j < 2; j++) if (nb[j] !== btn[j]) push('m', 12 + j, nb[j]);
  keys = nk; btn = nb;
}, 15);
var hooked = {};
function count(dev, what) { var k = (kinds[dev] || '?') + '.' + what; stats[k] = (stats[k] || 0) + 1; }
function hookInputDevice(dev, kind) {
  kinds[dev] = kind; queues[dev] = [];
  var vt = dev.readPointer(), acq = vt.add(28).readPointer(), gds = vt.add(36).readPointer(), gdd = vt.add(40).readPointer();
  if (!hooked[acq]) { hooked[acq] = 1; Interceptor.replace(acq, new NativeCallback(function () { return 0; }, 'int', ['pointer'], 'stdcall')); }
  if (!hooked[gds]) { hooked[gds] = 1;
    Interceptor.replace(gds, new NativeCallback(function (self, size, buf) {
      count(self, 'state' + size); buf.writeByteArray(new Uint8Array(size).buffer);
      if (kinds[self] === 'k' && size === 256) buf.writeByteArray(keys.buffer);
      else if (kinds[self] === 'm') { buf.writeS32(mdx); buf.add(4).writeS32(mdy); buf.add(12).writeU8(btn[0]); buf.add(13).writeU8(btn[1]); mdx = mdy = 0; }
      return 0; }, 'int', ['pointer', 'uint', 'pointer'], 'stdcall')); }
  if (!hooked[gdd]) { hooked[gdd] = 1;
    Interceptor.replace(gdd, new NativeCallback(function (self, cb, data, inout, flags) {
      count(self, 'data' + cb);
      var q = queues[self] || [], n = Math.min(inout.readU32(), q.length);
      for (var i = 0; i < n && !data.isNull(); i++) { var e = data.add(i * cb);
        e.writeU32(q[i][0]); e.add(4).writeS32(q[i][1]); e.add(8).writeU32(Date.now() & 0x7fffffff); e.add(12).writeU32(seq++); if (cb >= 20) e.add(16).writeU32(0); }
      if (!(flags & 1)) q.splice(0, n);   // DIGDD_PEEK keeps events
      inout.writeU32(n); return 0; }, 'int', ['pointer', 'uint', 'pointer', 'pointer', 'uint'], 'stdcall')); }
}
setTimeout(function () { send({input_stats: stats}); }, 40000);
setTimeout(function () { send({input_stats: stats}); }, 120000);
var di8 = Module.load('dinput8.dll');
Interceptor.attach(di8.getExportByName('DirectInput8Create'), {
  onEnter: function (a) { this.out = a[3]; },
  onLeave: function (r) { if (r.toInt32() !== 0) return;
    var di = this.out.readPointer(), cd = di.readPointer().add(12).readPointer();
    if (hooked[cd]) return; hooked[cd] = 1;
    Interceptor.attach(cd, { onEnter: function (a) { this.pdev = a[2]; this.guid = a[1].readU32(); },
      onLeave: function (r2) { if (r2.toInt32() !== 0) return;
        var kind = this.guid === 0x6F1D2B61 ? 'k' : this.guid === 0x6F1D2B60 ? 'm' : 'other';
        hookInputDevice(this.pdev.readPointer(), kind); send({input: kind}); } }); }
});

// ---- graphics ----
var d3d9 = Module.load('d3d9.dll'), gameWnd = ptr(0);
var save = null;
function hookDevice(dev) {
  var present = dev.readPointer().add(17 * 4).readPointer();
  if (hooked[present]) return; hooked[present] = 1;
  if (!save) save = new NativeFunction(Module.load('d3dx9_25.dll').getExportByName('D3DXSaveSurfaceToFileA'), 'int', ['pointer', 'int', 'pointer', 'pointer', 'pointer'], 'stdcall');
  Interceptor.attach(present, { onEnter: function (a) {
    if (attrs(reqPath) === 0xffffffff) return;
    var ps = Memory.alloc(4);
    if (call(a[0], 18, 'int', ['uint', 'uint', 'uint', 'pointer'])(a[0], 0, 0, 0, ps) === 0) {
      var s = ps.readPointer(); send({shot: save(outPath, 0, s, ptr(0), ptr(0))}); call(s, 2, 'uint', [])(s);
    }
    del(reqPath); } });
  send({graphics: 'present hooked'});
}
Interceptor.attach(d3d9.getExportByName('Direct3DCreate9'), { onLeave: function (r) {
  var cd = r.readPointer().add(16 * 4).readPointer();
  if (hooked[cd]) return; hooked[cd] = 1;
  Interceptor.attach(cd, {
    onEnter: function (a) { var pp = a[5]; gameWnd = a[3];
      pp.add(32).writeU32(1);   // Windowed = TRUE
      pp.add(48).writeU32(0);   // FullScreen_RefreshRateInHz must be 0 when windowed
      this.out = a[6]; send({createDevice: 'forced windowed', w: pp.readU32(), h: pp.add(4).readU32()}); },
    onLeave: function (r2) { send({createDeviceResult: r2.toInt32()}); if (r2.toInt32() === 0) hookDevice(this.out.readPointer()); } });
} });

// ---- focus ----
var u32 = Process.getModuleByName('user32.dll');
['GetForegroundWindow', 'GetFocus', 'GetActiveWindow'].forEach(function (n) {
  Interceptor.attach(u32.getExportByName(n), { onLeave: function (r) { if (!gameWnd.isNull()) r.replace(gameWnd); } });
});
send({fable_hooks: 'armed'});
