"""Step 425: damage and radius of explosion definitions (THING record -> CExplosionDef component).
python tools/fabledecomp/explosions.py <data dir> name..."""
import struct,sys,zlib
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[2]))
from world_inventory import definition_index
from tools.audit_engine_alpha import payload
root=Path(sys.argv[1]);data=(root/"CompiledDefs/game.bin").read_bytes()
D=definition_index(root/"CompiledDefs/names.bin",root/"CompiledDefs/game.bin")["definitions"]
tag=lambda n:struct.pack("<I",zlib.crc32(n.encode(),0xffffffff)^0xffffffff)
R={};bad=0;i=-1
while bad<50:
    i+=1
    try:b=payload(data,i)[0];bad=0
    except Exception:bad+=1;continue
    r=b.find(tag("ExplosionRadius"));d=b.find(tag("Damage"))
    if r>=0 and d>=0:
        R[i]=dict(damage=round(struct.unpack_from("<f",b,d+4)[0],2),radius=round(struct.unpack_from("<f",b,r+4)[0],2))
        k=b.find(tag("ExplosionShouldKnockdown"));R[i]["knockdown"]=b[k+4] if k>=0 else None
print("# explosion components:",len(R))
for n in sys.argv[2:]:
    for k,v in D.items():
        if n in k.upper():
            j=v["global_index"]
            if j is None:continue
            b=payload(data,j)[0]
            print(k,j,[(o,r) for o in range(len(b)-3) for r in [struct.unpack_from("<I",b,o)[0]] if r in R and r>2000],[R[r] for o in range(len(b)-3) for r in [struct.unpack_from("<I",b,o)[0]] if r in R and r>2000])
