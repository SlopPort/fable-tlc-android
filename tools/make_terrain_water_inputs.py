"""Authored provider/cell data; retail probes are generated separately."""
from pathlib import Path
import random
import struct
import sys

def bits(x):
    return struct.unpack('<I',struct.pack('<f',x))[0]

def main():
    root=Path(sys.argv[1]);root.mkdir(parents=True,exist_ok=True)
    rng=random.Random(96111);rows=[]
    for i in range(4096):
        values=[]
        for corner in range(4):
            indexes=[rng.randrange(14) for _ in range(3)]
            weights=[rng.randrange(256),rng.randrange(256)]
            if i<256:indexes=[1,2,3];weights=[i,255-i]
            if 256<=i<512:indexes=[1,2,3];weights=[i-256,255]
            values += [bits(rng.uniform(-25,25))]+indexes+weights
        for theme in range(12):
            kind=rng.choice([0,8,1,2,3,4,5,6,-1])
            height=rng.uniform(-1,15)
            if i%16==0:kind=0
            if i%16==1:kind=8
            if i%16==2:height=.05
            if i%16==3:height=0
            if i%16==4:height=-1
            if i%16==5:height=float('nan')
            values += [kind&0xffffffff,bits(height)]
        values += [bits(rng.uniform(0,.999)),bits(rng.uniform(0,.999)),i%2,i%8]
        assert len(values)==52
        rows.append(' '.join(map(str,values)))
    (root/'oracle-inputs.tsv').write_text('\n'.join(rows)+'\n',encoding='utf-8')

if __name__=='__main__':main()
