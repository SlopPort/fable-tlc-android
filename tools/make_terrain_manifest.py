"""Independent LEV height reference; only hashes and numeric metadata enter test APK."""
import hashlib
import importlib.util
import json
import math
from pathlib import Path
import struct
import subprocess
import sys
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from world_inventory import Wad,blocks

def main():
    root=Path(__file__).resolve().parents[1];data=Path(sys.argv[1]);output=Path(sys.argv[2]);upstream=root/'upstream/FableDecomp'
    commit=subprocess.check_output(['git','-C',str(upstream),'rev-parse','HEAD'],text=True).strip()
    if commit!='3a03a83e406951c6c3d87b0ba03946b02676ad71':raise ValueError('Unexpected height reference revision')
    source=subprocess.check_output(['git','-C',str(upstream),'show','HEAD:tools/lev_rw.py'])
    folder=root/'build/terrain';folder.mkdir(parents=True,exist_ok=True);path=folder/'reference.py';path.write_bytes(source)
    spec=importlib.util.spec_from_file_location('terrain_height_reference',path);reference=importlib.util.module_from_spec(spec);spec.loader.exec_module(reference)
    wad=Wad(data/'Levels/FinalAlbion.wad');world=(data/'Levels/FinalAlbion.wld').read_text(encoding='ascii');region=next(r for r in blocks(world,'Region') if r['fields'].get('RegionName')==['StartOakVale'])
    maps=[]
    for level in region['fields']['ContainsMap']:
        name='Data/Levels/'+level;raw=wad.read(name);ref=reference.parse(raw)
        heights=[struct.unpack('<f',struct.pack('<f',ref.cell(x,y).height))[0] for y in range(ref.height+1) for x in range(ref.width+1)]
        if not all(math.isfinite(z) for z in heights):raise ValueError('Non-finite reference height')
        chunks=[]
        for y in range(0,ref.height,16):
            for x in range(0,ref.width,16):
                w,h=min(16,ref.width-x),min(16,ref.height-y);values=[heights[cy*(ref.width+1)+cx] for cy in range(y,y+h+1) for cx in range(x,x+w+1)]
                chunks.append({'x':x,'y':y,'width':w,'height':h,'min_z':min(values),'max_z':max(values),'vertices':(w+1)*(h+1),'indices':w*h*6})
        packed=struct.pack('<'+'f'*len(heights),*heights)
        maps.append({'name':name,'sha256':hashlib.sha256(raw).hexdigest(),'heights_le_sha256':hashlib.sha256(packed).hexdigest(),'report':{'width':ref.width,'height':ref.height,'samples':len(heights),'min_z':min(heights),'max_z':max(heights),'chunks':chunks}})
    result={'schema':1,'reference_commit':commit,'reference_sha256':hashlib.sha256(source).hexdigest(),'maps':maps}
    output.parent.mkdir(parents=True,exist_ok=True);output.write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8');print('Generated independent terrain reference for three maps')
if __name__=='__main__':main()
