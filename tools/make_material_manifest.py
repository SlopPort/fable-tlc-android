"""Independent lzokay/Pillow reference for the bear's two diffuse images."""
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
    source=Path(sys.argv[1])/'graphics/pc/textures.big';output=Path(sys.argv[2]);result=[];mode=sys.argv[3] if len(sys.argv)>3 else 'bear';window=mode=='window';small=mode in ('window','cutout');wanted=(3685,) if window else (357,) if mode=='cutout' else (237,238)
    with source.open('rb') as file:
        for e in entries(source):
            if e['id'] not in wanted:continue
            w,h=struct.unpack_from('<HH',e['info']);fmt=struct.unpack_from('<I',e['info'],12)[0];raw_size,compressed=struct.unpack_from('<II',e['info'],20)
            if fmt!=(32 if window else 31) or w!=(256 if small else 512) or h!=w:raise ValueError('Unexpected selected diffuse profile')
            file.seek(e['offset']);raw=decompress_fable(file.read(compressed),raw_size)
            header=[124,0x81007,h,w,len(raw),0,1]+[0]*11+[32,4,int.from_bytes(b'DXT3' if window else b'DXT1','little'),0,0,0,0,0]+[0x1000,0,0,0,0]
            rgba=Image.open(io.BytesIO(b'DDS '+struct.pack('<31I',*header)+raw)).convert('RGBA').tobytes()
            result.append({'id':e['id'],'name':e['name'],'width':w,'height':h,'format':fmt,'payload_bytes':compressed,'rgba_sha256':hashlib.sha256(rgba).hexdigest(),'binary_alpha':all(a in (0,255) for a in rgba[3::4])})
    if len(result)!=len(wanted):raise ValueError('Missing selected diffuse IDs')
    output.parent.mkdir(parents=True,exist_ok=True);output.write_text(json.dumps({'schema':1,'reference':'lzokay + Pillow DDS decoder','textures':result},indent=2)+'\n',encoding='utf-8');print('Generated independent diffuse RGBA hashes for IDs',wanted)
if __name__=='__main__':main()
