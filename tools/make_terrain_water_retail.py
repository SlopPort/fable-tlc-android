"""Private four-corner proxies; APK receives only world coordinates/results."""
import hashlib
import importlib.util
import json
from pathlib import Path
import random
import struct
import subprocess
import sys
import zlib
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from world_inventory import Wad,definition_index
from tools.audit_engine_alpha import payload

def bits(x):return struct.unpack('<I',struct.pack('<f',x))[0]

def main():
    root=Path(sys.argv[1]);subprocess.run([sys.executable,'tools/make_terrain_height_inputs.py',str(root/'private')],check=True)
    meta=json.loads((root/'private/retail-probes.json').read_text())
    spec=importlib.util.spec_from_file_location('water_retail',root/'private/retail_parser.py');module=importlib.util.module_from_spec(spec);spec.loader.exec_module(module)
    data=Path('../data');compiled=data/'CompiledDefs';game=(compiled/'game.bin').read_bytes();catalog=definition_index(compiled/'names.bin',compiled/'game.bin')['definitions']
    wad=Wad(data/'Levels/FinalAlbion.wad');rows=[];probes=[];rng=random.Random(111);cache={}
    def definition(name):
        if not name:return (0,0,0)
        if name not in cache:
            record=catalog[name];assert record['class']=='ENGINE_THEME';raw,_=payload(game,record['global_index']);assert len(raw)==210
            assert struct.unpack_from('<I',raw,5+22*8)[0]==(zlib.crc32(b'WaterHeight',0xffffffff)^0xffffffff)
            assert struct.unpack_from('<I',raw,5+23*8)[0]==(zlib.crc32(b'WaterType',0xffffffff)^0xffffffff)
            cache[name]=(record['global_index'],struct.unpack_from('<I',raw,9+23*8)[0],struct.unpack_from('<I',raw,9+22*8)[0])
        return cache[name]
    for source in meta['sources']:
        raw=wad.read('Data/Levels/'+source['map']);lev=module.parse(raw)
        themes=[definition(raw[47+i*132:47+i*132+128].split(b'\0')[0].decode('ascii')) for i in range(256)]
        wet=[];dry=[]
        for y in range(1,lev.height-2):
            for x in range(1,lev.width-2):
                found=False
                for dx,dy in [(0,0),(1,0),(0,1),(1,1)]:
                    c=lev.cell(x+dx,y+dy).raw
                    for index in c[10:13]:
                        _,kind,height=themes[index]
                        if kind not in [0,8] and struct.unpack('<f',struct.pack('<I',height))[0]>.05:found=True
                (wet if found else dry).append((x,y))
        for n in range(128):
            choices=wet if n%2==0 and wet else dry or wet;x,y=rng.choice(choices);cells=[];ids={};definitions=[]
            for dx,dy in [(0,0),(1,0),(0,1),(1,1)]:
                cell=lev.cell(x+dx,y+dy);c=cell.raw;assert c[:5]==bytes([21,0,0,0,7]);indexes=[]
                for index in c[10:13]:
                    id,kind,height=themes[index]
                    if not id:indexes.append(0);continue
                    if id not in ids:ids[id]=len(ids)+1;definitions.append((kind,height))
                    indexes.append(ids[id])
                cells += [bits(cell.height)]+indexes+list(c[13:15])
            assert len(definitions)<=12
            definitions += [(0,0)]*(12-len(definitions));fx,fy=rng.choice([.125,.375,.625,.875]),rng.choice([.125,.375,.625,.875])
            values=cells+[v for pair in definitions for v in pair]+[bits(fx),bits(fy),1,0];assert len(values)==52
            rows.append(' '.join(map(str,values)));probes.append(dict(map=source['map'],x=source['origin'][0]+x+fx,y=source['origin'][1]+y+fy))
    (root/'retail-inputs.tsv').write_text('\n'.join(rows)+'\n',encoding='utf-8')
    metadata=dict(probes=probes,sources=meta['sources'],parser_sha256=meta['parser_sha256'],commit=meta['commit'],
        game_sha256=hashlib.sha256(game).hexdigest(),names_sha256=hashlib.sha256((compiled/'names.bin').read_bytes()).hexdigest())
    (root/'retail-probes.json').write_text(json.dumps(metadata,indent=2)+'\n',encoding='utf-8')

if __name__=='__main__':main()
