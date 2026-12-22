import re,sys,os
FD="D:/gry/Fablr/FableDecomp/ghidra_out";SRC="D:/gry/Fablr/fable_decomp/functions";OUT="D:/gry/Fablr/fable_decomp/quests"
os.makedirs(OUT,exist_ok=True);slot={};name={}
for l in open(FD+"/cgsi_slots_aligned.tsv",encoding="utf-8",errors="replace"):
  p=l.rstrip("\n").split("\t")
  if p[0].isdigit():slot[int(p[0])*4]="GSI_"+p[2].split("::")[-1]
for l in open(FD+"/engine_api.tsv",encoding="utf-8",errors="replace"):
  p=l.rstrip("\n").split("\t")
  if len(p)>6 and p[0][0]!="#":name[int(p[0],16)]=p[6]
fn=re.compile(r"\bFUN_([0-9a-f]{8})\b");off=re.compile(r"\(\*\*\(code \*\*\)\(([^;]{1,60}?) \+ (0x[0-9a-f]+|\d+)\)\)")
def o(m):
  k=int(m[2],0);return slot[k]+"{"+m[1]+"}" if k in slot and k>=0x1c else m[0]
n=0
for f in os.listdir(SRC):
  a=int(f[2:-2],16)
  if not 0xcd0000<=a<=0xfa0000:continue
  t=open(SRC+"/"+f,encoding="utf-8",errors="replace").read();t=t[t.find("original source")+15:]
  t=off.sub(o,t);t=fn.sub(lambda m:name.get(int(m[1],16),m[0])+"@"+m[1][2:],t)
  open(OUT+"/%06x_%s.c"%(a,re.sub(r"\W","_",name.get(a,"unk"))[:50]),"w",encoding="utf-8").write(t);n+=1
print(n)
