"""Audit: every numeric array of 3 or more values in WalkActivity.java is looked for in game.bin
(in a row, or as four fields with a tag between them) and in Fable.exe data. Arrays found nowhere are listed for reading by hand."""
import re,sys,struct
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parent))
from defraw import raw,idx
from disfn import img
R=Path(__file__).resolve().parents[2]
s=(R/'android/src/org/slopport/fable/WalkActivity.java').read_text(encoding='utf-8')
P={}
for k,v in idx.items():
    if v['class'] in('CREATURE','OBJECT','BUILDING','MATERIAL','REGION','THING'):continue
    try:P[v['global_index']]=(k,raw(v['global_index']))
    except Exception:pass
for i in range(7300,7420):
    if i not in P:
        try:P[i]=('#%d'%i,raw(i))
        except Exception:pass
for i in list(range(8880,9400))+list(range(10270,11300)):
    if i not in P:
        try:P[i]=('#%d'%i,raw(i))
        except Exception:pass
def find(v):
    h=[]
    for t in'if':
        if t=='i' and any(x!=int(x) for x in v):continue
        e=[struct.pack('<'+t,int(x) if t=='i' else x) for x in v];row=b''.join(e);gap=re.compile(b'(?s)'+b'.{4}'.join(map(re.escape,e)))
        for i,(k,b) in P.items():
            if row in b:h.append((k,'row'))
            elif len(set(v))>2 and gap.search(b):h.append((k,'fields'))
        if len(set(v))>2 and row in img:h.append(('exe','row'))
    return h
seen=set()
for m in re.finditer(r'(\b[A-Z][A-Z_0-9]{2,})=\{([-0-9.,f ]+)\}',s):
    v=[float(x.strip().rstrip('f')) for x in m[2].split(',') if x.strip()]
    if len(v)<3 or m[1] in seen:continue
    seen.add(m[1]);h=find(v);print('ok  ' if h else '??  ',m[1],m[2][:60],h[:3])
