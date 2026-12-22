"""Verify Hero-dependent camera geometry on the bounded original paths."""
import hashlib,json,struct,sys
from pathlib import Path
from prologue_code_anchors import Pe
root=Path(sys.argv[1]);inputs=[list(map(int,l.split())) for l in (root/'inputs.tsv').read_text(encoding='utf-8-sig').splitlines()]
rows=[list(map(int,l.split())) for l in (root/'windows.tsv').read_text(encoding='utf-8-sig').splitlines()]
assert len(inputs)==2048 and len(rows)==4096
def ordered(word):return 0x80000000-(word&0x7fffffff) if word&0x80000000 else 0x80000000+word
maximum=0;exact=0
for i,row in enumerate(rows):
 assert len(row)==10 and row[:2]==[i//2,53 if i%2==0 else 64]
 assert row[2:4]==inputs[i//2][10:12]
 if not inputs[i//2][0]:assert row[5]==0x3f800000
 for k,(a,b) in enumerate(zip(row[2:6],row[6:10])):
  error=abs(ordered(a)-ordered(b));assert error<=(0 if k<2 else 1);maximum=max(maximum,error);exact+=a==b
pe=Pe('../Fable.exe');spans=[(0x84d7e0,0x84d8a1),(0x661aa0,0x661b31)]
report={'status':'pass','cases':2048,'observations':4096,'component_comparisons':16384,'bit_exact_components':exact,'max_ulp_error':maximum,'tolerance_ulp':1,'exe_sha256':hashlib.sha256(pe.data).hexdigest(),'inputs_sha256':hashlib.sha256((root/'inputs.tsv').read_bytes()).hexdigest(),'trace_sha256':hashlib.sha256((root/'windows.tsv').read_bytes()).hexdigest(),'anchors':[{'start':lo,'end':hi,'sha256':hashlib.sha256(pe.read(lo,hi-lo)).hexdigest()} for lo,hi in spans],'scope':'Original common camera height helper and EYE_SET_L/root distance helper. Authored entity/position/property/string-lifecycle boundaries and x87 _CItanh bridge to host std::tanh. Original inline x87 exp executes. No live animated-property lookup or full common update acceptance.'}
(root/'report.json').write_text(json.dumps(report,indent=2)+'\n',encoding='utf-8')
print('PASS Hero camera geometry:4096 observations; max ULP error',maximum)
