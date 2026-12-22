import hashlib,json,math,struct,sys
from pathlib import Path
from prologue_code_anchors import Pe
root=Path(sys.argv[1]);inputs=[list(map(int,l.split())) for l in (root/'inputs.tsv').read_text(encoding='utf-8-sig').splitlines()]
rows=[list(map(int,l.split())) for l in (root/'windows.tsv').read_text(encoding='utf-8-sig').splitlines()]
assert len(inputs)==1024 and len(rows)==2048 and {r[0] for r in inputs}==set(range(8))
def f(word):return struct.unpack('<f',struct.pack('<I',word))[0]
def ordered(word):return 0x80000000-(word&0x7fffffff) if word&0x80000000 else 0x80000000+word
maximum=0;exact=0;counts=set();normals=set();failures=[]
for i,row in enumerate(rows):
 assert len(row)==1246 and row[:2]==[i//2,53 if i%2==0 else 64]
 actual,expected=row[2:624],row[624:1246];assert actual[7]==1 and actual[8]<=100 and actual[9]<=4 and actual[6]==int(actual[9]>0)
 counts.add(actual[8]);normals.add(actual[9])
 if not actual[6]:assert actual[:6]==inputs[i//2][8:14]
 for k,(a,b) in enumerate(zip(actual,expected)):
  if a==b:exact+=1;continue
  numeric=k<6 or k>=10
  delta=abs(ordered(a)-ordered(b));maximum=max(maximum,delta)
  if not(numeric and math.isfinite(f(a)) and math.isfinite(f(b)) and delta<=1):failures.append((i,k,a,b,delta))
assert not failures,failures[:12]
assert 0 in counts and 100 in counts and 0 in normals and 4 in normals
pe=Pe('../Fable.exe');lo,hi=0x8751d0,0x875499
result={'status':'pass','cases':1024,'observations':2048,'word_comparisons':2048*622,'bit_exact_words':exact,'max_ulp_error':maximum,'tolerance_ulp':1,'probe_counts':sorted(counts),'normal_counts':sorted(normals),'root_read_always_checked':True,'false_preserves_output_checked':True,'exe_sha256':hashlib.sha256(pe.data).hexdigest(),'anchor':{'start':lo,'end':hi,'sha256':hashlib.sha256(pe.read(lo,hi-lo)).hexdigest()},'inputs_sha256':hashlib.sha256((root/'inputs.tsv').read_bytes()).hexdigest(),'trace_sha256':hashlib.sha256((root/'windows.tsv').read_bytes()).hexdigest(),'scope':'Whole0x8751D0 and original0x81F6C0 normal arithmetic. Authored root lookup/predicate/context and own analytic terrain grid; not original cell-classification or0x63AB10 map lookup.'}
(root/'report.json').write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8');print('PASS terrain march:',result['observations'],'observations; max ULP',maximum)
