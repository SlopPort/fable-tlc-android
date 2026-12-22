"""Step 280: decode CREATURE_GENERATION_FAMILY members (game.bin) for given family names."""
import struct, sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
from world_inventory import definition_index
from tools.audit_engine_alpha import payload
root = Path(sys.argv[1]); fams = sys.argv[2:]
idx = definition_index(root/'CompiledDefs/names.bin', root/'CompiledDefs/game.bin')['definitions']
by_index = {v['global_index']: k for k, v in idx.items()}
data = (root/'CompiledDefs/game.bin').read_bytes()
for f in fams:
    p, _ = payload(data, idx[f]['global_index'])
    at = p.find(struct.pack('<I', 0xc50c0369))
    n = struct.unpack_from('<I', p, at+4)[0]
    members = [by_index.get(struct.unpack_from('<I', p, at+8+4*i)[0], '?') for i in range(n)]
    t = p.find(struct.pack('<I', 0x8e4f3a87)); lvl = struct.unpack_from('<I', p, t+4)[0] if t >= 0 else None
    print(f, 'level', lvl, '=', '+'.join(members))
