"""Read-only alpha histogram for selected real glass/window textures."""
from collections import Counter
import hashlib
import io
import json
from pathlib import Path
import struct
import sys
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'tests'))
from verify_texture_oracle import decompress_fable
from PIL import Image
from make_mesh_manifest import entries

def main():
    root=Path(__file__).resolve().parents[1];archive=root/'../data/graphics/pc/textures.big';wanted={357,3685,3686,2681};rows=[]
    with archive.open('rb') as file:
        for e in entries(archive):
            if e['id'] not in wanted:continue
            w,h=struct.unpack_from('<HH',e['info']);fmt=struct.unpack_from('<I',e['info'],12)[0];size,compressed=struct.unpack_from('<II',e['info'],20)
            if w>1024 or h>1024 or size>4*1024*1024:raise ValueError('Alpha audit size limit')
            file.seek(e['offset']);region=file.read(compressed or size);raw=decompress_fable(region,size) if compressed else region
            if fmt==1:rgba=Image.frombytes('RGBA',(w,h),raw,'raw','BGRA').tobytes()
            elif fmt in (31,32):
                header=[124,0x81007,h,w,len(raw),0,1]+[0]*11+[32,4,int.from_bytes(b'DXT1' if fmt==31 else b'DXT3','little'),0,0,0,0,0]+[0x1000,0,0,0,0]
                rgba=Image.open(io.BytesIO(b'DDS '+struct.pack('<31I',*header)+raw)).convert('RGBA').tobytes()
            else:raise ValueError('Alpha audit unsupported pixel format')
            histogram=Counter(rgba[3::4]);rows.append({'id':e['id'],'name':e['name'],'width':w,'height':h,'format':fmt,'payload_sha256':hashlib.sha256(region).hexdigest(),'rgba_sha256':hashlib.sha256(rgba).hexdigest(),'alpha_histogram':{str(a):histogram[a] for a in sorted(histogram)},'fractional_alpha_pixels':sum(n for a,n in histogram.items() if 0<a<255)})
    if len(rows)!=len(wanted):raise ValueError('Missing selected alpha texture')
    folder=root/'build/material-audit';folder.mkdir(parents=True,exist_ok=True);(folder/'alpha-textures.json').write_text(json.dumps({'schema':1,'status':'pass','reference':'lzokay + Pillow DDS/BGRA','scope':'Observed pixel alpha only, no render-state inference','textures':rows},indent=2)+'\n',encoding='utf-8')
    for row in rows:print(row['id'],'format',row['format'],'alpha levels',len(row['alpha_histogram']),'fractional pixels',row['fractional_alpha_pixels'])
if __name__=='__main__':main()
