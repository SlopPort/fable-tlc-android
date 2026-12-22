"""Authored view words: ordinary, planar, vertical, coincident and IEEE cases."""
import random,struct,sys
from pathlib import Path
rng=random.Random(96095)
def bits(v):return struct.unpack('<I',struct.pack('<f',v))[0]
lines=[]
for i in range(2048):
 words=[bits(rng.uniform(-20,20)) for _ in range(9)]+[rng.getrandbits(32) for _ in range(5)]
 words[9]=(words[9]&0xffff00ff)|((i%2)<<8)
 target=[bits(rng.uniform(-20,20)) for _ in range(3)]
 if i<256:
  words[:3]=[0,0,0];words[3:6]=[0,0,bits(1)]
  target=[(0,0,0),(0,0,bits(1)),(0,0,bits(-1)),(bits(1),0,0),(0,bits(1),0),(1,0,0),(0x7f800000,0,0),(0x7fc00000,0,0)][(i//2)%8]
 if i>=1024:
  words[:9]=[rng.getrandbits(32) for _ in range(9)];target=[rng.getrandbits(32) for _ in range(3)]
 fov=rng.getrandbits(32);auxiliary=[0,0x80000000,bits(1),bits(-1),0x7f800000,0xff800000,0x7fc00000,rng.getrandbits(32)][i%8]
 lines.append(' '.join(map(str,[1+(i//16)%3]+words+list(target)+[fov,auxiliary])))
out=Path(sys.argv[1]);out.mkdir(parents=True,exist_ok=True);(out/'inputs.tsv').write_text('\n'.join(lines)+'\n',encoding='utf-8')
