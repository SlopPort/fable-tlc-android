"""Check original controller updates and controlled observer boundaries."""
import hashlib,json,math,struct,sys
from pathlib import Path
from prologue_code_anchors import Pe
root=Path(sys.argv[1])
inputs=[list(map(int,line.split())) for line in (root/'inputs.tsv').read_text(encoding='utf-8-sig').splitlines()]
rows=[list(map(int,line.split())) for line in (root/'windows.tsv').read_text(encoding='utf-8-sig').splitlines()]
assert len(inputs)==256 and len(rows)==6144
def f(word):return struct.unpack('<f',struct.pack('<I',word))[0]
def signed(n):return (n+2**31)%2**32-2**31
maximum=0.;exact=0
for n,row in enumerate(rows):
 index,precision,tick=row[:3];assert (index,precision,tick)==(n//24,53 if n%24<12 else 64,n%12)
 assert len(row)==46
 source=inputs[index];start,duration,terminate,fov,count=source[:5]
 assert count==12 and len(source)==17+count*8
 now,mode=source[17+tick*8:19+tick*8];deadline=signed(start+duration)
 assert row[21]==fov and row[22]==int(duration>0 and terminate and now>deadline)
 assert row[23]==1+int(duration>0 and bool(terminate))
 assert row[24]==((1 if mode==0 else 2 if mode==2 else 3) if now<deadline else 0)
 assert row[25]==int(now<deadline and mode==1)
 assert row[22]==row[45]
 for original,modeled in zip(row[3:22],row[26:45]):
  assert math.isfinite(f(original)) and math.isfinite(f(modeled))
  error=abs(f(original)-f(modeled));assert error<=0.00002
  maximum=max(maximum,error);exact+=original==modeled
pe=Pe('../Fable.exe');spans=[(0x851ed0,0x85203d),(0x853580,0x853669),(0x852090,0x8520b9)]
report={'status':'pass','cases':256,'steps_per_case':12,'observations':6144,'bit_exact_float_components':exact,'max_absolute_error':maximum,'tolerance':0.00002,'exe_sha256':hashlib.sha256(pe.data).hexdigest(),'inputs_sha256':hashlib.sha256((root/'inputs.tsv').read_bytes()).hexdigest(),'trace_sha256':hashlib.sha256((root/'windows.tsv').read_bytes()).hexdigest(),'anchors':[{'start':lo,'end':hi,'sha256':hashlib.sha256(pe.read(lo,hi-lo)).hexdigest()} for lo,hi in spans],'scope':'Original controller initializer, update and termination predicate; authored clock, entity lookup and subject-position boundaries. Owner storage supplied directly; no constructor attachment, rendering or scheduler execution.'}
(root/'report.json').write_text(json.dumps(report,indent=2)+'\n',encoding='utf-8')
print('PASS controller:',len(rows),'observations, observer counts and completion boundaries; max error',maximum)
