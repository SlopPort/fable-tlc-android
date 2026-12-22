"""Own snapshots; no retail command or resource payloads."""
import random,struct,sys
from pathlib import Path
rng=random.Random(96102)
def bits(v):return struct.unpack('<I',struct.pack('<f',v))[0]
rows=[]
for i in range(2048):
 values=[rng.uniform(-5000,5000) for _ in range(9)]+[rng.uniform(.1,5),rng.uniform(.1,5),rng.uniform(.1,5),rng.uniform(.1,5)]
 # Keep some eyes near root, including zero horizontal displacement.
 if i%3==0:values[:3]=[values[6+j]+rng.uniform(-5,5) for j in range(3)]
 if i%11==0:values[:2]=values[6:8]
 if i%13==0:values[10]=values[9];values[12]=values[11]
 rows.append(' '.join(map(str,[7 if i<1024 else i%8]+[bits(v) for v in values])))
root=Path(sys.argv[1]);root.mkdir(parents=True,exist_ok=True);(root/'inputs.tsv').write_text('\n'.join(rows)+'\n',encoding='utf-8')
