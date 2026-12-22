"""Step 288: dump every recognised field of a game.bin definition.
Field tag = zlib.crc32(name, 0xffffffff) ^ 0xffffffff; names come from
tools/fable_field_hashes.json (every string and string suffix in Fable.exe .rdata/.data)."""
import json, struct, sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
from world_inventory import definition_index
from tools.audit_engine_alpha import payload
HT = {int(k, 16): v for k, v in json.load(open(Path(__file__).with_name('fable_field_hashes.json'))).items()}
root = Path(sys.argv[1])
idx = definition_index(root/'CompiledDefs/names.bin', root/'CompiledDefs/game.bin')['definitions']
data = (root/'CompiledDefs/game.bin').read_bytes()
for name in sys.argv[2:]:
    p, _ = payload(data, idx[name]['global_index']) if not name.isdigit() else payload(data, int(name))
    print('==', name, len(p))
    for i in range(len(p) - 7):
        t = struct.unpack_from('<I', p, i)[0]
        if t in HT:
            print(f"  {i:4} {HT[t]:40} f={struct.unpack_from('<f', p, i+4)[0]:.6g} i={struct.unpack_from('<i', p, i+4)[0]}")
