import sys,struct
d=open("D:/gry/Fablr/Fable The Lost Chapters/Fable.exe","rb").read()
import capstone
pe=struct.unpack_from("<I",d,60)[0];ns=struct.unpack_from("<H",d,pe+6)[0];os_=struct.unpack_from("<H",d,pe+20)[0]
S=[struct.unpack_from("<IIII",d,pe+24+os_+40*i+8) for i in range(ns)]
def off(a):
  for vs,v,rs,r in S:
    if v<=a-0x400000<v+max(vs,rs):return a-0x400000-v+r
a=int(sys.argv[1],16);e=int(sys.argv[2],16)
for i in capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32).disasm(d[off(a):off(e)],a):
  s=""
  if i.mnemonic=="push" and i.op_str.startswith("0x"):
    v=int(i.op_str,16)
    if 0x1200000<v<0x1400000:s=d[off(v):off(v)+50].split(b"\0")[0].decode("latin1")
  print(hex(i.address),i.mnemonic,i.op_str,s)
