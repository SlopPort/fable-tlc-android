"""Step 425: values of the boss definitions in game.bin (field names: FableDecomp struct layouts, MIT).
python tools/fabledecomp/boss_defs.py <data dir> > docs/reference/BOSS_DEFS.txt"""
import struct,sys,zlib
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[2]))
from world_inventory import definition_index
from tools.audit_engine_alpha import payload
root=Path(sys.argv[1]);L={}
for l in open("D:/gry/Fablr/FableDecomp/ghidra_out/struct_layouts_egor.tsv",encoding="utf-8",errors="replace"):
    q=l.rstrip("\n").split("\t")
    if len(q)>4 and q[4]!="_padding_" and any(k in q[0] for k in("Dragon","JackOfBladesBattle","Kraken")) and q[0].endswith("Def"):L.setdefault(q[0],[]).append((q[3],q[4]))
tag=lambda n:struct.pack("<I",zlib.crc32(n.encode(),0xffffffff)^0xffffffff)
data=(root/"CompiledDefs/game.bin").read_bytes()
D=definition_index(root/"CompiledDefs/names.bin",root/"CompiledDefs/game.bin")["definitions"]
D=D.values() if isinstance(D,dict) else D
print("#",{k:len(v) for k,v in L.items()})
if "-k" in sys.argv:print(list(D)[:2])
i=-1
while True:
    i+=1
    try:b=payload(data,i)[0]
    except (IndexError,ValueError,struct.error):
        if i>40000:break
        continue
    for c,fs in L.items():
        if len(fs)<1:continue
        hit=[(t,n,b.find(tag(n))) for t,n in fs]
        if sum(h[2]>=0 for h in hit)>=max(1,len(fs)*2//3) and hit[0][2]>=0:
            print("\n%s  index %d"%(c,i))
            for t,n,o in hit:
                if o>=0:
                    raw=b[o+4:o+8];print("  %s = %s"%(n,round(struct.unpack("<f",raw)[0],4) if t=="float" else struct.unpack("<i",raw)[0] if t=="long" else b[o+4:o+40].hex()))
