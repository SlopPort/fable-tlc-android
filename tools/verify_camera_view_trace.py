"""Verify view output bits and explicitly classified computed NaNs."""
import hashlib,json,math,struct,sys
from pathlib import Path
from prologue_code_anchors import Pe
root=Path(sys.argv[1]);inputs=[list(map(int,line.split())) for line in (root/'inputs.tsv').read_text(encoding='utf-8-sig').splitlines()]
rows=[list(map(int,line.split())) for line in (root/'windows.tsv').read_text(encoding='utf-8-sig').splitlines()]
assert len(inputs)==2048 and len(rows)==4096
def f(word):return struct.unpack('<f',struct.pack('<I',word))[0]
computed_nans=0;exact=0
for i,row in enumerate(rows):
 assert len(row)==30 and row[:2]==[i//2,53 if i%2==0 else 64]
 mode=inputs[i//2][0]
 for k,(original,modeled) in enumerate(zip(row[2:16],row[16:30])):
  if mode&1 and 3<=k<9 and math.isnan(f(original)):
   assert math.isnan(f(modeled));computed_nans+=1
  else:assert original==modeled
  exact+=original==modeled
assert computed_nans>0
pe=Pe('../Fable.exe');spans=[(0xa0c2b0,0xa0c380),(0xa14440,0xa1447d),(0xa0bed0,0xa0bf00)]
report={'status':'pass','cases':2048,'observations':4096,'word_comparisons':57344,'bit_exact_words':exact,'computed_nan_comparisons':computed_nans,'comparison':'Exact bits for all fields except computed NaNs, whose class is required and payload/sign not accepted as portable. No finite tolerance.','exe_sha256':hashlib.sha256(pe.data).hexdigest(),'inputs_sha256':hashlib.sha256((root/'inputs.tsv').read_bytes()).hexdigest(),'trace_sha256':hashlib.sha256((root/'windows.tsv').read_bytes()).hexdigest(),'anchors':[{'start':lo,'end':hi,'sha256':hashlib.sha256(pe.read(lo,hi-lo)).hexdigest()} for lo,hi in spans],'scope':'Original pointAt, original exact normalizer and raw FOV setter; no CRT math bridge. Outputs only, without FPU exception/status-register parity, roll adjustment, projection or view activation.'}
(root/'report.json').write_text(json.dumps(report,indent=2)+'\n',encoding='utf-8')
print('PASS view:4096 observations; exact finite/retained bits and',computed_nans,'computed NaN classifications')
