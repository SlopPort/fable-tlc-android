"""Validate prefix-detection observations, without claiming handler execution."""
import argparse,hashlib,json
from pathlib import Path
from prologue_code_anchors import Pe

def main():
 p=argparse.ArgumentParser(description=__doc__);p.add_argument('trace',type=Path);p.add_argument('--exe',type=Path,required=True);p.add_argument('--folder',type=Path,required=True);p.add_argument('--output',type=Path,required=True);a=p.parse_args()
 blocks=json.loads((a.folder/'blocks.json').read_text(encoding='utf-8'));meta=json.loads((a.folder/'cases.json').read_text(encoding='utf-8'));queries=(a.folder/'inputs.txt').read_text(encoding='utf-8').splitlines();rows=a.trace.read_text(encoding='utf-8-sig').splitlines();assert len(rows)==len(meta)==len(queries)==1070
 cases=[]
 for index,(row,query,m) in enumerate(zip(rows,queries,meta)):
  number,observed=row.split('\t');assert int(number)==index;expected=next((b['verb'] for b in blocks if query.startswith(b['verb'])),'');assert observed==expected
  case=dict(m);case['prefix']=observed;cases.append(case)
 pe=Pe(a.exe);result={'status':'pass','scope':'First matching known verb prefix in retail comparison order; all184 original comparison blocks executed with authored CCharString storage and CRT strncmp. No handler conditions/control flow or execution acceptance.','exe_sha256':hashlib.sha256(pe.data).hexdigest(),'blocks':blocks,'cases':cases,'limitations':['Resource/actor/skip gates and transitions after comparison not executed','Independent command groups may have additional behavior; this helper does not choose all executed handlers','ALL:/ALLDEF: directives and variable substitution outside this vocabulary','String ownership/interning bodies replaced; no original code in APK']}
 result['sources_sha256']={name:hashlib.sha256(Path(name).read_bytes()).hexdigest() for name in ['tools/windows-cutscene-dispatch-oracle.cpp','tools/make_cutscene_dispatch_inputs.py','tools/verify_cutscene_dispatch_trace.py','native/cutscene-verbs.hpp','verify-cutscene-dispatch-oracle.ps1']}
 a.output.write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8');print('PASS: 1070 prefix observations through184 original comparison blocks')
if __name__=='__main__':main()
