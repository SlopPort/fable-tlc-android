# Time events (TMEV) of animations in graphics.big: python animevents.py NAME_REGEX  (step 318)
# entry header before the name: magic, id, type, size, offset, crc; payload = u32 size + LZO1X (or ">>>>" raw)
import re,struct,sys,mmap
def lzo(s):
    ip=0;out=bytearray();st=0
    def ext(b):
        nonlocal ip
        while s[ip]==0:b+=255;ip+=1
        b+=s[ip];ip+=1;return b
    if s[0]>17:
        n=s[0]-17;out+=s[1:1+n];ip=1+n;st=2 if n<4 else 1
    while 1:
        t=s[ip];ip+=1
        if st==0 and t<16:
            n=(t or ext(15))+3;out+=s[ip:ip+n];ip+=n;st=1;continue
        if st==1 and t<16:d=2049+(t>>2)+(s[ip]<<2);ip+=1;c=3
        elif t>=64:d=1+((t>>2)&7)+(s[ip]<<3);ip+=1;c=(t>>5)+1
        elif t>=32:c=((t&31) or ext(31))+2;d=1+((s[ip]|s[ip+1]<<8)>>2);ip+=2
        elif t>=16:
            c=((t&7) or ext(7))+2;e=((t&8)<<11)+((s[ip]|s[ip+1]<<8)>>2);ip+=2
            if not e:return bytes(out)
            d=e+16384
        else:d=1+(t>>2)+(s[ip]<<2);ip+=1;c=2
        for _ in range(c):out.append(out[-d])
        n=s[ip-2]&3
        if n:out+=s[ip:ip+n];ip+=n;st=2
        else:st=0
if __name__=='__main__':
    f=open(__import__('os').path.join(__import__('os').path.dirname(__file__),'../../../data/graphics/graphics.big'),'rb')
    d=mmap.mmap(f.fileno(),0,access=mmap.ACCESS_READ);rx=re.compile(sys.argv[1]);seen=set()
    for m in re.finditer(rb'ANIM_[A-Z0-9_]+',d):
        p=m.start()-4;n=struct.unpack_from('<I',d,p)[0] if p>=24 else 0
        if not 5<n<=len(m.group()):continue
        nm=d[p+4:p+4+n].decode()
        if nm in seen or not rx.search(nm):continue
        q=struct.unpack_from('<6I',d,p-24)
        if q[0]!=42 or q[2] not in(6,7,9) or q[4]+q[3]>len(d):continue
        seen.add(nm);b=d[q[4]:q[4]+q[3]]
        try:o=b if b[:4]==b'>>>>' else lzo(b[4:])
        except Exception as e:print(nm,'bad',e);continue
        ev=[];i=o.find(b'TMEV')
        while i>=0: # one chunk an event: name, 0, float seconds
            sz=struct.unpack_from('<I',o,i+4)[0];c=o[i+8:i+8+sz];z=c.find(b'\0')
            if z>0 and len(c)>=z+5:ev.append((c[:z].decode('latin1'),round(struct.unpack_from('<f',c,z+1)[0],3)))
            i=o.find(b'TMEV',i+8)
        print(nm,ev)
