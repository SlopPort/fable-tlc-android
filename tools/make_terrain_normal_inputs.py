"""Own interior-grid normal probes and private retail corners."""
import random,struct,subprocess,sys
from pathlib import Path
root=Path(sys.argv[1]);subprocess.run([sys.executable,'tools/make_terrain_height_inputs.py',str(root)],check=True)
rng=random.Random(96106)
def bits(v):return struct.unpack('<I',struct.pack('<f',v))[0]
rows=[]
for i,line in enumerate((root/'inputs.tsv').read_text().splitlines()):
 values=list(map(int,line.split()));x,y=[rng.uniform(0,3.999) for _ in range(2)]
 if i<256:x=(i%16)*.25;y=((i//16)%16)*.25
 if 256<=i<512:x=rng.choice([0,1,2,3]);y=rng.choice([0,1,2,3])
 if i%17==0:values[2:]=[bits(0)]*25
 if i%19==0:values[2:]=[bits((j%5)*.25+(j//5)*.75) for j in range(25)]
 values[:2]=[bits(x),bits(y)];rows.append(' '.join(map(str,values)))
(root/'inputs.tsv').write_text('\n'.join(rows)+'\n',encoding='utf-8')
