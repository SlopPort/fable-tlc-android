"""Validate bounded camera execution and retain metadata, never code bytes."""
import hashlib,json,struct,sys
from pathlib import Path
from prologue_code_anchors import Pe
root=Path(sys.argv[1])
inputs=[list(map(int,line.split())) for line in (root/'inputs.tsv').read_text(encoding='utf-8-sig').splitlines()]
rows=[list(map(int,line.split())) for line in (root/'windows.tsv').read_text(encoding='utf-8-sig').splitlines()]
assert len(inputs)==1066 and len(rows)==2132
manifest=json.loads((root/'sources.json').read_text(encoding='utf-8'))
assert len(manifest['cases'])==42
for actual,case in zip(inputs[1024:],manifest['cases']):
 assert actual==[case['flags'],0]+case['bits']+case['bits'][29:32]+[0]*6
def f(bits):return struct.unpack('<f',struct.pack('<I',bits))[0]
maximum=0.;exact=0
for n,row in enumerate(rows):
 index,precision=row[:2]
 assert (index,precision)==(n//2,53 if n%2==0 else 64)
 assert len(row)==32
 for original,modeled in zip(row[2:17],row[17:32]):
  error=abs(f(original)-f(modeled));assert error<=0.00005
  maximum=max(maximum,error);exact+=original==modeled
pe=Pe('../Fable.exe')
spans=[(0x75c670,0x75c93c),(0x75d320,0x75d574),(0x75ccb0,0x75cce3),(0x75ccf0,0x75cd23),(0x75cd30,0x75cd81),(0x75cd90,0x75cde1),(0x75c280,0x75c41a),(0x75c420,0x75c4ed),(0xa14440,0xa1447d),(0xa13c60,0xa13cd8),(0xa55f90,0xa56093)]
report={'status':'pass','cases':len(inputs),'observations':len(rows),'bit_exact_components':exact,'max_absolute_error':maximum,'tolerance':0.00005,'exe_sha256':hashlib.sha256(pe.data).hexdigest(),'inputs_sha256':hashlib.sha256((root/'inputs.tsv').read_bytes()).hexdigest(),'trace_sha256':hashlib.sha256((root/'windows.tsv').read_bytes()).hexdigest(),'anchors':[{'start':lo,'end':hi,'sha256':hashlib.sha256(pe.read(lo,hi-lo)).hexdigest()} for lo,hi in spans],'field_provider_calls_per_observation':{'boolean':8,'float':14,'vector':3,'uid':1,'physical_position':3},'source_cameras':42,'source_manifest_sha256':hashlib.sha256((root/'sources.json').read_bytes()).hexdigest(),'scope':'Original base and scripted camera deserialization (mode0), four vector getters, orientation/coordinate helpers and normalizer/axis rotation/matrix. Authored complete-field providers, zero/default ThingUID, physical parent position and acos CRT bridge. No controller/projection execution.'}
(root/'report.json').write_text(json.dumps(report,indent=2)+'\n',encoding='utf-8')
print('PASS camera helpers:',len(rows),'observations; max error',maximum)
