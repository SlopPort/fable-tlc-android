"""List or preview the game's own GUI textures: ui_textures.py REGEX [out.png]. Reads the user's textures.big/frontend.big."""
import io,re,struct,sys
from pathlib import Path
R=Path(__file__).resolve().parents[1];sys.path[:0]=[str(R/'tests'),str(R/'tools')]
from verify_texture_oracle import decompress_fable
from make_mesh_manifest import entries
from PIL import Image,ImageDraw
def load(f,e):
    w,h=struct.unpack_from('<HH',e['info']);fmt=struct.unpack_from('<I',e['info'],12)[0];size,comp=struct.unpack_from('<II',e['info'],20)
    f.seek(e['offset']);reg=f.read(comp or size);raw=decompress_fable(reg,size) if comp else reg
    if fmt==1:return Image.frombytes('RGBA',(w,h),raw[:w*h*4],'raw','BGRA')
    head=[124,0x81007,h,w,len(raw),0,1]+[0]*11+[32,4,int.from_bytes(b'DXT1' if fmt==31 else b'DXT3','little'),0,0,0,0,0]+[0x1000,0,0,0,0]
    return Image.open(io.BytesIO(b'DDS '+struct.pack('<31I',*head)+raw)).convert('RGBA')
if __name__=='__main__':
    ims=[]
    for a in ('frontend.big','textures.big'):
        p=R/'../data/graphics/pc'/a
        with p.open('rb') as f:
            for e in entries(p):
                if not re.search(sys.argv[1],e['name']):continue
                fw,fh,fr=struct.unpack_from('<HHH',e['info'],6)
                try:im=load(f,e)
                except Exception as x:print(a,e['name'],'ERR',x);continue
                print(a,e['name'],im.size,'frame',fw,fh,fr,'alpha',im.getextrema()[3]);ims.append((e['name'],im))
    if len(sys.argv)>2:
        S=Image.new('RGBA',(1600,4000),(90,60,90,255));d=ImageDraw.Draw(S);x=y=rh=0
        for n,i in ims:
            if max(i.size)>400:i.thumbnail((400,400))
            w=max(i.width,len(n)*6+6)
            if x+w>1600:x=0;y+=rh+18;rh=0
            S.alpha_composite(i,(x,y+12));d.text((x,y),n,fill='white');x+=w+6;rh=max(rh,i.height)
        S.crop((0,0,1600,min(4000,y+rh+20))).save(sys.argv[2])
