"""Own deterministic camera vectors; no retail payloads."""
import random,struct,sys
from pathlib import Path
rng=random.Random(96090)
def bits(x):return struct.unpack('<I',struct.pack('<f',x))[0]
lines=[]
for i in range(1024):
 flags=(i%4)*64; options=(i//4)%4
 v=[rng.uniform(-20,20) for _ in range(15)]
 if i<128:
  headings=[(1,0,0),(0,1,0),(-1,0,0),(0,-1,0),(1,1,5),(1,-1,-5),(.451171,.88745,-.094222),(1,0,-0.)]
  v[6:9]=headings[(i//16)%8];v[9:12]=headings[(i//2)%8]
 lines.append(' '.join(map(str,[flags,options]+[bits(x) for x in v])))
out=Path(sys.argv[1]);out.mkdir(parents=True,exist_ok=True)
(out/'inputs.tsv').write_text('\n'.join(lines)+'\n',encoding='utf-8')
