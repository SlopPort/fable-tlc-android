"""Animation tables of game.bin: animmap.py INDEX [REGEX]. Prints state name -> clip name(s) (names.bin CRC + meshdata.h ids)."""
import re,struct,sys,zlib
from defraw import raw,root,idx
h=(root/'Defs/RetailHeaders/meshdata.h').read_text(errors='replace')
R={int(b):a for a,b in re.findall(r'(ANIM\w*)\s*=\s*(\d+)',h)}
nb=(root/'CompiledDefs/names.bin').read_bytes()
H={zlib.crc32(s,0xffffffff)^0xffffffff:s.decode() for s in re.findall(rb'[A-Za-z0-9_]{3,}',nb)}
def users(i):
    out=[]
    for n,v in idx.items():
        try:p=raw(n)
        except Exception:continue
        if struct.pack('<I',i) in p[5:5+12*p[3]] if len(p)>5 else False: out.append(n)
    return out
SHIFT=None
def nameat(o):
    """name offsets count from an unknown start inside names.bin; main() finds the shift from records whose set name is the state itself"""
    if o==0xffffffff:return '*'
    o+=SHIFT or 0;return nb[o:nb.find(b'\0',o)].decode(errors='replace')
def records(p):
    """state CRC, clip id, two names.bin offsets (set, weapon type), count, count*(key,value), weight"""
    o=0
    while o+24<=len(p):
        s,c,a,b,n=struct.unpack_from('<5I',p,o)
        if s in H and s>0xffff and c in R and n<16 and o+20+8*n<=len(p) and (a==0xffffffff or 0<a<len(nb)) and (b==0xffffffff or 0<b<len(nb)):
            yield o,H[s],R[c],nameat(a),nameat(b),[struct.unpack_from('<II',p,o+20+8*k) for k in range(n)];o+=20+8*n
        else:o+=1
def findshift(p):
    global SHIFT
    from collections import Counter
    c=Counter();o=0
    for o in range(len(p)-20):
        st,cl,a=struct.unpack_from('<3I',p,o)
        if st in H and st>0xffff and cl in R and 0<a<len(nb):
            k=nb.find(b'\0'+H[st].encode()+b'\0')
            if k<0:
                k=nb.find(H[st].encode()+b'\0')-1
            c[k+1-a]+=1
    SHIFT=c.most_common(1)[0][0];return c.most_common(3)
if __name__=='__main__':
    i=int(sys.argv[1]);rx=re.compile(sys.argv[2] if len(sys.argv)>2 else '.');n=0;print('shift',findshift(raw(i)))
    for o,s,c,a,b,q in records(raw(i)):
        n+=1;t=f'{s} | {c} | {a} | {b} | {q}'
        if rx.search(t):print(t)
    print(n,'records')
