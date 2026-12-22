"""Audit helper boundaries and original calls for the RemoveExtras body."""
import sys,hashlib,json
from pathlib import Path
from capstone import Cs,CS_ARCH_X86,CS_MODE_32
from prologue_code_anchors import Pe
p=Pe(sys.argv[1]);out=Path(sys.argv[2]);lo,hi=0xcc6b21,0xcc7081;instructions=list(Cs(CS_ARCH_X86,CS_MODE_32).disasm(p.read(lo,hi-lo),lo));assert instructions[-1].address+instructions[-1].size==hi
calls=[(x.address,int(x.op_str,16)) for x in instructions if x.mnemonic=='call' and x.op_str.startswith('0x')]
for x in instructions:
 if x.mnemonic.startswith('j'):assert lo<=int(x.op_str,16)<=hi
(out/'calls.tsv').write_text(''.join(f'{a:x} {b:x}\n' for a,b in calls),encoding='utf-8')
report={'status':'pass','scope':'Original RemoveExtras normal-return body; helper/world/vector boundaries replaced by authored fixtures. Later Remove group and whole-scene lifecycle are separate.','start':lo,'end':hi,'sha256':hashlib.sha256(p.read(lo,hi-lo)).hexdigest(),'exe_sha256':hashlib.sha256(p.data).hexdigest(),'calls':[{'site':a,'target':b} for a,b in calls]}
(out/'blocks.json').write_text(json.dumps(report,indent=2)+'\n',encoding='utf-8');print('PASS:RemoveExtras body boundaries and helper calls')
