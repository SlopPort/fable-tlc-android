"""Audit: does a function cited in HANDOFF_CLAUDE.md use the field offsets (+0x..) that the same sentence gives to it?
Looks in the cited functions and one call below them. 'MISS' is a hint to read by hand, not proof of an error."""
import re,sys,struct,bisect
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parent))
from disfn import *
R=Path(__file__).resolve().parents[2]
md=Cs(CS_ARCH_X86,CS_MODE_32);md.detail=False
T0,T1=0x401000,0x122c8a8
C=calls();starts=sorted(C)
# function starts: call targets plus addresses that follow int3/nop padding and stand in .rdata (vtables)
rd=img[0x122d000-base:0x137384c-base]
S=set(starts)
for i in range(0,len(rd)-3,4):
    v=struct.unpack_from('<I',rd,i)[0]
    if T0<=v<T1 and img[v-base-1] in(0xcc,0x90,0xc3,0x00) :S.add(v)
starts=sorted(S)
mem={}
def fn(a):
    i=bisect.bisect_right(starts,a)-1;return starts[i],min(starts[i+1],starts[i]+0x4000)
def scan(a):
    s,e=fn(a)
    if s in mem:return mem[s]
    off=set();cal=set();imm=set();last=s
    for x in md.disasm(img[s-base:e-base],s):
        for m in re.findall(r'\[e(?!sp)[a-z]{2}(?: \+ e[a-z]{2}(?:\*\d)?)? \+ (0x[0-9a-f]+|\d+)\]',x.op_str):off.add(int(m,0))
        for m in re.findall(r', (0x[0-9a-f]+|\d+)$',x.op_str):imm.add(int(m,0))
        if x.mnemonic in('call','jmp') and re.fullmatch('0x[0-9a-f]+',x.op_str):
            t=int(x.op_str,16)
            if T0<=t<T1:cal.add(t)
    mem[s]=(off,cal,imm);return mem[s]
if __name__=='__main__':
    lo=int(sys.argv[1]) if len(sys.argv)>1 else 0;ok=0;miss=[]
    st=''
    for n,l in enumerate((R/'docs/HANDOFF_CLAUDE.md').read_text(encoding='utf-8',errors='replace').split('\n'),1):
        m=re.match(r'#+ .*?(?:[Ss]tep|[Kk]rok) (\d+)',l)
        if m:st=m[1]
        if not st or int(st)<lo:continue
        A=[int(x,16) for x in re.findall(r'0x([4-9a-f][0-9a-f]{5}|1[01][0-9a-f]{5})\b',l)]
        A=[a for a in A if T0<=a<T1]
        O=sorted({int(x,16) for x in re.findall(r'\+0x([0-9a-f]{1,4})\b',l)})
        if not A or not O:continue
        have=set()
        for a in A:
            o,c,i=scan(a);have|=o|i
            for t in c:have|=scan(t)[0]
        bad=[o for o in O if o not in have];ok+=len(O)-len(bad)
        if bad:miss.append((st,n,[hex(b) for b in bad],[hex(a) for a in A],l))
    print('offsets found',ok,'missing',sum(len(m[2]) for m in miss))
    for m in miss:print('MISS step',m[0],'line',m[1],m[2],'in',m[3][:8],'|',m[4][:260])
