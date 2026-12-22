"""Own orientation fixtures checked independently with Pillow."""
from pathlib import Path
import hashlib,io,json,struct,sys
from PIL import Image
folder=Path(sys.argv[1]);folder.mkdir(parents=True,exist_ok=True)
colours=[(255,0,0),(0,255,0),(0,0,255),(255,255,255),(32,64,128),(7,19,31)];canonical=bytes(v for c in colours for v in (*c,255));results=[]
for orientation in [0,16,32,48]:
 header=bytearray(18);header[0]=3;header[2]=2;struct.pack_into('<HH',header,12,2,3);header[16]=24;header[17]=orientation
 pixels=bytearray()
 for y in range(3):
  for x in range(2):
   sx=1-x if orientation&16 else x;sy=y if orientation&32 else 2-y;r,g,b=colours[sy*2+sx];pixels+=bytes([b,g,r])
 raw=header+b'OWN'+pixels;decoded=Image.open(io.BytesIO(raw)).convert('RGBA').tobytes()
 if decoded!=canonical:raise ValueError('Pillow orientation differs from own canonical fixture')
 name=f'lighting-orientation-{orientation}.tga';(folder/name).write_bytes(raw);results.append({'name':name,'rgba_sha256':hashlib.sha256(decoded).hexdigest()})
(folder/'lighting-fixtures.json').write_text(json.dumps({'fixtures':results},indent=2)+'\n');print('Generated four own TGA orientation/ID fixtures, independently checked with Pillow')
