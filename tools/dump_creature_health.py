"""Step 283: print a named float field of creature definitions from game.bin.
Field tags are CRC32 of the field name with init 0xffffffff and NO final xor
(= zlib.crc32(name, 0xffffffff) ^ 0xffffffff), e.g. 'Creatures' -> 0xc50c0369."""
import struct, sys, zlib
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
from world_inventory import definition_index
from tools.audit_engine_alpha import payload
root, field, defs = Path(sys.argv[1]), sys.argv[2], sys.argv[3:]
tag = struct.pack('<I', zlib.crc32(field.encode(), 0xffffffff) ^ 0xffffffff)
idx = definition_index(root/'CompiledDefs/names.bin', root/'CompiledDefs/game.bin')['definitions']
data = (root/'CompiledDefs/game.bin').read_bytes()
for d in defs:
    p, _ = payload(data, idx[d]['global_index']); i = p.find(tag)
    print(d, field, struct.unpack_from('<f', p, i+4)[0] if i >= 0 else None)
