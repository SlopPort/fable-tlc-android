// Frida tracer (no hardware watchpoints: those crashed Fable after unload).
// Snapshots float fields in rw memory, then every TICK ms narrows the set:
//   round 1 (idle):   drop everything that changed without input
//   later rounds:     keep fields that never increased and dropped at least once
// Drive the game between ticks with tools/fable_pc/bot.py (e.g. "routine punch 4").
var TICK = 12000, MIN = 0.5, MAX = 2000;
function ok(v) { return v >= MIN && v <= MAX && Math.abs(v * 4 - Math.round(v * 4)) < 1e-4; }
var c = [];
Process.enumerateRanges('rw-').forEach(function (r) {
  if (r.size > 256 * 1024 * 1024) return;
  try { var b = new Float32Array(r.base.readByteArray(r.size));
    for (var i = 0; i < b.length; i++) if (ok(b[i])) c.push({a: r.base.add(i * 4), v: b[i], v0: b[i], d: 0});
  } catch (e) {}
});
send({round: 0, n: c.length});
var round = 0;
setInterval(function () {
  round++;
  var next = [];
  c.forEach(function (e) {
    var v; try { v = e.a.readFloat(); } catch (x) { return; }
    if (round === 1) { if (v === e.v) next.push(e); return; }
    if (!ok(v) || v > e.v) return;
    if (v < e.v) e.d++;
    e.v = v; next.push(e);
  });
  c = next;
  var dropped = c.filter(function (e) { return e.d > 0; });
  send({round: round, n: c.length, dropped: dropped.length,
        top: dropped.sort(function (x, y) { return y.d - x.d; }).slice(0, 30)
                    .map(function (e) { return e.a + ' ' + e.v0 + '->' + e.v + ' x' + e.d; })});
}, TICK);
