import hashlib,json,math,struct,sys
from pathlib import Path
from prologue_code_anchors import Pe
root=Path(sys.argv[1]);inputs=[list(map(int,l.split())) for l in (root/'inputs.tsv').read_text(encoding='utf-8-sig').splitlines()]
rows=[list(map(int,l.split())) for l in (root/'windows.tsv').read_text(encoding='utf-8-sig').splitlines()]
assert len(inputs)==2048 and len(rows)==4096 and {x[0] for x in inputs}==set(range(8))
def f(word):return struct.unpack('<f',struct.pack('<I',word))[0]
def ordered(word):return 0x80000000-(word&0x7fffffff) if word&0x80000000 else 0x80000000+word
maximum=0;exact=0;counts=set();masks=set();failures=[]
for i,row in enumerate(rows):
 assert len(row)==214 and row[:2]==[i//2,53 if i%2==0 else 64]
 actual,expected=row[2:108],row[108:214];counts.add(actual[5]);assert actual[5]<=10
 for n in range(actual[5]):masks.add(actual[6+n*10+6])
 for k,(a,b) in enumerate(zip(actual,expected)):
  if a==b:exact+=1;continue
  numeric=k<3 or (k>=6 and (k-6)%10<6)
  if numeric and math.isnan(f(a)) and math.isnan(f(b)):continue
  delta=abs(ordered(a)-ordered(b));maximum=max(maximum,delta)
  if not(numeric and math.isfinite(f(a)) and math.isfinite(f(b)) and delta<=1):failures.append((i,k,a,b,delta))
assert not failures,failures[:12]
assert counts==set(range(11)) and masks=={9,15},(counts,masks)
pe=Pe('../Fable.exe');spans=[(0x84d2f0,0x84d78d),(0x84db30,0x84dc04),(0x84ccc0,0x84cd0d)]
result={'status':'pass','cases':2048,'observations':4096,'word_comparisons':4096*106,'bit_exact_words':exact,'max_ulp_error':maximum,'tolerance_ulp':1,'world_query_counts':sorted(counts),'query_masks':sorted(masks),'boundary_counts_checked':True,'exe_sha256':hashlib.sha256(pe.data).hexdigest(),'inputs_sha256':hashlib.sha256((root/'inputs.tsv').read_bytes()).hexdigest(),'trace_sha256':hashlib.sha256((root/'windows.tsv').read_bytes()).hexdigest(),'anchors':[{'start':lo,'end':hi,'sha256':hashlib.sha256(pe.read(lo,hi-lo)).hexdigest()} for lo,hi in spans],'scope':'Whole obstacle wrapper and trace orchestration with original normalizers/correction. World0x877C40 and entity/anchor are authored boundaries, not collision implementation.'}
(root/'report.json').write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8')
print('PASS camera obstacles:',result['observations'],'observations; max ULP',maximum)
