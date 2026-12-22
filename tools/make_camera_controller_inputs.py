"""Authored controller updates, boundaries and signed clock wrap."""
import random,struct,sys
from pathlib import Path
rng=random.Random(96092)
def bits(v):return struct.unpack('<I',struct.pack('<f',v))[0]
def signed(n):return (n+2**31)%2**32-2**31
lines=[]
for i in range(256):
 start=[-2147483648,-2,0,3,100,2147483645][(i//2)%6]
 duration=[-2,-1,0,1,2,3,7,30,31,60,120,1000000000,2147483647][(i//12)%13]
 deadline=signed(start+duration)
 times=[signed(start-1),start,signed(start+1),signed(deadline-1),deadline,signed(deadline+1)]*2
 values=[rng.uniform(-20,20) for _ in range(12)]
 columns=[start,duration,i%2,bits(1.2566371),12]+[bits(v) for v in values]
 for n,now in enumerate(times):columns += [now,(i+n)%3]+[bits(rng.uniform(-20,20)) for _ in range(6)]
 lines.append(' '.join(map(str,columns)))
out=Path(sys.argv[1]);out.mkdir(parents=True,exist_ok=True);(out/'inputs.tsv').write_text('\n'.join(lines)+'\n',encoding='utf-8')
