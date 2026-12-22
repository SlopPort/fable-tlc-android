import sys,struct
d=open("D:/gry/Fablr/Fable The Lost Chapters/Fable.exe","rb").read()
pe=struct.unpack_from("<I",d,60)[0];ns=struct.unpack_from("<H",d,pe+6)[0];os_=struct.unpack_from("<H",d,pe+20)[0]
S=[struct.unpack_from("<IIII",d,pe+24+os_+40*i+8) for i in range(ns)]
def va(o):
  for vs,v,rs,r in S:
    if r<=o<r+rs:return 0x400000+v+o-r
for t in sys.argv[1:]:
  T=int(t,16);b=struct.pack("<I",T);i=d.find(b)
  while i>=0:print(t,"abs",hex(va(i) or 0),d[max(0,i-3):i+4].hex());i=d.find(b,i+1)
  for vs,v,rs,r in S[:1]:
    for o in range(r,r+rs-5):
      if d[o] in(0xe8,0xe9) and (0x400000+v+o-r+5+struct.unpack_from("<i",d,o+1)[0])==T:print(t,"call",hex(0x400000+v+o-r))
