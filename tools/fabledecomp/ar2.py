import struct,zlib,re
p=open("D:/gry/Fablr/fable_decomp/scriptdef.bin","rb").read()
tg=lambda n:struct.pack("<I",zlib.crc32(n.encode(),0xffffffff)^0xffffffff)
i=p.find(tg("ArenaRounds"));b=p[i:i+9000]
for m in re.finditer(rb'\xec\x1b\x7e\xbe(....)|\xa7\xde\x5b\x23(....)|\x69\x03\x0c\xc5(....)|\xfb\xc7\xbf\x11([A-Z_0-9]+)\0\xf6\x16\x32\xb7(....)|\x53\x55\x1e\x54(....)',b,re.S):
  g=m.groups();I=lambda x:struct.unpack("<I",x)[0]
  if g[0]:print("== ROUND waves",I(g[0]))
  elif g[1]:print("  groups",I(g[1]),end=" ")
  elif g[2]:print("c2",I(g[2]),end=": ")
  elif g[3]:print(I(g[4]),"x",g[3].decode(),end="; ")
  else:print(" tail",I(g[5]),b[m.end():m.end()+5].hex())
