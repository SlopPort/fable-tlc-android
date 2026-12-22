"""Finite Euler-turn grid and local prologue placement RHS metadata."""
import sys,struct,json,hashlib
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from world_inventory import Wad,blocks,parse_tng
out=Path(sys.argv[1]);cases=[]
def bits(v):return struct.unpack('<I',struct.pack('<f',float(v)))[0]
for yaw in [0,.125,.25,.375,.5,.75,.9,-.125,-.25,1]:
 for pitch in [0,.125,.25,.375,.5,.75,.9,-.125,-.25,1]:
  for roll in [0,.125,.25,.375,.5,.75,.9,-.125,-.25,1]:cases.append({'kind':'C','values':[bits(v) for v in [yaw,pitch,roll]]})
data=Path(__file__).resolve().parents[2]/'data'
world=(data/'Levels/FinalAlbion.wld').read_bytes();maps=blocks(world.decode('ascii'),'Map')
region=next(r for r in blocks(world.decode('ascii'),'Region') if r['fields'].get('RegionName')==['StartOakVale'])
wad=Wad(data/'Levels/FinalAlbion.wad');sources=[]
for path in sorted(region['fields']['ContainsMap']):
 suffix=path.replace('\\','/').split('/')[-1][:-4]
 m=next(m['fields'] for m in maps if m['fields']['LevelName'][0].replace('\\','/').split('/')[-1].lower()==suffix.lower()+'.lev')
 name='Data/Levels/'+m['LevelName'][0][:-4]+'.tng';raw=wad.read(name)
 sources.append({'name':name,'sha256':hashlib.sha256(raw).hexdigest()})
 for e in parse_tng(raw):
  f=e['fields'];keys=['RHSet'+v+a for v in ['Up','Forward'] for a in 'XYZ']
  if all(k in f for k in keys):cases.append({'kind':'R','values':[bits(f[k]) for k in keys],'map':suffix,'uid':e['uid']})
assert len(cases)==1976,'Unexpected source cohort'
(out/'sources.json').write_text(json.dumps({'world_sha256':hashlib.sha256(world).hexdigest(),'placements':sources},indent=2)+'\n',encoding='utf-8')
(out/'inputs.tsv').write_text(''.join(c['kind']+' '+' '.join(str(v) for v in c['values'])+'\n' for c in cases),encoding='utf-8');(out/'cases.json').write_text(json.dumps(cases,indent=2)+'\n',encoding='utf-8');print('Prepared',len(cases),'facing cases')
