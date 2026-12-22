"""Own callback/grid probes for complete traversal and termination paths."""
import random,struct,sys
from pathlib import Path
rng=random.Random(96107)
def bits(v):return struct.unpack('<I',struct.pack('<f',v))[0]
rows=[]
for i in range(1024):
 start=[rng.uniform(56,72),rng.uniform(56,72),rng.uniform(-20,40)]
 delta=[rng.uniform(-20,20) for _ in range(3)]
 if i%11==0:delta=[0,0,120]
 if i%13==0:delta=[0,0,0]
 if i%17==0:delta=[.005,0,0]
 if i%19==0:delta=[.01,0,0]
 if i%23==0:delta=[120,0,0]
 values=start+[start[j]+delta[j] for j in range(3)]+[rng.uniform(-30,30) for _ in range(6)]+[rng.uniform(-10,30)]
 rows.append(' '.join(map(str,[i%8,(i//8)%100]+[bits(v) for v in values])))
root=Path(sys.argv[1]);root.mkdir(parents=True,exist_ok=True);(root/'inputs.tsv').write_text('\n'.join(rows)+'\n',encoding='utf-8')
