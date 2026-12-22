"""Authored common-frame states and non-noop adjustment boundaries."""
import random,struct,sys
from pathlib import Path
rng=random.Random(96101)
def bits(v):return struct.unpack('<I',struct.pack('<f',v))[0]
lines=[]
for i in range(1024):
 view=[0,0,0,0,0,bits(1),0,bits(1),0,((i//16)%2)<<8,1,bits(.2),0,0]
 values=[rng.uniform(-20,20) for _ in range(39)]
 values[6:9]=[.2,rng.uniform(-.1,.1),rng.uniform(-1,1)];values[19:22]=[rng.uniform(.1,.3),rng.uniform(-.25,.25),rng.uniform(-1,1)];values[22]=[0,.25,1,3,-1][(i//16)%5]
 values[23:33]=[rng.uniform(-.2,.2) for _ in range(10)]
 if i<64:
  values[0:3]=[1,2,3];values[13:16]=[1,2,2.875];values[16:19]=[1,2,3];values[8]=values[21]=0;values[23:33]=[0]*10
 elif i<128:
  values[0:3]=[1,2,4];values[13:16]=[1,2,3.875];values[16:19]=[1,2,3];values[8]=values[21]=0;values[23:33]=[0]*10
 lines.append(' '.join(map(str,[i%16]+view+[bits(v) for v in values])))
out=Path(sys.argv[1]);out.mkdir(parents=True,exist_ok=True);(out/'inputs.tsv').write_text('\n'.join(lines)+'\n',encoding='utf-8')
