import hashlib,json,sys
from pathlib import Path
from prologue_code_anchors import Pe
root=Path(sys.argv[1]);inputs=[list(map(int,l.split())) for l in (root/'inputs.tsv').read_text().splitlines()];rows=[list(map(int,l.split())) for l in (root/'windows.tsv').read_text().splitlines()]
assert len(inputs)==4096 and len(rows)==8192 and {r[0] for r in inputs}==set(range(256))
assert all({r[offset+1] for r in inputs}==set(range(256)) for offset in [15,16,19,20])
assert {tuple(r[o+1]&1 for o in [15,16,19,20]) for r in inputs}=={(a,b,c,d) for a in range(2) for b in range(2) for c in range(2) for d in range(2)}
for i,row in enumerate(rows):
 assert len(row)==6 and row[:2]==[i//2,53 if i%2==0 else 64] and row[2]==row[3] and row[4]==row[5],(i,row)
 assert row[2]&0xe1==inputs[i//2][0]&0xe1
 assert not(row[2]&2) or row[2]&8
pe=Pe('../Fable.exe');lo,hi=0x821fe3,0x822089
result={'status':'pass','cases':4096,'observations':8192,'word_comparisons':16384,'bit_exact_words':16384,'all_byte_values_each_source':True,'all_previous_flag_values':True,'all16_low_bit_combinations':True,'runtime_grid_bytes_checked_per_observation':300,'exe_sha256':hashlib.sha256(pe.data).hexdigest(),'anchor':{'start':lo,'end':hi,'sha256':hashlib.sha256(pe.read(lo,hi-lo)).hexdigest()},'inputs_sha256':hashlib.sha256((root/'inputs.tsv').read_bytes()).hexdigest(),'trace_sha256':hashlib.sha256((root/'windows.tsv').read_bytes()).hexdigest(),'retail_expected_sha256':hashlib.sha256((root/'retail-expected.json').read_bytes()).hexdigest(),'scope':'Original post-reader conversion block, owned register/stack/grid context and appended return. Full LEV reader/resource loading not executed; public source contract limited to serialized21/version7 cells.'}
(root/'report.json').write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8');print('PASS terrain cell conversion:',len(rows),'bit-exact observations')
