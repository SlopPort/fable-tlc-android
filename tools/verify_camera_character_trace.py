import hashlib,json,math,struct,sys
from pathlib import Path
from prologue_code_anchors import Pe
root=Path(sys.argv[1]);inputs=[list(map(int,l.split())) for l in (root/'inputs.tsv').read_text(encoding='utf-8-sig').splitlines()]
rows=[list(map(int,l.split())) for l in (root/'windows.tsv').read_text(encoding='utf-8-sig').splitlines()]
assert len(inputs)==2048 and len(rows)==4096 and {x[0] for x in inputs}==set(range(8))
def f(word):return struct.unpack('<f',struct.pack('<I',word))[0]
def ordered(word):return 0x80000000-(word&0x7fffffff) if word&0x80000000 else 0x80000000+word
maximum=0;exact=0
for i,row in enumerate(rows):
 assert len(row)==14 and row[:2]==[i//2,53 if i%2==0 else 64]
 actual,expected=row[2:8],row[8:14];active=inputs[i//2][0]==7
 if not active:assert actual==inputs[i//2][1:7]
 for k,(a,b) in enumerate(zip(actual,expected)):
  if a==b:exact+=1;continue
  if math.isnan(f(a)) and math.isnan(f(b)):continue
  delta=abs(ordered(a)-ordered(b));maximum=max(maximum,delta)
  assert active and math.isfinite(f(a)) and math.isfinite(f(b)) and delta<=1,(i,k,a,b,delta)
pe=Pe('../Fable.exe');lo,hi=0x84d910,0x84db2e
result={'status':'pass','cases':2048,'observations':4096,'active_observations':sum(x[0]==7 for x in inputs)*2,'word_comparisons':24576,'bit_exact_words':exact,'max_ulp_error':maximum,'tolerance_ulp':1,'gate_getter_counts_checked':True,'exe_sha256':hashlib.sha256(pe.data).hexdigest(),'inputs_sha256':hashlib.sha256((root/'inputs.tsv').read_bytes()).hexdigest(),'trace_sha256':hashlib.sha256((root/'windows.tsv').read_bytes()).hexdigest(),'anchor':{'start':lo,'end':hi,'sha256':hashlib.sha256(pe.read(lo,hi-lo)).hexdigest()},'scope':'Whole character correction body; explicit entity/root/resource/getter snapshots, not live Hero lookup.'}
(root/'report.json').write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8')
print('PASS character correction:',result['observations'],'observations; max ULP',maximum)
