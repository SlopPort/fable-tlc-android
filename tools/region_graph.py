"""Step 208: lists REGION_EXIT_POINT / REGION_ENTRANCE_POINT of FinalAlbion.wad per region, the regions of the .wld and world positions.
Run from SlopPort/: python -I tools/region_graph.py  (reads ../data/Levels/FinalAlbion.wad and .wld)"""
import re,sys,struct,ast,collections,math
w=open("../data/Levels/FinalAlbion.wld",encoding="latin1").read()
maps={}
for b in re.split(r"\bNewMap \d+;",w)[1:]:
    n=re.search(r'LevelName "FinalAlbion.([^"]+)\.lev"',b);x=re.search(r"MapX (\d+)",b);y=re.search(r"MapY (\d+)",b)
    if n: maps[n[1]]=(int(x[1]),int(y[1]))
regs={};own={}
for b in re.split(r"\bNewRegion \d+;",w)[1:]:
    r=re.search(r'RegionName "([^"]+)"',b)[1];c=re.findall(r'ContainsMap "FinalAlbion.([^"]+)\.lev"',b)
    regs[r]=dict(maps=c,nb=sorted(set(re.findall(r"MiniMapRegionExitTextOffsetX\[(\w+)\]",b))),wm=tuple(float((re.search(k+r" ([-\d.]+)",b) or [0,0])[1]) for k in("WorldMapOffsetX","WorldMapOffsetY")))
    for m in c: own.setdefault(m,r)
raw=open("../data/Levels/FinalAlbion.wad","rb").read();D=[]
for m in re.finditer(rb"FinalAlbion[\x5c/]([A-Za-z0-9_]+)[.]tng",raw[173000000:]):
    q=m.start()+173000000;_,n,o=struct.unpack("<3I",raw[q-32:q-20]);D.append((o,o+n,m[1].decode()))
at=lambda p:next((n for a,b,n in D if a<=p<b),"?")
R=[]
W=raw.decode("latin1")
for m in re.finditer(r"NewThing ([^;]*);(.*?)EndThing;",W,re.S):
    b=m[2]
    if '"REGION_E' in b:
        g=lambda k:(re.search("(?<![A-Za-z])"+k+r" ([^;]*);",b) or [0,""])[1]
        R.append((m.start(),g("UID"),g("DefinitionType"),g("PositionX")[:6],g("PositionY")[:6],g("PositionZ")[:6]," ".join(b[b.find("StartCTCDRegion"):].split())))
for r in R: 
    print(own.get(at(r[0])),at(r[0]),"EXIT" if "EXIT" in r[2] else "ENTR",r[3:6],(re.search(r"ToUID (\d+)",r[6]) or [0,0])[1] and hex(int(re.search(r"ToUID (\d+)",r[6])[1])))
print("NB")
for k,v in regs.items(): print(k,v)
mapuid={}
for b in re.split(r"\bNewMap \d+;",w)[1:]:
    n=re.search(r'LevelName "FinalAlbion.([^"]+)\.lev"',b);u=re.search(r"MapUID (\d+);",b)
    if n and u: mapuid[int(u[1])]=n[1]
# step 224: EntranceConnectedToUID >> 40 = MapUID of the target map (FinalAlbion.wld); low 40 bits = UID low bits of the target entrance
print("WORLD")
for r in R:
    m=at(r[0])
    if m in(sys.argv[1:] or ("LookoutPoint","PicnicArea","Greatwood_1","Greatwood_2")):
        o=maps[m];b=raw[r[0]:r[0]+900].decode("latin1");f=[float(v) for v in re.findall(r"RHSetForward[XY] ([^;]*);",b)[:2]]
        c=re.search(r"ToUID (\d+)",r[6]);t=int(c[1]) if c else 0
        print(m,o,"EXIT" if "EXIT" in r[2] else "ENTR","%.2f %.2f z %s yaw %.4f"%(o[0]+float(r[3]),o[1]+float(r[4]),r[5],math.atan2(f[1],f[0])),re.findall(r"Radius [\d.]+",r[6])[:1],"uidlow",int(r[1])&0xffffffffff if r[1] else "","->",(mapuid.get(t>>40,"?"),t&0xffffffffff) if t else "")
