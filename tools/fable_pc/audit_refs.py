"""Audit: every Fable.exe address cited in the port (docs + sources) against the machine code.
Classes: function (called, in a vtable or after int3 padding), inside (an instruction boundary in a function),
misaligned (in .text, but linear decoding from the function start steps over it), data, outside."""
import re,sys,glob,collections,struct,bisect
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parent))
from disfn import *
R=Path(__file__).resolve().parents[2]
files=[R/'PROGRESS.md',R/'docs/HANDOFF_CLAUDE.md']+[Path(p) for p in glob.glob(str(R/'android/src/**/*.java'),recursive=True)+glob.glob(str(R/'native/*.*'))]
cite=collections.defaultdict(set)
for f in files:
    for n,l in enumerate(f.read_text(encoding='utf-8',errors='ignore').splitlines(),1):
        for m in re.finditer(r'\b0x([0-9a-fA-F]{6,7})\b',l):cite[int(m[1],16)].add((f.name,n))
import pefile
pe=pefile.PE(str(R.parent/'Fable.exe'),fast_load=True)
sec=[(base+s.VirtualAddress,base+s.VirtualAddress+s.Misc_VirtualSize,s.Name.rstrip(b'\0').decode()) for s in pe.sections]
print('sections',[(hex(a),hex(b),n) for a,b,n in sec])
text=next(s for s in sec if s[2]=='.text')
C=calls();starts=set(C)
for a,b,n in sec:
    if n in('.rdata','.data'):
        buf=img[a-base:b-base]
        for i in range(0,len(buf)-3,4):
            v=struct.unpack_from('<I',buf,i)[0]
            if text[0]<=v<text[1]:starts.add(v)
S=sorted(starts);md=Cs(CS_ARCH_X86,CS_MODE_32);out=collections.defaultdict(list)
for a in sorted(cite):
    s=next((x for x in sec if x[0]<=a<x[1]),None)
    if not s:k='outside'
    elif s[2]!='.text':k='data'
    elif a in starts or img[a-base-1]==0xcc and img[a-base]!=0xcc:k='function'
    else:
        k='misaligned';i=bisect.bisect_right(S,a)
        for st in S[max(0,i-6):i][::-1]:
            p=st
            while p<a:
                x=next(md.disasm(img[p-base:p-base+16],p),None)
                if not x:break
                p+=x.size
            if p==a:k='inside';break
    out[k].append(a)
for k,v in out.items():print(k,len(v))
for k in('misaligned','outside'):
    for a in out[k]:print(k,hex(a),sorted(cite[a])[:3])
