"""Authored world-query snapshots and response paths."""
import random,struct,sys
from pathlib import Path
rng=random.Random(96103)
def bits(v):return struct.unpack('<I',struct.pack('<f',v))[0]
patterns=[0,1,3,7,15,31,63,127,255,511,1023,1007,495,239,111,47]
rows=[]
for i in range(2048):
 controls=i%8;pattern=patterns[(i//8)%len(patterns)]
 end=[rng.uniform(-100,100) for _ in range(3)]
 start=[x+rng.uniform(-8,8) for x in end];anchor=[x+rng.uniform(-8,8) for x in end]
 if i%7==0:start[1]=end[1];anchor[1]=end[1]
 if i%11==0:start[:2]=end[:2];anchor[:2]=end[:2]
 if i%17==0:start=[end[0]+101,end[1],end[2]];anchor=start[:]
 if i%19==0:start=[end[0]+100,end[1],end[2]];anchor=start[:]
 values=start+end+anchor+[rng.uniform(-10,10) for _ in range(6)]+[rng.uniform(-1,1) for _ in range(3)]+[rng.uniform(.001,.1)]
 rows.append(' '.join(map(str,[controls,pattern]+[bits(v) for v in values])))
root=Path(sys.argv[1]);root.mkdir(parents=True,exist_ok=True);(root/'inputs.tsv').write_text('\n'.join(rows)+'\n',encoding='utf-8')
