"""Step 426: meshes no definition refers to, next to the placed BUILDING mesh of the same family (parts the port did not draw).
python tools/fabledecomp/orphan_meshes.py <data dir> > docs/reference/BUILDING_ORPHANS.txt"""
import struct,sys,zlib,re
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[2]))
from world_inventory import definition_index
from tools.audit_engine_alpha import payload
root=Path(sys.argv[1]);data=(root/"CompiledDefs/game.bin").read_bytes()
D=definition_index(root/"CompiledDefs/names.bin",root/"CompiledDefs/game.bin")["definitions"]
tag=lambda n:struct.pack("<I",zlib.crc32(n.encode(),0xffffffff)^0xffffffff)
g=(root/"graphics/graphics.big").read_bytes();M={}
for m in re.finditer(rb"\x2a\0\0\0(....)(....)(....)(....)(....)(....)",g,re.S):
    i,kind,size,off,crc,n=struct.unpack("<6I",b"".join(m.groups()))
    if 4<n<100 and i<60000:
        s=g[m.end():m.end()+n]
        if s.startswith(b"MESH_"):M[i]=(s.decode(),kind,size)
ref=set();bad=0;i=-1
while bad<50:
    i+=1
    try:b=payload(data,i)[0];bad=0
    except Exception:bad+=1;continue
    t=tag("Graphic");p=b.find(t)
    while p>=0:
        if p+12<=len(b):ref.add(struct.unpack_from("<I",b,p+8)[0])
        p=b.find(t,p+1)
W=(root/"Levels/FinalAlbion.wad").read_bytes().decode("latin1")
used=set(re.findall(r'DefinitionType "(BUILDING_\w+)"',W))
for k in sorted(used):
    v=D.get(k) or next((x for n,x in D.items() if n==k),None)
    if not v or v["global_index"] is None:continue
    b=payload(data,v["global_index"])[0];p=b.find(tag("Graphic"));r=struct.unpack_from("<I",b,p+8)[0]
    if p<0 or r not in M:continue
    name=M[r][0];stem=re.sub(r"(_INT|_EXT|_WATER)?_?\d*$","",name)
    o=sorted((M[q][0],M[q][1],M[q][2],q) for q in M if q not in ref and q!=r and M[q][0].startswith(stem+"_") and "[PHYSICS]" not in M[q][0] and "LOWPOLY" not in M[q][0] and not re.search(r"_T$",M[q][0]))
    if o:print(k,name,r,"|",", ".join("%s:%d:%d"%(a,c,q) for a,_,c,q in o))
