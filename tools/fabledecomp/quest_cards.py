"""Step 420: print the original rewards (gold, renown) of every quest card in game.bin.
Field names: quest card def from FableDecomp (MIT); tags = CRC32 without the final xor (see dump_creature_health.py).
The OBJECT_QUEST_CARD_* definitions point to an unnamed def (by global index) that holds the rewards.
Usage: python quest_cards.py <data folder>"""
import struct, sys, zlib
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent.parent.parent))
from world_inventory import definition_index
R = Path(sys.argv[1]) / "CompiledDefs"
d = (R / "game.bin").read_bytes()
ix = definition_index(R / "names.bin", R / "game.bin")["definitions"]
tag = lambda n: struct.pack("<I", zlib.crc32(n.encode(), 0xffffffff) ^ 0xffffffff)
at = 13 + struct.unpack_from("<I", d, 9)[0] * 12
ch = struct.unpack_from("<I", d, at)[0]
rows = [struct.unpack_from("<II", d, at + 4 + i * 8) for i in range(ch)]
base = at + 8 + ch * 8
P = {}
for (a, o), (b, e) in zip(rows, rows[1:]):
    raw = zlib.decompress(d[base + o:base + e]); n = b - a
    off = list(struct.unpack_from("<%dH" % n, raw)) + [len(raw)]
    for k in range(n): P[a + k] = raw[off[k]:off[k + 1]]
val = lambda p, f: struct.unpack_from("<i", p, p.find(tag(f)) + 4)[0] if p.find(tag(f)) >= 0 else None
cards = {i: p for i, p in P.items() if val(p, "GoldReward") is not None}
for name in sorted(ix):
    if "QUEST_CARD" not in name: continue
    p = P[ix[name]["global_index"]]
    refs = {struct.unpack_from("<I", p, k)[0] for k in range(len(p) - 3)} & cards.keys()
    for i in refs:
        c = cards[i]; print(name, "gold", val(c, "GoldReward"), "renown", val(c, "RenownReward"), "def", i)
