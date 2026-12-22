import struct,zlib,re
p=open("D:/gry/Fablr/fable_decomp/scriptdef.bin","rb").read()
tag=lambda n:struct.pack("<I",zlib.crc32(n.encode(),0xffffffff)^0xffffffff)
F=[]
for l in open("D:/gry/Fablr/FableDecomp/ghidra_out/struct_layouts_egor.tsv",encoding="utf-8",errors="replace"):
  q=l.rstrip("\n").split("\t")
  if q[0]=="CScriptDef" and len(q)>4:F.append((int(q[2]),q[3],q[4]))
pos={}
for o,t,n in F:
  i=p.find(tag(n))
  if i>=0:pos[n]=i
S=sorted((i,n) for n,i in pos.items());nx={n:(S[k+1][0] if k+1<len(S) else len(p)) for k,(i,n) in enumerate(S)}
print(len(F),"fields",len(pos),"found")
out=open("D:/gry/Fablr/fable_decomp/SCRIPT_DEF.txt","w",encoding="utf-8")
for o,t,n in F:
  if n not in pos:out.write(f"{o}\t{t}\t{n}\tMISSING\n");continue
  b=p[pos[n]+4:nx[n]]
  if t=="float":v="%g"%struct.unpack_from("<f",b)[0]
  elif t=="long":v=str(struct.unpack_from("<i",b)[0])
  elif t=="bool":v=str(b[0])
  else:
    s=b.split(b"\0")[0];v=repr(s.decode("latin1")) if len(s)>2 and all(31<c<127 for c in s) else "hex "+b[:400].hex()
  out.write(f"{o}\t{t}\t{n}\t{v}\n")
out.close()
