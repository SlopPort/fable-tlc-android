"""Own boundary corpus and private original-code rays on independently decoded maps."""
import importlib.util,json,random,struct,subprocess,sys
from pathlib import Path
root=Path(sys.argv[1]);root.mkdir(parents=True,exist_ok=True);rng=random.Random(96109)
def bits(v):return struct.unpack('<I',struct.pack('<f',v))[0]
def pool(grids,cases):
 lines=[str(len(grids))]
 for w,h,ox,oy,heights,flags in grids:
  lines.append(f'{w} {h} {ox} {oy}');lines.append(' '.join(str(v) for pair in zip(map(bits,heights),flags) for v in pair))
 return '\n'.join(lines+cases)+'\n'
heights=[];flags=[]
for y in range(129):
 for x in range(129):
  heights.append(x*.125+y*.0625+((x*13+y*7)%11-5)*.03125);a=(x//4+y//3)%4!=0;b=a or (x//7+y//5)%3!=0;flags.append((2 if a else 0)|(8 if b else 0))
cases=[];selectors=[0,1,2,255,256,257,0xdeadbeef,0x10000]
for i in range(1024):
 start=[rng.uniform(56,72),rng.uniform(56,72),rng.uniform(-20,40)];delta=[rng.uniform(-15,15),rng.uniform(-15,15),rng.uniform(-5,5)]
 if i%11==0:delta=[0,0,10]
 if i%17==0:delta=[.005,0,0]
 if i%19==0:delta=[.00005,0,1]
 if i%23==0:delta=[.0001,0,1]
 values=start+[start[j]+delta[j] for j in range(3)]+[rng.uniform(-30,30) for _ in range(6)]
 cases.append(' '.join(map(str,[0,selectors[i%8]]+[bits(v) for v in values])))
(root/'inputs.tsv').write_text('\n'.join(cases)+'\n',encoding='utf-8');(root/'oracle-inputs.tsv').write_text(pool([(128,128,0,0,heights,flags)],cases),encoding='utf-8')
subprocess.run([sys.executable,'tools/make_terrain_height_inputs.py',str(root/'private')],check=True)
sys.path.insert(0,str(Path(__file__).resolve().parents[1]));from world_inventory import Wad
spec=importlib.util.spec_from_file_location('boundary_reference',root/'private/retail_parser.py');module=importlib.util.module_from_spec(spec);spec.loader.exec_module(module)
meta=json.loads((root/'private/retail-probes.json').read_text());wad=Wad(Path('../data/Levels/FinalAlbion.wad'));grids=[];rays=[];private=[]
for map_index,source in enumerate(meta['sources']):
 lev=module.parse(wad.read('Data/Levels/'+source['map']));assert all(lev.cells[i:i+5]==bytes([21,0,0,0,7]) for i in range(0,len(lev.cells),21));heights=[];flags=[];ox,oy=source['origin']
 for y in range(lev.height+1):
  for x in range(lev.width+1):
   cell=lev.cell(x,y);raw=cell.raw;a=raw[15]&1;heights.append(cell.height);flags.append((a<<1)|(((raw[16]&1)|a)<<3)|((raw[19]&1)<<2)|((raw[20]&1)<<4))
 grids.append((lev.width,lev.height,ox,oy,heights,flags));transitions={}
 for selector in [0,1]:
  bit=8 if selector else 2;items=[]
  for y in range(2,lev.height-3):
   for x in range(2,lev.width-3):
    n=y*(lev.width+1)+x
    if flags[n]&bit:
     if not flags[n+1]&bit:items.append((x,y,0))
     if not flags[n+lev.width+1]&bit:items.append((x,y,1))
  transitions[selector]=items
 for i in range(128):
  selector=i%2;items=transitions[selector]
  x,y,axis=items[(i*37)%len(items)] if items else (lev.width//2,lev.height//2,0)
  start=[ox+x+(.375 if axis else .25),oy+y+(.25 if axis else .375),20.0];end=start[:];end[axis]+=1
  if i%8>=4:start,end=end,start
  values=start+end+[-1,-2,-3,-4,-5,-6];private.append(' '.join(map(str,[map_index,selector]+[bits(v) for v in values])));rays.append({'map':source['map'],'start':start,'end':end,'selector':selector})
(root/'retail-inputs.tsv').write_text(pool(grids,private),encoding='utf-8');(root/'retail-rays.json').write_text(json.dumps({'rays':rays,'sources':meta['sources'],'parser_sha256':meta['parser_sha256'],'commit':meta['commit']},indent=2),encoding='utf-8')
