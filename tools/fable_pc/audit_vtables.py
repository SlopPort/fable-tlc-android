"""Audit: 'CClass vtable 0x...' claims of the port against the RTTI in Fable.exe, and which class vtable holds each cited method."""
import re,sys,struct,collections
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parent))
from disfn import *
R=Path(__file__).resolve().parents[2]
def vtables():
    o={}
    for m in re.finditer(rb'\.\?AV([\w@?$]+?)@@\0',img):
        td=struct.pack('<I',base+m.start()-8);j=img.find(td)
        while j>=0:
            if j%4==0 and img[j-12:j-8]==b'\0\0\0\0':
                col=struct.pack('<I',base+j-12);q=img.find(col)
                while q>=0:
                    if q%4==0:o[base+q+4]=m[1].decode()
                    q=img.find(col,q+1)
            j=img.find(td,j+1)
    return o
if __name__=='__main__':
    V=vtables();print('vtables with RTTI',len(V));ok=bad=0
    t=''.join(p.read_text(encoding='utf-8',errors='ignore') for p in(R/'docs/HANDOFF_CLAUDE.md',R/'android/src/org/slopport/fable/WalkActivity.java'))
    for c,a in sorted(set(re.findall(r'\b(C[A-Z]\w+)[ ,(]+(?:vtable )?(0x12[0-9a-f]{5})',t))):
        n=V.get(int(a,16),'-').split('@')[0]
        if n==c:ok+=1
        else:bad+=1;print('DIFF',c,a,'exe says',n)
    print('ok',ok,'diff',bad)
