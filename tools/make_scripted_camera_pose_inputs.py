"""Own initialization/getter fixtures plus source-camera metadata."""
import random,struct,sys,subprocess,json
from pathlib import Path
out=Path(sys.argv[1]);out.mkdir(parents=True,exist_ok=True)
subprocess.run([sys.executable,'tools/make_scripted_camera_manifest.py','../data',str(out/'sources.json')],check=True)
rng=random.Random(96091)
def bits(v):return struct.unpack('<I',struct.pack('<f',v))[0]
lines=[]
for i in range(1024):
 values=[rng.uniform(-20,20) for _ in range(47)]
 lines.append(' '.join(map(str,[i%256,(i//256)%4]+[bits(v) for v in values])))
for case in json.loads((out/'sources.json').read_text(encoding='utf-8'))['cases']:
 values=case['bits'];lines.append(' '.join(map(str,[case['flags'],0]+values+values[29:32]+[0]*6)))
(out/'inputs.tsv').write_text('\n'.join(lines)+'\n',encoding='utf-8')
