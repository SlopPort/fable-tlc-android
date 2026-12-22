"""Validate bounded camera execution and retain metadata, never code bytes."""
import hashlib,json,struct,sys
from pathlib import Path
from prologue_code_anchors import Pe
root=Path(sys.argv[1])
inputs=[list(map(int,line.split())) for line in (root/'inputs.tsv').read_text(encoding='utf-8-sig').splitlines()]
rows=[list(map(int,line.split())) for line in (root/'windows.tsv').read_text(encoding='utf-8-sig').splitlines()]
assert len(inputs)==1024 and len(rows)==4096
def f(bits):return struct.unpack('<f',struct.pack('<I',bits))[0]
maximum=0.;exact=0
for n,row in enumerate(rows):
 index,precision,kind=row[:3]
 assert (index,precision,kind)==(n//4,53 if n%4<2 else 64,n%2)
 assert len(row)==9
 for original,modeled in zip(row[3:6],row[6:9]):
  error=abs(f(original)-f(modeled));assert error<=0.00002
  maximum=max(maximum,error);exact+=original==modeled
pe=Pe('../Fable.exe')
spans=[(0x75c280,0x75c41a),(0x75c420,0x75c4ed),(0xa14440,0xa1447d),(0xa13c60,0xa13cd8),(0xa55f90,0xa56093)]
report={'status':'pass','cases':len(inputs),'observations':len(rows),'bit_exact_components':exact,'max_absolute_error':maximum,'tolerance':0.00002,'exe_sha256':hashlib.sha256(pe.data).hexdigest(),'inputs_sha256':hashlib.sha256((root/'inputs.tsv').read_bytes()).hexdigest(),'trace_sha256':hashlib.sha256((root/'windows.tsv').read_bytes()).hexdigest(),'anchors':[{'start':lo,'end':hi,'sha256':hashlib.sha256(pe.read(lo,hi-lo)).hexdigest()} for lo,hi in spans],'scope':'Original camera orientation and coordinate helpers with original normalizer, axis rotation and matrix constructor; authored x87 acos CRT bridge. No entity/controller/projection execution.'}
(root/'report.json').write_text(json.dumps(report,indent=2)+'\n',encoding='utf-8')
print('PASS camera helpers:',len(rows),'observations; max error',maximum)
