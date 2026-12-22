"""Accept pointAt/roll; retain the broader direct-roll negative experiment."""
import hashlib,json,math,struct,sys
from pathlib import Path
from prologue_code_anchors import Pe
root=Path(sys.argv[1]);diagnostic='--raw-diagnostic' in sys.argv
tolerance=0.00002 if diagnostic else 1e-12
inputs=[list(map(int,l.split())) for l in (root/'inputs.tsv').read_text(encoding='utf-8-sig').splitlines()]
rows=[list(map(int,l.split())) for l in (root/'windows.tsv').read_text(encoding='utf-8-sig').splitlines()]
assert len(inputs)==2048 and len(rows)==4096
def f(word):return struct.unpack('<f',struct.pack('<I',word))[0]
bad=[];nans=0;maximum=0.;exact=0
for i,row in enumerate(rows):
 assert len(row)==30 and row[:2]==[i//2,53 if i%2==0 else 64]
 mode=inputs[i//2][0]
 if not diagnostic:assert mode&5==5
 for k,(a,b) in enumerate(zip(row[2:16],row[16:30])):
  computed=bool(mode&5) and 3<=k<9;x,y=f(a),f(b)
  equal=a==b
  if computed and math.isnan(x) and math.isnan(y):equal=True;nans+=1
  elif computed and math.isfinite(x) and math.isfinite(y):maximum=max(maximum,abs(x-y));equal|=abs(x-y)<=tolerance
  if not equal:bad.append({'case':i//2,'precision':row[1],'word':k,'original':a,'model':b})
  exact+=a==b
if diagnostic:
 assert len(bad)==15 and all(inputs[r['case']][0]&1==0 for r in bad)
 result={'status':'unsupported_direct_raw_domain','failed_components':len(bad),'failed_observations':len({(r['case'],r['precision']) for r in bad}),'failures':bad,'note':'Direct roll on arbitrary unnormalized raw Forward is not the exported pointAtRoll contract. Extended-precision/transcendental cancellation is unresolved there; this is negative evidence, not accepted parity.'}
else:
 assert not bad
 pe=Pe('../Fable.exe');spans=[(0x84cd10,0x84cdd2),(0xa13c60,0xa13cd8),(0xa55f90,0xa56093),(0xa0be30,0xa0be74),(0xa0c2b0,0xa0c380),(0xa14440,0xa1447d)]
 result={'status':'pass','cases':2048,'observations':4096,'word_comparisons':57344,'bit_exact_words':exact,'computed_nan_comparisons':nans,'max_finite_absolute_error':maximum,'tolerance':tolerance,'exe_sha256':hashlib.sha256(pe.data).hexdigest(),'anchors':[{'start':lo,'end':hi,'sha256':hashlib.sha256(pe.read(lo,hi-lo)).hexdigest()} for lo,hi in spans],'scope':'Original pointAt then roll then optional raw FOV setter, with original axis matrix/rotation/basis-copy/normalizers. No full view-wrapper epsilon gate, history, activation or projection.','direct_raw_diagnostic':json.loads((root/'raw-diagnostic/report.json').read_text(encoding='utf-8'))}
result.update({'inputs_sha256':hashlib.sha256((root/'inputs.tsv').read_bytes()).hexdigest(),'trace_sha256':hashlib.sha256((root/'windows.tsv').read_bytes()).hexdigest()})
(root/'report.json').write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8')
print(result['status'],':',len(rows),'observations;',len(bad),'unsupported direct-raw components' if diagnostic else 'pipeline failures')
