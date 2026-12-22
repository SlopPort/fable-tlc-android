"""Step 439: compares hero positions from campaign logs ("seek hero x,y") with the LEV cell flag byte +15 (walkable).
Run from SlopPort/: python tools/check_walkable_positions.py docs/evidence/step-438-gl2-second [...]"""
import re,sys,struct,glob,collections
sys.path.insert(0,".")
from world_inventory import Wad
from pathlib import Path
wld=open("../data/Levels/FinalAlbion.wld",encoding="latin1").read();maps={}
for b in re.split(r"\bNewMap \d+;",wld)[1:]:
    n=re.search(r'LevelName "FinalAlbion.([^"]+)\.lev"',b)
    if n:maps[n[1]]=(int(re.search(r"MapX (\d+)",b)[1]),int(re.search(r"MapY (\d+)",b)[1]))
wad=Wad(Path("../data/Levels/FinalAlbion.wad"));L={}
ents=wad.entries if hasattr(wad,"entries") else None
names={}
for e in ents:
    p=(e if isinstance(e,str) else getattr(e,"path",None) or getattr(e,"name",None) or (e.get("path") if isinstance(e,dict) else str(e)))
    m=re.search(r"FinalAlbion[\\/]([^\\/]+)\.lev$",str(p),re.I)
    if m:names[m[1].lower()]=e
def load(n):
    raw=wad.read(names[n.lower()])
    # cell grid: records "21,0,0,0,7"; find the first run
    i=raw.find(b"\x15\0\0\0\x07")
    while raw[i+21:i+26]!=b"\x15\0\0\0\x07" or raw[i+42:i+47]!=b"\x15\0\0\0\x07":i=raw.find(b"\x15\0\0\0\x07",i+1)
    c=0
    while raw[i+c*21:i+c*21+5]==b"\x15\0\0\0\x07":c+=1
    return raw,i,c
for n,(x,y) in maps.items():
    try:
        raw,i,c=load(n)
    except Exception as ex:continue
    for off in range(0,64):
        w,h=struct.unpack_from("<2I",raw,off)
        if 0<w<=1024 and 0<h<=1024 and (w+1)*(h+1)==c:L[n]=(x,y,w,h,raw,i);break
print("maps",len(maps),"loaded",len(L))
def flag(px,py):
    for n,(x,y,w,h,raw,i) in L.items():
        if x<=px<x+w and y<=py<y+h:
            k=int(py-y)*(w+1)+int(px-x);return n,raw[i+k*21+15]&1,struct.unpack_from("<f",raw,i+k*21+5)[0]*2048
    return None
tot=collections.Counter();bad=collections.defaultdict(list)
for d in sys.argv[1:]:
    for f in glob.glob(d+"/log_*.txt"):
        for l in open(f,encoding="utf-8",errors="ignore"):
            m=re.search(r"seek hero ([\d.]+),([\d.]+)",l)
            if not m:continue
            px,py=float(m[1]),float(m[2]);r=flag(px,py)
            if r is None:tot["nomap"]+=1;continue
            tot[(r[0],r[1])]+=1
            if not r[1]:bad[r[0]].append((round(px),round(py)))
for n in sorted({k[0] for k in tot if isinstance(k,tuple)}):
    a,b=tot[(n,1)],tot[(n,0)];print(f"{n:28} walkable {a:5} not {b:5} {100*b/(a+b):5.1f}%",list(dict.fromkeys(bad[n]))[:6])
print("nomap",tot["nomap"])
