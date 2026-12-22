# Bone masks (AMSK chunk) of animations in graphics.big: python animmask.py NAME_REGEX  (step 337)
# the game samples a layer only on bones whose mask byte is not 0 (0xa9f9e6, clip +0x68)
import re,struct,sys,mmap,os
from animevents import lzo
fh=open(os.path.join(os.path.dirname(os.path.abspath(__file__)),'../../../data/graphics/graphics.big'),'rb');d=mmap.mmap(fh.fileno(),0,access=mmap.ACCESS_READ)
def image(q):
    b=d[q[4]:q[4]+q[3]];return b if b[:4]==b'>>>>' else lzo(b[4:])
if __name__=='__main__':
    rx=re.compile(sys.argv[1]);seen=set()
    for m in re.finditer(rb'ANIM_[A-Z0-9_]+',d):
        p=m.start()-4;n=struct.unpack_from('<I',d,p)[0] if p>=24 else 0
        if not 5<n<=len(m.group()):continue
        nm=d[p+4:p+4+n].decode()
        if nm in seen or not rx.search(nm):continue
        q=struct.unpack_from('<6I',d,p-24)
        if q[0]!=42 or q[2] not in(6,7,9) or q[4]+q[3]>len(d):continue
        seen.add(nm)
        try:o=image(q)
        except Exception as e:print(nm,'bad',e);continue
        names=[];i=o.find(b'XSEQ')
        while i>=0:names.append((struct.unpack_from('<I',o,i+8)[0],o[i+16:o.find(b'\0',i+16)].decode('latin1')));i=o.find(b'XSEQ',i+8)
        i=o.find(b'AMSK')
        if i<0:print(nm,'type',q[2],'tracks',len(names),'no mask');continue
        sz=struct.unpack_from('<I',o,i+4)[0];c=o[i+8:i+8+sz];print(nm,'type',q[2],'tracks',len(names),'mask',sz,c[:8].hex());by=c[4:4+struct.unpack_from("<I",c)[0]]
        print('   on :',[n for (k,n),v in zip(names,by) if v]);print('   off:',[n for (k,n),v in zip(names,by) if not v][:60])
