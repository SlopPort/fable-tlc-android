"""Step 293: CCreatureStatsDef (general XP on kill = 4th field, struct +0x34) per CREATURE definition.
python tools/dump_creature_stats.py <data dir> [name filter ...]"""
import struct, sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
from world_inventory import definition_index
from tools.audit_engine_alpha import payload
root = Path(sys.argv[1]); want = sys.argv[2:]
idx = definition_index(root/'CompiledDefs/names.bin', root/'CompiledDefs/game.bin')['definitions']
data = (root/'CompiledDefs/game.bin').read_bytes()
raw = lambda i: payload(data, i)[0]
FIRST = struct.pack('<I', 0x37bb8009)   # first field tag of CCreatureStatsDef
CREATURE_DEF = 0xc289b4f7               # component slot holding CCreatureDef, which embeds the stats
for n, v in sorted(idx.items()):
    if v['class'] != 'CREATURE' or (want and not any(w in n for w in want)): continue
    p = raw(v['global_index'])
    for i in range(p[3]):
        tag, sub = struct.unpack_from('<II', p, 5+12*i)
        if tag.to_bytes(4, 'little') != CREATURE_DEF.to_bytes(4, 'big'): continue
        q = raw(sub); at = q.find(FIRST)
        if at >= 0: print(n, 'xp', struct.unpack_from('<I', q, at+4+24)[0])
