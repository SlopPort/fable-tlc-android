"""Check complete wrapper-hook values and controlled entity-read branches."""
import hashlib,json,math,struct,sys
from pathlib import Path
from prologue_code_anchors import Pe
root=Path(sys.argv[1]);inputs=[list(map(int,l.split())) for l in (root/'inputs.tsv').read_text(encoding='utf-8-sig').splitlines()]
rows=[list(map(int,l.split())) for l in (root/'windows.tsv').read_text(encoding='utf-8-sig').splitlines()]
assert len(inputs)==2048 and len(rows)==4096
def f(word):return struct.unpack('<f',struct.pack('<I',word))[0]
aimed=0;nans=0;maximum=0.
for i,row in enumerate(rows):
 assert len(row)==96 and row[:2]==[i//2,53 if i%2==0 else 64]
 source=inputs[i//2];assert len(source)==26
 original,modeled=row[2:49],row[49:96]
 assert original[:14]==original[14:28] and original[28:42]==source[3:17]
 assert original[43]==1 and original[42] in [0,1]
 exists,flags,type=source[:3];has_measure=bool(exists and not flags&1 and type&8)
 assert original[45]==(1 if not exists or flags&1 else 3 if type&8 else 2)
 assert original[46]==int(has_measure)
 assert original[44]==(source[25] if has_measure else 0x3f800000)
 assert original[:3]==source[17:20]
 assert original[10:13]==[1,source[23],0]
 aimed+=original[42]
 for k,(a,b) in enumerate(zip(original,modeled)):
  computed=bool(original[42]) and (3<=k<9 or 17<=k<23);x,y=f(a),f(b)
  if a==b:continue
  if computed and math.isnan(x) and math.isnan(y):nans+=1;continue
  assert computed and math.isfinite(x) and math.isfinite(y) and abs(x-y)<=1e-12,(i,k,a,b)
  maximum=max(maximum,abs(x-y))
assert 0<aimed<len(rows)
pe=Pe('../Fable.exe');spans=[(0x87ba90,0x87bbb6),(0x84d070,0x84d077),(0x852040,0x852084),(0x84d8b0,0x84d901)]
report={'status':'pass','cases':2048,'observations':4096,'word_comparisons':192512,'aimed':aimed,'direction_skipped':4096-aimed,'differing_nan_payload_comparisons':nans,'max_finite_absolute_error':maximum,'tolerance':1e-12,'exe_sha256':hashlib.sha256(pe.data).hexdigest(),'inputs_sha256':hashlib.sha256((root/'inputs.tsv').read_bytes()).hexdigest(),'trace_sha256':hashlib.sha256((root/'windows.tsv').read_bytes()).hexdigest(),'anchors':[{'start':lo,'end':hi,'sha256':hashlib.sha256(pe.read(lo,hi-lo)).hexdigest()} for lo,hi in spans],'scope':'Whole original wrapper initialization hook, original reset/view/math/history/measurement routing. Authored entity resource and measurement-value callbacks plus transparent call observers. Explicit storage/links; no allocator, queue, common apply or rendering.'}
(root/'report.json').write_text(json.dumps(report,indent=2)+'\n',encoding='utf-8')
print('PASS wrapper initialization:',len(rows),'observations;',aimed,'aimed and',4096-aimed,'direction-skipped')
