"""Authored Hero root/eye/anchor/camera geometry, not game payloads."""
import random,struct,sys
from pathlib import Path
rng=random.Random(96100)
def bits(v):return struct.unpack('<I',struct.pack('<f',v))[0]
lines=[]
for i in range(2048):
 root=[rng.uniform(-4000,4000),rng.uniform(-4000,4000),rng.uniform(-10,80)]
 eye=[root[0]+rng.uniform(-.3,.3),root[1]+rng.uniform(-.3,.3),root[2]+rng.uniform(.5,2)]
 anchor=[root[0],root[1],root[2]+rng.uniform(.5,2)]
 distance=[0,.0001,.01,.1,.5,1,2,4,8,16,32,100][(i//2)%12];camera=[root[0]+distance,root[1]+distance*.5,root[2]+rng.uniform(-3,10)]
 if i>=1536:root=[rng.uniform(-20,20) for _ in range(3)];eye=[rng.uniform(-20,20) for _ in range(3)];anchor=[rng.uniform(-20,20) for _ in range(3)];camera=[rng.uniform(-50,50) for _ in range(3)]
 lines.append(' '.join(map(str,[i%2]+[bits(x) for x in root+eye+anchor+camera])))
out=Path(sys.argv[1]);out.mkdir(parents=True,exist_ok=True);(out/'inputs.tsv').write_text('\n'.join(lines)+'\n',encoding='utf-8')
