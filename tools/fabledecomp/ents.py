import re,collections
raw=open("D:/gry/Fablr/Fable The Lost Chapters/data/Levels/FinalAlbion.wad","rb").read()
import struct
D=[]
for m in re.finditer(rb"FinalAlbion[\x5c/]([A-Za-z0-9_]+)[.]tng",raw[173000000:]):
  q=m.start()+173000000;_,n,o=struct.unpack("<3I",raw[q-32:q-20]);D.append((o,o+n,m[1].decode()))
W=raw.decode("latin1")
P="BH_|BanditTeam|GuardTeam|EitherTeam|Gate2Guard|Gate3Guard|DefensiveGuard|QueenHornet|HornetDrone|WaspH|Arena|PrisonGuard|TeamExit|Deputy|Summoner|MK_WQ"
for a,b,n in sorted(D,key=lambda t:t[2]):
  t=W[a:b]
  if not re.search(P,t):continue
  sec="NULL"
  for m in re.finditer(r"XXXSectionStart (\w+)|NewThing (\w+);(.*?)EndThing",t,re.S):
    if m[1]:sec=m[1];continue
    s=m[3];sn=re.search(r"ScriptName (\w+)",s);d=re.search(r'DefinitionType "(\w+)"',s)
    if sn and re.search("^("+P+")",sn[1]):
      x=re.search(r"PositionX ([-\d.]+)",s);y=re.search(r"PositionY ([-\d.]+)",s);z=re.search(r"PositionZ ([-\d.]+)",s)
      print(n,sec,m[2],sn[1],d and d[1],x and x[1],y and y[1],z and z[1])
