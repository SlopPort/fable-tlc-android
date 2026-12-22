import sys,struct,zlib
sys.path[:0]=["D:/gry/Fablr/Fable The Lost Chapters/SlopPort"]
from pathlib import Path
from tools.audit_engine_alpha import payload
from world_inventory import definition_index
R=Path("D:/gry/Fablr/Fable The Lost Chapters/data/CompiledDefs")
tag=lambda n:struct.pack("<I",zlib.crc32(n.encode(),0xffffffff)^0xffffffff)
t=tag("ArenaNumberOfWavesRound1");t2=tag("ArenaRounds")
for f in R.glob("*.bin"):
  d=f.read_bytes();print(f.name,len(d),d.find(t),d.find(t2))
for nm in ("game.bin","script.bin"):
  if not (R/nm).exists():continue
  try:
    ix=definition_index(R/"names.bin",R/nm)["definitions"];data=(R/nm).read_bytes()
  except Exception as e:print(nm,e);continue
  print(nm,len(ix))
  for k,v in ix.items():
    try:p,_=payload(data,v["global_index"])
    except Exception:continue
    if p.find(t)>=0 or p.find(t2)>=0:
      print("FOUND",nm,k,len(p));open("D:/gry/Fablr/fable_decomp/scriptdef.bin","wb").write(p)
