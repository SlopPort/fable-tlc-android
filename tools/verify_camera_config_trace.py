"""Verify native configuration against executed retail scalar/CRT code."""
import hashlib,json,sys
from pathlib import Path
from prologue_code_anchors import Pe
root=Path(sys.argv[1]);inputs=(root/'inputs.tsv').read_text(encoding='utf-8-sig').splitlines()
rows=[list(map(int,line.split())) for line in (root/'windows.tsv').read_text(encoding='utf-8-sig').splitlines()]
assert len(inputs)==4096 and len(rows)==8192
for i,row in enumerate(rows):
 assert len(row)==6 and row[:2]==[i//2,53 if i%2==0 else 64]
 assert row[2:4]==row[4:6]
differences=sum(a[2:4]!=b[2:4] for a,b in zip(rows[::2],rows[1::2]));assert differences==25
pe=Pe('../Fable.exe');spans=[(0x89e279,0x89e2c6),(0xbfea70,0xbfeae5)]
report={'status':'pass','cases':4096,'observations':8192,'precision_differences':differences,'comparison':'Exact duration int32 and FOV binary32 bits for the selected precision, no tolerance.','exe_sha256':hashlib.sha256(pe.data).hexdigest(),'inputs_sha256':hashlib.sha256((root/'inputs.tsv').read_bytes()).hexdigest(),'trace_sha256':hashlib.sha256((root/'windows.tsv').read_bytes()).hexdigest(),'anchors':[{'start':lo,'end':hi,'sha256':hashlib.sha256(pe.read(lo,hi-lo)).hexdigest()} for lo,hi in spans],'scope':'Executed original scalar configuration block and original x87-to-int64 CRT conversion. Authored entry/exit register/stack bridge and explicit frequency; no parser, controller attachment, projection or real scheduler execution.'}
(root/'report.json').write_text(json.dumps(report,indent=2)+'\n',encoding='utf-8')
print('PASS configuration:8192 exact observations;25 retained precision differences')
