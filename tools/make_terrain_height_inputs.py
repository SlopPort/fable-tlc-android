"""Own grids and private retail-corner probes; APK receives only own grids."""
import hashlib,importlib.util,json,random,struct,subprocess,sys
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from world_inventory import Wad,blocks,key
rng=random.Random(96105)
def bits(v):return struct.unpack('<I',struct.pack('<f',v))[0]
def f(v):return struct.unpack('<f',struct.pack('<f',v))[0]
root=Path(sys.argv[1]);root.mkdir(parents=True,exist_ok=True)
rows=[]
for i in range(4096):
 x,y=[rng.uniform(-1,5) for _ in range(2)]
 if i<256:x=(i%8)*.5;y=((i//8)%8)*.5
 if 256<=i<512:x=f((i%5)+rng.choice([-1,1])*2**-23);y=f(((i//5)%5)+rng.choice([-1,1])*2**-23)
 grid=[rng.uniform(-100,100) for _ in range(25)]
 rows.append(' '.join(map(str,[bits(x),bits(y)]+[bits(v) for v in grid])))
(root/'inputs.tsv').write_text('\n'.join(rows)+'\n',encoding='utf-8')
# Independently decoded source heights. Original four corner values stay in
# ignored private probes; only world XY and computed scalar results are packed.
upstream=Path('upstream/FableDecomp');commit=subprocess.check_output(['git','-C',str(upstream),'rev-parse','HEAD'],text=True).strip();assert commit=='3a03a83e406951c6c3d87b0ba03946b02676ad71'
source=subprocess.check_output(['git','-C',str(upstream),'show','HEAD:tools/lev_rw.py']);parser=root/'retail_parser.py';parser.write_bytes(source)
spec=importlib.util.spec_from_file_location('height_reference',parser);module=importlib.util.module_from_spec(spec);spec.loader.exec_module(module)
data=Path('../data');wad=Wad(data/'Levels/FinalAlbion.wad');world=(data/'Levels/FinalAlbion.wld').read_text(encoding='ascii');maps={key(m['fields']['LevelName'][0]):m for m in blocks(world,'Map')};region=next(r for r in blocks(world,'Region') if r['fields'].get('RegionName')==['StartOakVale'])
private=[];probes=[];sources=[]
for name in region['fields']['ContainsMap']:
 record=maps[key(name)];origin=[int(record['fields'][v][0]) for v in ['MapX','MapY']];raw=wad.read('Data/Levels/'+name);lev=module.parse(raw);sources.append({'map':name,'sha256':hashlib.sha256(raw).hexdigest(),'origin':origin})
 for j in range(128):
  ix,iy=rng.randrange(1,lev.width-1),rng.randrange(1,lev.height-1);fx,fy=rng.choice([.125,.375,.625,.875]),rng.choice([.125,.375,.625,.875]);px,py=1+(ix+1)%2,1+(iy+1)%2;grid=[0.0]*25
  for dy in [0,1]:
   for dx in [0,1]:grid[(py+dy)*5+px+dx]=f(lev.cell(ix+dx,iy+dy).height)
  private.append(' '.join(map(str,[bits(px+fx),bits(py+fy)]+[bits(v) for v in grid])))
  a,b,c,d=[grid[(py+dy)*5+px+dx] for dx,dy in [(0,0),(1,0),(0,1),(1,1)]];old=f(f(f(a*f(1-fx))+f(b*fx))*f(1-fy)+f(f(c*f(1-fx))+f(d*fx))*fy)
  probes.append({'x':f(origin[0]+ix+fx),'y':f(origin[1]+iy+fy),'bilinear':old,'map':name})
(root/'retail-inputs.tsv').write_text('\n'.join(private)+'\n',encoding='utf-8');(root/'retail-probes.json').write_text(json.dumps({'probes':probes,'sources':sources,'parser_sha256':hashlib.sha256(source).hexdigest(),'commit':commit},indent=2),encoding='utf-8')
