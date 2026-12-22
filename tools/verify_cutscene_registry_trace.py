"""Original managed-wrapper pruning precedes refresh of every surviving wrapper."""
import argparse,hashlib,json
from pathlib import Path
from prologue_code_anchors import Pe
def main():
 p=argparse.ArgumentParser();p.add_argument('trace',type=Path);p.add_argument('--exe',type=Path,required=True);p.add_argument('--output',type=Path,required=True);a=p.parse_args();rows=a.trace.read_text(encoding='utf-8-sig').splitlines();assert len(rows)==64;cases=[]
 for i,line in enumerate(rows):
  row=line.split('\t');assert len(row)==6 and int(row[0])==i;counts=list(map(int,row[1:4]));events=row[5].split('|');expected=[]
  for k,c in enumerate(counts):
   if c==1:expected.extend([f'D{k+1}',f'C{k+1}',f'N{k+1}'])
  expected.extend(f'R{k+1}' for k,c in enumerate(counts) if c>1);assert events==expected
  mask=sum(1<<k for k,c in enumerate(counts) if c>1);assert int(row[4])==mask
  cases.append({'external_leases':[c-1 for c in counts],'survivors':mask,'events':[e for e in events if e[0] in 'DR'],'original_events':events})
 pe=Pe(a.exe);assert hashlib.sha256(pe.data).hexdigest()=='41dc91090ae853715ac06d2e9fc96e5d545381d197ed55d624c642f34509ac10'
 result={'status':'pass','scope':'Original0x7047D0 managed three-node registry sweep with nonnull reference blocks and refcounts1-4; real unlink/refcount/iteration, authored destructor/free/refresh callbacks. Cache factory/lookup observed statically, not executed here.','cases':cases,'exe_sha256':hashlib.sha256(pe.data).hexdigest(),'original_block_sha256':hashlib.sha256(pe.read(0x7047d0,0x82)).hexdigest(),'sources_sha256':{s:hashlib.sha256(Path(s).read_bytes()).hexdigest() for s in ['tools/windows-cutscene-registry-oracle.cpp','tools/verify_cutscene_registry_trace.py','verify-cutscene-registry-oracle.ps1']}}
 a.output.write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8');print('PASS:64 original registry sweeps; unlink, destruction and survivor refresh ordering')
if __name__=='__main__':main()
