"""Step 426: meshes referred to by BUILDING definitions (the port drew only the first one).
python tools/fabledecomp/building_parts.py <data dir> > docs/reference/BUILDING_PARTS.txt"""
import struct,sys,zlib,re
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[2]))
from world_inventory import definition_index
from tools.audit_engine_alpha import payload
root=Path(sys.argv[1]);data=(root/"CompiledDefs/game.bin").read_bytes()
D=definition_index(root/"CompiledDefs/names.bin",root/"CompiledDefs/game.bin")["definitions"]
tag=lambda n:struct.pack("<I",zlib.crc32(n.encode(),0xffffffff)^0xffffffff)
# bank index: {u32 42, u32 id, u32 type, ... name} entries of graphics.big
g=(root/"graphics/graphics.big").read_bytes();M={}
for m in re.finditer(rb"\x2a\0\0\0(....)(....)(....)(....)(....)(....)",g,re.S):
    i,kind,size,off,crc,n=struct.unpack("<6I",b"".join(m.groups()))
    if 4<n<100 and i<60000:
        s=g[m.end():m.end()+n]
        if s.startswith(b"MESH_"):M[i]=s.decode()
print("# meshes",len(M))
wad=(root/"Levels/FinalAlbion.wad").read_bytes().decode("latin1")
used=set(re.findall(r'DefinitionType "(BUILDING_\w+)"',wad))
for k,v in sorted(D.items()):
    if k not in used or v["global_index"] is None:continue
    b=payload(data,v["global_index"])[0];a=b.find(tag("Graphic"))
    if a<0:continue
    refs=[(o,M[r]) for o in range(len(b)-3) for r in [struct.unpack_from("<I",b,o)[0]] if r in M and r>200]
    print(k,len(b),a,refs)
    if "-x" in sys.argv and re.search(sys.argv[sys.argv.index("-x")+1],k):print(b.hex())
