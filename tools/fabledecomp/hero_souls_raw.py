import struct,zlib,re
p=open("D:/gry/Fablr/fable_decomp/scriptdef.bin","rb").read()
F=[l.rstrip("\n").split("\t") for l in open("D:/gry/Fablr/FableDecomp/ghidra_out/struct_layouts_egor.tsv",encoding="utf-8",errors="replace")]
for q in F:
  if q[0]=="CScriptDef" and len(q)>4 and int(q[2])>=4340:print(q[2:5])
names=sorted({q[4] for q in F if len(q)>4 and re.search("Round|Wave|Creature|Group|HeroSoul|HS",q[0])})
tag={struct.pack("<I",zlib.crc32(n.encode(),0xffffffff)^0xffffffff):n for n in names}
i=p.find(b"\x69\x03\x0c\xc5");j=p.rfind(b"CREATURE_SCORPION_KING");b=p[j-20:j+1500]
for m in re.finditer(rb"[A-Za-z_0-9]{5,}|\xec\x1b\x7e\xbe....|\xa7\xde\x5b\x23....|\x3b\x28\x53\x88....",b,re.S):print(m.start(),m[0] if m[0][:1].isalpha() and b"\0" not in m[0] else m[0].hex())
open("C:/Users/USER/AppData/Local/Temp/hs.hex","w").write(b.hex())
