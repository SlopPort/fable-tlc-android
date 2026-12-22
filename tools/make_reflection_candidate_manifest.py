"""Independent metadata/pixel hashes for the selected coin and reflection textures."""
import hashlib,io,json,struct,sys
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'tests'))
from tools.make_mesh_manifest import entries
from verify_texture_oracle import decompress_fable
from PIL import Image

def main():
 root=Path(__file__).resolve().parents[1];source=root/'../data/graphics/pc/textures.big';textures=[];collisions=[]
 with source.open('rb') as file:
  for entry in entries(source):
   if entry['id'] not in (27,1749):continue
   if entry['bank']!='GBANK_MAIN_PC':
    collisions.append({'id':entry['id'],'bank':entry['bank'],'name':entry['name']});continue
   w,h=struct.unpack_from('<HH',entry['info']);fmt=struct.unpack_from('<I',entry['info'],12)[0];size,compressed=struct.unpack_from('<II',entry['info'],20)
   if fmt!=31 or (w,h)!=((256,128) if entry['id']==27 else (128,128)):raise ValueError('Unexpected selected profile')
   file.seek(entry['offset']);raw=decompress_fable(file.read(compressed),size)
   header=[124,0x81007,h,w,len(raw),0,1]+[0]*11+[32,4,int.from_bytes(b'DXT1','little'),0,0,0,0,0]+[0x1000,0,0,0,0]
   rgba=Image.open(io.BytesIO(b'DDS '+struct.pack('<31I',*header)+raw)).convert('RGBA').tobytes()
   textures.append({'id':entry['id'],'bank':entry['bank'],'width':w,'height':h,'format':fmt,'rgba_sha256':hashlib.sha256(rgba).hexdigest()})
 if len(textures)!=2 or len(collisions)!=1:raise ValueError('Unexpected selected bank identity')
 report={'schema':1,'status':'pass','reference':'lzokay + Pillow DDS','textures':textures,'excluded_id_collisions':collisions,'limitations':['Independent texture decode only; no native material binding or GPU acceptance.','Native resolver/GPU acceptance is recorded separately from these independent pixel hashes.']}
 (root/'docs/evidence/week-017-reflection-candidate-textures.json').write_text(json.dumps(report,indent=2)+'\n')
 print('PASS: MAIN diffuse 1749 and reflection 27 decoded independently; GUI ID27 collision recorded')
if __name__=='__main__':main()
