// Frida: screenshots straight from Fable's D3D9 back buffer (PrintWindow returns black for D3D).
// The bot creates REQ; on the next Present the frame is saved to OUT (BMP) and REQ is deleted.
var REQ = 'C:/Users/USER/AppData/Local/Temp/fable_bot_shot.req', OUT = 'C:/Users/USER/AppData/Local/Temp/fable_bot_shot.bmp';
var d3d9 = Process.getModuleByName('d3d9.dll'), d3dx = Process.getModuleByName('d3dx9_25.dll');
var save = new NativeFunction(d3dx.getExportByName('D3DXSaveSurfaceToFileA'), 'int', ['pointer', 'int', 'pointer', 'pointer', 'pointer'], 'stdcall');
var create9 = new NativeFunction(d3d9.getExportByName('Direct3DCreate9'), 'pointer', ['uint'], 'stdcall');
var u32 = Process.getModuleByName('user32.dll');
var getDesk = new NativeFunction(u32.getExportByName('GetDesktopWindow'), 'pointer', [], 'stdcall');
var del = new NativeFunction(Process.getModuleByName('kernel32.dll').getExportByName('DeleteFileA'), 'int', ['pointer'], 'stdcall');
var reqPath = Memory.allocAnsiString(REQ.replace(/\//g, '\\')), outPath = Memory.allocAnsiString(OUT.replace(/\//g, '\\'));
// dummy device to reach the shared IDirect3DDevice9 vtable
var d3d = create9(32), cd = new NativeFunction(d3d.readPointer().add(16 * 4).readPointer(), 'int',
  ['pointer', 'uint', 'uint', 'pointer', 'uint', 'pointer', 'pointer'], 'stdcall');
var findW = new NativeFunction(u32.getExportByName('FindWindowW'), 'pointer', ['pointer', 'pointer'], 'stdcall');
var gameWnd = findW(ptr(0), Memory.allocUtf16String('D3DProxyWindow'));
var pp = Memory.alloc(56); pp.writeU32(64); pp.add(4).writeU32(64); pp.add(8).writeU32(22); pp.add(12).writeU32(1); pp.add(24).writeU32(1); /* SwapEffect DISCARD */ pp.add(28).writePointer(gameWnd); pp.add(32).writeU32(1); /* Windowed */
var ppdev = Memory.alloc(4);
var hr = cd(d3d, 0, 4 /* NULLREF: the only type that can be created from the hook thread; shares the device vtable */, gameWnd, 0x20 /* SOFTWARE_VP */, pp, ppdev);
send({dummyDevice: hr, wnd: gameWnd});
if (hr !== 0) throw new Error('dummy device failed');
var vt = ppdev.readPointer().readPointer(), present = vt.add(17 * 4).readPointer(), getBB = vt.add(18 * 4).readPointer();
var getBackBuffer = new NativeFunction(getBB, 'int', ['pointer', 'uint', 'uint', 'uint', 'pointer'], 'stdcall');
var fs = Process.getModuleByName('kernel32.dll').getExportByName('GetFileAttributesA');
var attrs = new NativeFunction(fs, 'uint', ['pointer'], 'stdcall');
var presents = 0;
Interceptor.attach(present, { onEnter: function (a) {
  if (presents++ === 0) send({firstPresent: a[0]});
  if (attrs(reqPath) === 0xffffffff) return;
  var ps = Memory.alloc(4);
  if (getBackBuffer(a[0], 0, 0, 0, ps) === 0) {
    var s = ps.readPointer(), r = save(outPath, 0 /* BMP */, s, ptr(0), ptr(0));
    new NativeFunction(s.readPointer().add(2 * 4).readPointer(), 'uint', ['pointer'], 'stdcall')(s); // Release
    send({shot: r});
  } else send({shot: 'GetBackBuffer failed'});
  if (0) {
  }
  del(reqPath);
} });
send({capture_hook: 'armed'});
