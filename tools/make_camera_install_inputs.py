"""Authored wrapper installation values and epsilon/measurement branches."""
import random,struct,sys
from pathlib import Path
rng=random.Random(96097)
def bits(v):return struct.unpack('<I',struct.pack('<f',v))[0]
lines=[]
for i in range(2048):
 words=[bits(rng.uniform(-20,20)) for _ in range(9)]+[rng.getrandbits(32) for _ in range(5)];words[9]=(words[9]&0xffff00ff)|((i%2)<<8)
 eye=[rng.uniform(-4000,4000) for _ in range(3)];target=[rng.uniform(-4000,4000) for _ in range(3)]
 if i<256:
  eye=[0,0,0];epsilon=bits(.0001)
  directions=[(0,0,0),(struct.unpack('<f',struct.pack('<I',epsilon-1))[0],0,0),(.0001,0,0),(struct.unpack('<f',struct.pack('<I',epsilon+1))[0],0,0),(0,0,1),(0,0,-1),(float('nan'),0,0),(float('inf'),0,0)]
  target=list(directions[(i//2)%8])
 if i>=1024:
  target=eye.copy();target[i%3]+=rng.choice([0,.00001,.0001,.001,1])
 lines.append(' '.join(map(str,[i%2,(i//2)%4,(i//8)%16]+words+[bits(x) for x in eye+target]+[bits([.2,.16666667,-0.][i%3]),bits([0,.25,-.25,1][(i//16)%4]),bits(rng.uniform(.1,4))])))
out=Path(sys.argv[1]);out.mkdir(parents=True,exist_ok=True);(out/'inputs.tsv').write_text('\n'.join(lines)+'\n',encoding='utf-8')
