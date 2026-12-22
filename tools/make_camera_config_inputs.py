"""Own full-range finite camera inputs and optional-FOV boundaries."""
import random,struct,sys
from pathlib import Path
rng=random.Random(96093)
def bits(v):return struct.unpack('<I',struct.pack('<f',v))[0]
def finite():
 while True:
  value=rng.getrandbits(32)
  if value&0x7f800000!=0x7f800000:return value
lines=[]
transitions=[0,0x80000000,bits(.1),bits(-.1),bits(1),bits(-1),bits(123.456),bits(2**40),0x7f7fffff,0xff7fffff,1,0x80000001,bits(2**63),bits(-2**63)]
overrides=[bits(-1),0,0x80000000,1,bits(72),bits(180)-1,bits(180),bits(180)+1,0x7f800000,0xff800000,0x7fc00000,0x7fa00001]
for i in range(4096):
 fov=bits([60,72,180,-72][i%4]) if i<1024 else finite()
 transition=transitions[(i//12)%len(transitions)] if i<2048 else finite()
 override=overrides[i%12] if i<2048 else rng.getrandbits(32)
 frequency=[0,1,15,30,-15,2147483647,-2147483648,16777217][(i//168)%8] if i<2048 else rng.randint(-2147483648,2147483647)
 lines.append(' '.join(map(str,[fov,transition,override,frequency])))
out=Path(sys.argv[1]);out.mkdir(parents=True,exist_ok=True);(out/'inputs.tsv').write_text('\n'.join(lines)+'\n',encoding='utf-8')
