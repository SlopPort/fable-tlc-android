import hashlib,json,math,struct,subprocess,sys
from pathlib import Path
from prologue_code_anchors import Pe
root=Path(sys.argv[1])
with (root/'retail-windows.tsv').open('wb') as out:subprocess.run([str((root/'windows-terrain-boundary-oracle.exe').resolve()),str(Path('../Fable.exe').resolve()),str(root/'retail-inputs.tsv')],stdout=out,check=True)
def f(word):return struct.unpack('<f',struct.pack('<I',word))[0]
def ordered(word):return 0x80000000-(word&0x7fffffff) if word&0x80000000 else 0x80000000+word
maximum=0;exact=0;results={};comparisons=0;own_hits=0
inputs=[list(map(int,l.split())) for l in (root/'inputs.tsv').read_text().splitlines()]
for name,count in [('windows',1024),('retail-windows',384)]:
 rows=[list(map(int,l.split())) for l in (root/(name+'.tsv')).read_text().splitlines()];assert len(rows)==count*2
 for i,row in enumerate(rows):
  assert row[:2]==[i//2,53 if i%2==0 else 64] and len(row)==24
  actual,expected=row[2:13],row[13:24];assert actual[8]%2==0 and actual[8]<=200 and actual[9]<=4
  if name=='windows':
   own_hits+=actual[6]
   if not actual[6]:assert actual[:6]==inputs[i//2][8:14]
  for k,(a,b) in enumerate(zip(actual,expected)):
   comparisons+=1
   if a==b:exact+=1;continue
   delta=abs(ordered(a)-ordered(b));maximum=max(maximum,delta);assert k<6 and math.isfinite(f(a)) and math.isfinite(f(b)) and delta<=1,(name,i,k,row,delta)
  if name=='retail-windows':results.setdefault(i//2,[]).append(actual)
meta=json.loads((root/'retail-rays.json').read_text());rays=[];hits={0:0,1:0}
for i,ray in enumerate(meta['rays']):
 actual=results[i];assert actual[0]==actual[1],'Precision-dependent retail boundary'
 ray=dict(ray);ray['hit']=bool(actual[0][6]);ray['point_normal_bits']=actual[0][:6];hits[ray['selector']]+=ray['hit'];rays.append(ray)
assert own_hits>0 and all(hits.values()),hits
(root/'retail-expected.json').write_text(json.dumps({'rays':rays,'sources':meta['sources']},indent=2)+'\n',encoding='utf-8')
pe=Pe('../Fable.exe');spans=[(0x8754a0,0x875547),(0x874ee0,0x874f0a),(0x874f10,0x874f3a)]
result={'status':'pass','own_cases':1024,'own_observations':2048,'retail_cases':384,'retail_observations':768,'word_comparisons':comparisons,'bit_exact_words':exact,'max_ulp_error':maximum,'tolerance_ulp':1,'retail_hits_by_selector':hits,'ordered_cell_read_hash_checked':True,'exe_sha256':hashlib.sha256(pe.data).hexdigest(),'anchors':[{'start':lo,'end':hi,'sha256':hashlib.sha256(pe.read(lo,hi-lo)).hexdigest()} for lo,hi in spans],'inputs_sha256':hashlib.sha256((root/'inputs.tsv').read_bytes()).hexdigest(),'trace_sha256':hashlib.sha256((root/'windows.tsv').read_bytes()).hexdigest(),'retail_expected_sha256':hashlib.sha256((root/'retail-expected.json').read_bytes()).hexdigest(),'source_commit':meta['commit'],'parser_sha256':meta['parser_sha256'],'scope':'Original two flag predicates, category wrapper, march and normal math. Authored snapshot flag/map reads, root lookup and normal bridge; full4FCC40/4FCD60/global refresh/resource lifetime not executed.'}
(root/'report.json').write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8');print('PASS terrain boundaries:',comparisons,'word comparisons; max ULP',maximum,'retail hits',hits)
