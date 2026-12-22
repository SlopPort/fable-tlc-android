import hashlib,json,sys
from pathlib import Path
from prologue_code_anchors import Pe
root=Path(sys.argv[1]);inputs=[list(map(int,l.split())) for l in (root/'inputs.tsv').read_text(encoding='utf-8-sig').splitlines()]
rows=[list(map(int,l.split())) for l in (root/'windows.tsv').read_text(encoding='utf-8-sig').splitlines()]
assert len(inputs)==8192 and len(rows)==16384
assert {(r[0],r[2],r[3]) for r in inputs}=={(mask,hits,alternate) for mask in range(32) for hits in range(16) for alternate in range(2)}
failures=[];events=set();retained=0;clear=0
for i,row in enumerate(rows):
 assert len(row)==22 and row[:2]==[i//2,53 if i%2==0 else 64]
 actual,expected=row[2:12],row[12:22];events.add(actual[9]);clear+=actual[8]
 if actual!=expected:failures.append((i,actual,expected))
 if actual[8]:assert actual[:8]==inputs[i//2][10:17]+[0xdeadbeef]
 # Entity reference remains when another category supplies the normal.
 if actual[7]==0x10203040 and actual[3:6]!=inputs[i//2][24:27]:retained+=1
assert not failures,failures[:8]
assert retained>0 and clear>0 and len(events)==16
pe=Pe('../Fable.exe');lo,hi=0x877840,0x877c3f
result={'status':'pass','cases':8192,'observations':16384,'word_comparisons':163840,'bit_exact_words':163840,'retained_entity_other_category':retained,'clear_observations':clear,'event_sequences':sorted(events),'tolerance':'bit exact; own object pointer normalized to an opaque stable token','exe_sha256':hashlib.sha256(pe.data).hexdigest(),'inputs_sha256':hashlib.sha256((root/'inputs.tsv').read_bytes()).hexdigest(),'trace_sha256':hashlib.sha256((root/'windows.tsv').read_bytes()).hexdigest(),'anchor':{'start':lo,'end':hi,'sha256':hashlib.sha256(pe.read(lo,hi-lo)).hexdigest()},'scope':'Whole0x877840 category arbitration. Authored category intersection callbacks and excluded-list identity, not live collision geometry or entity-list resolution.'}
(root/'report.json').write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8')
print('PASS world query arbitration:',result['observations'],'bit-exact observations')
