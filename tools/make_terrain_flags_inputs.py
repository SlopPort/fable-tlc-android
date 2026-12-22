"""Own full-byte flag corpus and independent retail runtime-bit metadata."""
import collections,hashlib,importlib.util,json,random,struct,subprocess,sys
from pathlib import Path
root=Path(sys.argv[1]);root.mkdir(parents=True,exist_ok=True);rng=random.Random(96108)
def bits(v):return struct.unpack('<I',struct.pack('<f',v))[0]
rows=[];bytes_seen=[set() for _ in range(4)]
for i in range(4096):
 cell=[rng.randrange(256) for _ in range(21)];cell[:5]=[21,0,0,0,7];cell[5:9]=struct.pack('<f',rng.uniform(-.1,.1) if i%17 else -0.0)
 for j,offset in enumerate([15,16,19,20]):cell[offset]=(rng.randrange(128)<<1)|((i//256>>j)&1);bytes_seen[j].add(cell[offset])
 rows.append(' '.join(map(str,[i%256]+cell)))
assert all(len(s)==256 for s in bytes_seen)
(root/'inputs.tsv').write_text('\n'.join(rows)+'\n',encoding='utf-8')
# Reuse the independent pinned LEV parser and map origins, without shipping
# the private original corner grids created by the shared probe generator.
subprocess.run([sys.executable,'tools/make_terrain_height_inputs.py',str(root/'private')],check=True)
sys.path.insert(0,str(Path(__file__).resolve().parents[1]));from world_inventory import Wad
spec=importlib.util.spec_from_file_location('flag_reference',root/'private/retail_parser.py');module=importlib.util.module_from_spec(spec);spec.loader.exec_module(module)
meta=json.loads((root/'private/retail-probes.json').read_text());wad=Wad(Path('../data/Levels/FinalAlbion.wad'));maps={};versions={}
for source in meta['sources']:
 lev=module.parse(wad.read('Data/Levels/'+source['map']));assert all(lev.cells[i:i+5]==bytes([21,0,0,0,7]) for i in range(0,len(lev.cells),21));maps[source['map']]=(lev,source['origin']);versions[source['map']]=lev.cell_count
probes=[]
for probe in meta['probes']:
 lev,origin=maps[probe['map']];x,y=int(probe['x']-origin[0]),int(probe['y']-origin[1]);raw=lev.cell(x,y).raw;first=raw[15]&1;second=(raw[16]&1)|first;flags=(first<<1)|(second<<3)|((raw[19]&1)<<2)|((raw[20]&1)<<4)
 probes.append({'x':probe['x'],'y':probe['y'],'map':probe['map'],'flags':flags})
(root/'retail-expected.json').write_text(json.dumps({'probes':probes,'sources':meta['sources'],'validated_version7_cells':versions},indent=2)+'\n',encoding='utf-8')
