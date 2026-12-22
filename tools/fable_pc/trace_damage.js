// Frida: logs every creature health change (Thing::AddHealth, vtable +0xEC) with its call chain.
// Thing layout (decompiled): +0xB0 health, +0xB4 max health.
var F = Process.getModuleByName('Fable.exe'), VT = [0x12457fc, 0x125ac0c], seen = {};
function rva(p) { return ptr(p).sub(F.base).add(0x400000); }
VT.forEach(function (v) {
  var fn = F.base.add(v - 0x400000 + 0xec).readPointer(); if (seen[fn]) return; seen[fn] = 1;
  Interceptor.attach(fn, { onEnter: function (a) {
    var t = this.context.ecx, delta = a[0]; var f = Memory.alloc(4); f.writePointer(delta);
    var esp = this.context.esp, stack = [];
    for (var i = 0; i < 400 && stack.length < 24; i++) { var r = esp.add(i * 4).readPointer(), x = r.sub(F.base).toUInt32();
      if (x > 0x1000 && x < 0xe00000) { try { if (r.sub(5).readU8() === 0xe8 || r.sub(2).readU8() === 0xff || r.sub(3).readU8() === 0xff || r.sub(6).readU8() === 0xff) stack.push(rva(r).toString()); } catch (e) {} } }
    var d = f.readFloat(); if (Math.abs(d) < 0.05) return;
    send({addHealth: d, thing: t, hp: t.add(0xb0).readFloat(), max: t.add(0xb4).readFloat(), stack: stack.join(' ')}); } });
  send({hooked: rva(fn)});
});
