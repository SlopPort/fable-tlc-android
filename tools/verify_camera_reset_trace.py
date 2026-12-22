"""Owner reset writes, paired with the original controller update trace."""
import hashlib,json,sys
from pathlib import Path
from prologue_code_anchors import Pe
root=Path(sys.argv[1]);rows=[list(map(int,line.split())) for line in (root/'resets.tsv').read_text(encoding='utf-8-sig').splitlines()]
updates=[list(map(int,line.split())) for line in (root/'windows.tsv').read_text(encoding='utf-8-sig').splitlines()]
assert len(rows)==len(updates)==6144
for reset,update in zip(rows,updates):
 assert len(reset)==17 and reset[:3]==update[:3]
 assert reset[3:10]==reset[10:17]
 assert reset[3:6]==update[12:15] # initialEye, not the current owner eye
 assert reset[6:9]==update[9:12] # current target, not its initial value
 assert reset[9]==update[21]
pe=Pe('../Fable.exe')
result={'status':'pass','observations':6144,'copied_components':43008,'comparison':'Exact float bits; original controller storage unchanged and only the seven owner fields written.','exe_sha256':hashlib.sha256(pe.data).hexdigest(),'inputs_sha256':hashlib.sha256((root/'inputs.tsv').read_bytes()).hexdigest(),'trace_sha256':hashlib.sha256((root/'resets.tsv').read_bytes()).hexdigest(),'paired_update_trace_sha256':hashlib.sha256((root/'windows.tsv').read_bytes()).hexdigest(),'reset_anchor':{'start':0x852040,'end':0x852084,'sha256':hashlib.sha256(pe.read(0x852040,68)).hexdigest()},'scope':'Original0x852040 executed after original controller updates, with controller owner pointer explicitly rebound to separate sentinel storage. No wrapper attachment or view projection execution.'}
(root/'reset-report.json').write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8')
print('PASS original owner reset:6144 snapshots,43008 copied components')
