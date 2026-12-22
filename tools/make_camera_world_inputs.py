"""Own category snapshots; no retail resource or geometry payload."""
import random,struct,sys
from pathlib import Path
rng=random.Random(96104)
def bits(v):return struct.unpack('<I',struct.pack('<f',v))[0]
rows=[]
for i in range(8192):
 mask=i%32;hits=(i//32)%16;alternate=(i//512)%2;mode=(i//1024)%4
 values=[rng.uniform(-20000,20000) for _ in range(41)]
 values[12:17]=[.01,.02,.03,.04,.05]
 if i%7==0:values[3:6]=values[:3]
 if i%11==0:values[3:6]=[values[j]+.00001 for j in range(3)]
 if i>=4096:
  # Same point, distinct normals: tie order and the original float spill in
  # the selected point's Z-distance are observable in the chosen normal.
  for category in range(1,4):values[17+category*6:20+category*6]=values[17:20]
 if i>=6144:
  values[:3]=[0,0,1.234567];values[3:6]=[1,2,3]
  for category in range(4):values[17+category*6:20+category*6]=[0,0,-.000013579]
 rows.append(' '.join(map(str,[mask,mode,hits,alternate]+[bits(v) for v in values])))
root=Path(sys.argv[1]);root.mkdir(parents=True,exist_ok=True);(root/'inputs.tsv').write_text('\n'.join(rows)+'\n',encoding='utf-8')
