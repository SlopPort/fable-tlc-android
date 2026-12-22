"""Validate staged prefix comparisons with static normal-return CFG evidence."""
import argparse,hashlib,json
from pathlib import Path

def main():
 p=argparse.ArgumentParser(description=__doc__);p.add_argument('trace',type=Path);p.add_argument('--exe',type=Path,required=True);p.add_argument('--folder',type=Path,required=True);p.add_argument('--output',type=Path,required=True);a=p.parse_args();blocks=json.loads((a.folder/'blocks.json').read_text(encoding='utf-8'));base=Path('build/cutscene-dispatch-oracle');meta=json.loads((base/'cases.json').read_text(encoding='utf-8'));queries=(base/'inputs.txt').read_text(encoding='utf-8').splitlines();rows=a.trace.read_text(encoding='utf-8-sig').splitlines();assert len(rows)==len(meta)==1070;cases=[];multiple=0
 for index,(row,query,m) in enumerate(zip(rows,queries,meta)):
  fields=row.split('\t');assert len(fields)==5 and int(fields[0])==index;expected=[next((b['verb'] for b in blocks if b['group']==g and query.startswith(b['verb'])),'') for g in range(4)];assert fields[1:]==expected;multiple+=sum(bool(v) for v in expected)>1;c=dict(m);c['groups']=expected;cases.append(c)
 for word in ['RemoveExtras','RemoveAllThings','RemoveAll']:
  c=next(c for c in cases if c.get('own')==word);assert c['groups']==[word,'','','Remove']
 result={'status':'pass','scope':'Four staged first-prefix results through original comparison and Boolean-result epilogues; static normal-return CFG audit. Potential handler bodies only, not their guards, effects, asynchronous completion or cancellation.','exe_sha256':hashlib.sha256(a.exe.read_bytes()).hexdigest(),'control_flow':json.loads((a.folder/'control-flow.json').read_text(encoding='utf-8')),'blocks':blocks,'cases':cases,'multi_group_queries':multiple,'sources_sha256':{name:hashlib.sha256(Path(name).read_bytes()).hexdigest() for name in ['tools/audit_cutscene_groups.py','tools/windows-cutscene-groups-oracle.cpp','tools/verify_cutscene_groups_trace.py','verify-cutscene-groups-oracle.ps1','native/cutscene-verb-groups.hpp']}}
 a.output.write_text(json.dumps(result,indent=2)+'\n',encoding='utf-8');print(f'PASS:1070 staged prefix observations; {multiple} queries match multiple groups')
if __name__=='__main__':main()
