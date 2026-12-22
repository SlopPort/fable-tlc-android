"""vecuse.py : functions that index per-level arrays of a definition (mov r,[b+OFF] ... fld/mov [r+i*4]); args: offsets"""
import sys,re,bisect
from disfn import *
offs=[int(a,16) for a in sys.argv[1:]]
c=calls();ks=sorted(c);md=Cs(CS_ARCH_X86,CS_MODE_32);md.skipdata=True
T=img[:0x1227000-base];hits={}
win=[]
for x,s,m,o in md.disasm_lite(T[0x1000:],base+0x1000):
    win.append((x,m,o));win=win[-8:]
    if re.search(r'\[e.. \+ e..\*4\]',o) and m in('fld','mov','fmul','fild','fadd','cmp','push'):
        b=re.search(r'\[(e..) \+ (e..)\*4\]',o)
        for X,M,O in reversed(win[:-1]):
            q=re.match(r'(e..), dword ptr \[e.. \+ 0x([0-9a-f]+)\]',O)
            if M=='mov' and q and q[1] in(b[1],b[2]):
                v=int(q[2],16)
                if v in offs:
                    f=ks[bisect.bisect_right(ks,x)-1];hits.setdefault(f,[]).append((hex(x),hex(v),m))
                break
for f,h in sorted(hits.items()):
    if len({a[1] for a in h})>=min(2,len(offs)): print(hex(f),h)
