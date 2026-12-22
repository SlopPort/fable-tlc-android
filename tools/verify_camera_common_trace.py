"""Whole common-camera body with explicit non-noop external boundaries."""
import hashlib,json,math,struct,sys
from pathlib import Path
from prologue_code_anchors import Pe
root=Path(sys.argv[1]);inputs=[list(map(int,l.split())) for l in (root/'inputs.tsv').read_text(encoding='utf-8-sig').splitlines()]
rows=[list(map(int,l.split())) for l in (root/'windows.tsv').read_text(encoding='utf-8-sig').splitlines()]
assert len(inputs)==1024 and len(rows)==2048
assert {(row[0], (row[10] >> 8) & 1) for row in inputs} == {(flags, xy) for flags in range(16) for xy in range(2)}, 'Control/XY cross coverage'
def f(word):return struct.unpack('<f',struct.pack('<I',word))[0]
maximum=0.;nans=0;exact=0;traced=0
for i,row in enumerate(rows):
 assert len(row)==106 and row[:2]==[i//2,53 if i%2==0 else 64]
 flags=inputs[i//2][0];actual,expected=row[2:54],row[54:106]
 assert actual[23:27]==[0]*4 and actual[27]==int(bool(flags&4))
 codes=list(range(1,10))+([10,11] if flags&2 and flags&4 else [])+[12];events=0
 for code in codes:events=(events<<4)|code
 assert actual[50:52]==[events&0xffffffff,events>>32];traced+=bool(flags&2 and flags&4)
 for k,(a,b) in enumerate(zip(actual,expected)):
  numeric=(3<=k<9) or (20<=k<23) or (28<=k<50)
  if a==b:exact+=1;continue
  if numeric and math.isnan(f(a)) and math.isnan(f(b)):nans+=1;continue
  assert numeric and math.isfinite(f(a)) and math.isfinite(f(b)) and abs(f(a)-f(b))<=1e-12,(i,k,a,b)
  maximum=max(maximum,abs(f(a)-f(b)))
pe=Pe('../Fable.exe');spans=[(0x84dc10,0x84dfd6),(0x84cdf0,0x84cf33)]
result={'status':'pass','cases':1024,'observations':2048,'word_comparisons':106496,'bit_exact_words':exact,'differing_nan_payload_comparisons':nans,'max_finite_absolute_error':maximum,'tolerance':1e-12,'trace_branches':traced,'events_checked':True,'exe_sha256':hashlib.sha256(pe.data).hexdigest(),'inputs_sha256':hashlib.sha256((root/'inputs.tsv').read_bytes()).hexdigest(),'trace_sha256':hashlib.sha256((root/'windows.tsv').read_bytes()).hexdigest(),'anchors':[{'start':lo,'end':hi,'sha256':hashlib.sha256(pe.read(lo,hi-lo)).hexdigest()} for lo,hi in spans],'scope':'Whole0x84DC10 common body plus original pitch limit and view math. Authored vtable/character/obstacle/height/root boundaries, non-noop effects and observed inputs/order. No real loaded-world callback implementation or activation.'}
(root/'report.json').write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8')
print('PASS common camera:2048 observations, exact control/event fields and finite tolerance1e-12')
