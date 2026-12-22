import hashlib,json,math,struct,subprocess,sys
from pathlib import Path
from prologue_code_anchors import Pe
root=Path(sys.argv[1])
with (root/'retail-windows.tsv').open('wb') as out:subprocess.run([str((root/'windows-terrain-height-oracle.exe').resolve()),str(Path('../Fable.exe').resolve()),str(root/'retail-inputs.tsv')],stdout=out,check=True)
def ordered(word):return 0x80000000-(word&0x7fffffff) if word&0x80000000 else 0x80000000+word
metadata=json.loads((root/'retail-probes.json').read_text());maximum=0;exact=0;results={};comparisons=0
for name,count in [('windows',4096),('retail-windows',384)]:
 rows=[list(map(int,l.split())) for l in (root/(name+'.tsv')).read_text().splitlines()];assert len(rows)==count*2
 for i,row in enumerate(rows):
  assert row[:2]==[i//2,53 if i%2==0 else 64] and len(row)==4
  delta=abs(ordered(row[2])-ordered(row[3]));maximum=max(maximum,delta);exact+=row[2]==row[3];comparisons+=1
  assert delta<=1,(name,i,row,delta)
  if name=='retail-windows':results.setdefault(i//2,[]).append(row[2])
probes=[];changed=0
for i,probe in enumerate(metadata['probes']):
 values=results[i];assert values[0]==values[1],'Precision-dependent retail probe'
 probe=dict(probe);probe['height_bits']=values[0];changed+=struct.unpack('<I',struct.pack('<f',probe.pop('bilinear')))[0]!=values[0];probes.append(probe)
assert changed>0
(root/'retail-expected.json').write_text(json.dumps({'probes':probes,'sources':metadata['sources']},indent=2)+'\n',encoding='utf-8')
pe=Pe('../Fable.exe');lo,hi=0x81ea50,0x81ebd7
result={'status':'pass','own_cases':4096,'own_observations':8192,'retail_cases':384,'retail_observations':768,'comparisons':comparisons,'bit_exact':exact,'max_ulp_error':maximum,'tolerance_ulp':1,'retail_changed_from_bilinear':changed,'sources':metadata['sources'],'parser_sha256':metadata['parser_sha256'],'reference_commit':metadata['commit'],'exe_sha256':hashlib.sha256(pe.data).hexdigest(),'anchor':{'start':lo,'end':hi,'sha256':hashlib.sha256(pe.read(lo,hi-lo)).hexdigest()},'inputs_sha256':hashlib.sha256((root/'inputs.tsv').read_bytes()).hexdigest(),'trace_sha256':hashlib.sha256((root/'windows.tsv').read_bytes()).hexdigest(),'retail_expected_sha256':hashlib.sha256((root/'retail-expected.json').read_bytes()).hexdigest(),'scope':'Whole0x81EA50 height sampling using own runtime-grid objects. Private probes use independently decoded retail corner heights with matching local parity/fractions; runtime LEV loader is not executed.'}
(root/'report.json').write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8');print('PASS terrain heights:',comparisons,'comparisons; max ULP',maximum,'retail changes',changed)
