"""Audit all known retail verb-prefix comparisons and prepare private original queries."""
import argparse,csv,hashlib,io,json,subprocess,struct,sys
from pathlib import Path
from capstone import Cs,CS_ARCH_X86,CS_MODE_32
from prologue_code_anchors import Pe
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from tools.audit_engine_alpha import payload
from world_inventory import definition_index
PIN='3a03a83e406951c6c3d87b0ba03946b02676ad71'
def main():
 p=argparse.ArgumentParser(description=__doc__);p.add_argument('exe',type=Path);p.add_argument('data',type=Path);p.add_argument('output',type=Path);a=p.parse_args();a.output.mkdir(parents=True,exist_ok=True)
 repo=Path('upstream/FableDecomp').resolve();base=['git','-c',f'safe.directory={repo.as_posix()}','-C',str(repo)]
 assert subprocess.check_output(base+['rev-parse','HEAD']).decode().strip()==PIN
 table=subprocess.check_output(base+['show',f'{PIN}:ghidra_out/cutscene_verb_args.tsv']).decode('utf-8-sig');verbs=[r['verb'] for r in csv.DictReader(io.StringIO(table),delimiter='\t')];assert len(verbs)==len(set(verbs))==184
 pe=Pe(a.exe);assert hashlib.sha256(pe.data).hexdigest()=='41dc91090ae853715ac06d2e9fc96e5d545381d197ed55d624c642f34509ac10'
 code=list(Cs(CS_ARCH_X86,CS_MODE_32).disasm(pe.read(0xcbfb7d,0xcd2000-0xcbfb7d),0xcbfb7d));anchors={v:[] for v in verbs}
 for i,x in enumerate(code):
  if x.mnemonic!='push' or not x.op_str.startswith('0x'):continue
  literal=pe.string(int(x.op_str,16))
  if literal not in anchors:continue
  compare=next((y for y in code[i:i+30] if y.mnemonic=='call' and y.op_str=='0xbfeaf8'),None)
  if compare is None:continue
  assert code[i-1].mnemonic=='push'
  start=code[i-1].address;end=compare.address+5
  calls=[{'site':y.address,'target':int(y.op_str,16)} for y in code[i:i+30] if start<=y.address<end and y.mnemonic=='call']
  assert [c['target'] for c in calls]==[0x99ebf0,0x403a00,0x403a10,0x403a10,0xbfeaf8]
  anchors[literal].append({'verb':literal,'start':start,'end':end,'literal_site':x.address,'literal_va':int(x.op_str,16),'calls':calls,'sha256':hashlib.sha256(pe.read(start,end-start)).hexdigest()})
 assert all(len(anchors[v])==1 for v in verbs)
 blocks=[anchors[v][0] for v in verbs];assert [b['start'] for b in blocks]==sorted(b['start'] for b in blocks)
 lines=[];cases=[]
 for v in verbs:
  for query in [v,v+'Extra',v[:-1],v.lower(),' '+v]:lines.append(query);cases.append({'own':query})
 for query in ['','DoScriptFrame1','RemoveThing','GamePAuse','Fadeout','.ClearActions','.PlayLoopingAnimation','.DialogSpeakSpeak','nop','ALL:']:
  lines.append(query);cases.append({'own':query})
 # Original dispatch strings come from an independently executed lexical block.
 trace=Path('build/cutscene-lexer-oracle/windows.tsv').read_text(encoding='utf-8-sig').splitlines();meta=json.loads(Path('build/cutscene-lexer-oracle/inputs.json').read_text(encoding='utf-8'))
 for row,m in zip(trace,meta):
  if 'scene' not in m:continue
  query=bytes.fromhex(row.split('\t')[2]).decode('ascii');lines.append(query);cases.append(m)
 (a.output/'blocks.json').write_text(json.dumps(blocks,indent=2)+'\n',encoding='utf-8');(a.output/'cases.json').write_text(json.dumps(cases,indent=2)+'\n',encoding='utf-8')
 (a.output/'blocks.tsv').write_text(''.join(f"{b['start']}\t{b['end']}\t{b['literal_site']}\t{b['literal_va']}\t"+b['verb']+'\t'+'\t'.join(str(c['site']) for c in b['calls'])+'\n' for b in blocks),encoding='utf-8')
 (a.output/'inputs.txt').write_text('\n'.join(lines)+'\n',encoding='utf-8')
 header='#pragma once\n#include <array>\n#include <string_view>\nnamespace slopport {\n// Retail API names and comparison order; no handler control flow or bodies.\ninline constexpr std::array<std::string_view,184> cutsceneVerbPrefixes={\n'+''.join(' "'+v+'",\n' for v in verbs)+'};\ninline std::string_view firstCutsceneVerbPrefix(std::string_view text){for(auto prefix:cutsceneVerbPrefixes)if(text.substr(0,prefix.size())==prefix)return prefix;return {};}\n}\n'
 current=Path('native/cutscene-verbs.hpp')
 if current.exists():assert current.read_text(encoding='utf-8')==header,'Native verb table differs from audited retail order'
 else:current.write_text(header,encoding='utf-8')
 print(f'Audited184 retail prefix blocks; prepared {len(cases)} queries')
if __name__=='__main__':main()
