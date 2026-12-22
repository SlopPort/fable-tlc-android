"""terse.py START END : short listing. Drops component look-ups, stack clean-up and string helpers; prints float constants by value and strings by text."""
import subprocess,sys,re,struct
d=open('../../../Fable.exe','rb').read();b=0x400000
pe=struct.unpack_from('<I',d,0x3c)[0];n=struct.unpack_from('<H',d,pe+6)[0];o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
S=[struct.unpack_from('<8s4I',d,o+40*i) for i in range(n)]
def at(v):
    for s in S:
        if s[2]+b<=v<s[2]+b+s[3]:return s[4]+v-b-s[2]
L=[l.split(None,1) for l in subprocess.run([sys.executable,'disfn.py','dis',sys.argv[1],sys.argv[2]],capture_output=True,text=True).stdout.splitlines() if l.strip()]
T={m for l in L if len(l)>1 for m in re.findall(r'^j\w+ 0x([0-9a-f]+)',l[1])}
out=[]
for l in L:
    if len(l)<2:continue
    a,t=l[0].replace('0x',''),l[1].replace('dword ptr ','').replace('byte ptr ','b').strip()
    if re.match(r'(int3|nop|\.byte|push e|pop e|push ebx|pop ebx)|.*esp, 0x|lea e.., \[esp \+ 0x[0-9a-f]+\]$|mov \[esp \+ 0x[0-9a-f]+\], e..$',t) and a not in T:continue
    def f(m):
        v=int(m.group(1),16);p=at(v)
        if p is None:return m.group(0)
        if t.startswith('f'):return '{%g}'%struct.unpack_from('<f',d,p)[0]
        s=d[p:p+60].split(b'\0')[0]
        return '"'+s.decode()+'"' if len(s)>3 and all(32<=c<127 for c in s) else m.group(0)
    t=re.sub(r'\[?(0x1[23][0-9a-f]{5})\]?',f,t)
    m=re.match(r'(push|mov .*,) (0x[34][0-9a-f]{7})$',t)
    if m:t=m.group(1)+' {%g}'%struct.unpack('<f',struct.pack('<I',int(m.group(2),16)))[0]
    out.append((a+': ' if a in T else '')+t)
print('|'.join(out))
