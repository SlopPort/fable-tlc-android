import struct,sys,os,bisect
d=open("D:/gry/Fablr/Fable The Lost Chapters/Fable.exe","rb").read()
pe=struct.unpack_from("<I",d,60)[0];ns=struct.unpack_from("<H",d,pe+6)[0];os_=struct.unpack_from("<H",d,pe+20)[0]
S=[struct.unpack_from("<IIII",d,pe+24+os_+40*i+8) for i in range(ns)]
def va(o):
  for vs,v,rs,r in S:
    if r<=o<r+rs:return 0x400000+v+o-r
  return 0
f=sorted(int(x[:-2],16) for x in os.listdir("D:/gry/Fablr/fable_decomp/functions"))
for t in sys.argv[1:]:
  i=d.find(t.encode())
  while i>=0:
    s=i
    while d[s-1]:s-=1
    full=d[s:d.find(b"\0",s)].decode("latin1");b=struct.pack("<I",va(s));j=d.find(b)
    while j>=0:
      v=va(j);k=bisect.bisect(f,v)-1;print(full,hex(v),"fn",hex(f[k]) if k>=0 else None);j=d.find(b,j+1)
    i=d.find(t.encode(),i+1)
